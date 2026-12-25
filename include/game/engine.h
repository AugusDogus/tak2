#ifndef GAME_ENGINE_H
#define GAME_ENGINE_H
// The engine object, the application loop, the frame clock, input devices and the profiler.
#include "port/types.h"
#include "game/check.h"
#include "game/save.h"
#include "game/sound.h"

class CConsole;

// Priority of the global objects without an init_priority attribute, argument of the functions that construct them.
enum { kDefaultInitPriority = 0xFFFF };

// Colours of the functions DebugDraw__*
enum DebugColor {
    kDebugRed,
    kDebugGreen,
    kDebugBlue,
    kDebugCyan,
    kDebugMagenta,
    kDebugYellow,
    kDebugWhite,
    kDebugBlack,
    kDebugClearRed,                 // from here on the same colours with alpha 0x40
    kDebugClearGreen,
    kDebugClearBlue,
    kDebugClearCyan,
    kDebugClearMagenta,
    kDebugClearYellow,
    kDebugClearWhite,
    kDebugClearBlack,
    kDebugInvisible
};

extern "C" {
unsigned Timer__GetMilliseconds();               // milliseconds since the start
extern U8 gSingleStepLength[];             // length of a single step, in 1/60 s
extern F32 gSecPerTick;               // real length of a frame in seconds, the average of the last 15, at most 0.1
extern U32 gLastTime;              // result of the last Timer__GetMilliseconds
extern S32 gUseRecordedTime;              // recorded input is played back: Timer__GetMilliseconds returns gRecordedTime
extern S32 gRecordedTime;              // recorded time in milliseconds
extern S32 gRandomSeed;              // seed of the shared random generator, for RandRange and Rand__*
extern S32 gDrawnFrame[];            // number of the frame that is drawn, compare InstanceInfo::drawnFrame
}

// The frame clock (descriptive name).
struct Clock {
    // Speeds. Slow and fast change delta by steps powers of two.
    enum Mode { kPaused = 0, kSlow = 1, kFast = 2, kNormal = 3 };

    S32 frame;
    U32 now;              // 0x04, milliseconds
    U32 last;             // 0x08
    U32 delta;            // 0x0C, real length of the frame in milliseconds, at most maxDelta
    U32 stepMs;           // 0x10, length of the frame in game time
    U32 prevMs;           // 0x14
    U32 ms;               // 0x18, game time
    F32 dt;               // 0x1C, stepMs in seconds
    F32 prevTime;         // 0x20
    F32 time;             // 0x24, game time in seconds
    F32 smoothDt;         // 0x28, dt smoothed over the frames
    F32 prevSmoothTime;   // 0x2C
    F32 smoothTime;       // 0x30, sum of smoothDt
    F32 smoothNew;        // 0x34, weight of the new dt
    F32 smoothOld;        // 0x38, weight of the old smoothDt
    S32 mode;             // 0x3C
    S32 steps;            // 0x40
    S32 singleStep;       // 0x44, advance one step while paused
    U32 maxDelta;         // 0x48

    void Reset(unsigned step) {
        frame = 0;
        last = 0;
        stepMs = step;
        prevMs = 0;
        ms = 0;
        dt = (float)step * 0.001f;
        prevTime = 0.0f;
        time = 0.0f;
        smoothDt = (float)step * 0.001f;
        prevSmoothTime = 0.0f;
        smoothTime = 0.0f;
        mode = kNormal;
    }

    void Tick() {
        now = Timer__GetMilliseconds();
        if (now < last) last = now;
        delta = now - last;
        last = now;
        if (delta > maxDelta) delta = maxDelta;
        switch (mode) {
        case kPaused:
            stepMs = 0;
            if (singleStep) {
                stepMs = (U32)(gSingleStepLength[0] * 16.666668f);
                singleStep = 0;
            }
            break;
        case kSlow: stepMs = delta >> steps; break;
        case kFast: stepMs = delta << steps; break;
        default: stepMs = delta; break;
        }
        prevMs = ms;
        ms += stepMs;
        dt = stepMs * 0.001f;
        prevTime = time;
        time += dt;
        smoothDt = smoothNew * dt + smoothOld * smoothDt;
        prevSmoothTime = smoothTime;
        smoothTime += smoothDt;
        frame++;
    }

    // Undoes what the current mode did to smoothDt.
    void LeaveMode() {
        switch (mode) {
        case kPaused: smoothDt = 0.017f; break;
        case kSlow: for (int i = 0; i < steps; i++) smoothDt = smoothDt * 2.0f; break;
        case kFast: for (int i = 0; i < steps; i++) smoothDt = smoothDt * 0.5f; break;
        }
    }
    void EnterMode(int m, int n = 0) {
        switch (m) {
        case kNormal: mode = kNormal; break;
        case kPaused: mode = kPaused; smoothDt = 0.0f; break;
        case kSlow:
        case kFast:
            mode = m;
            steps = n;
            if (m == kSlow) {
                for (int i = 0; i < steps; i++) smoothDt = smoothDt * 0.5f;
            } else {
                for (int i = 0; i < steps; i++) smoothDt = smoothDt * 2.0f;
            }
            break;
        }
    }
    void SetMode(int m) { LeaveMode(); EnterMode(m); }
    // The same with steps for kSlow and kFast. Not the two calls: SetGameTimerSpeed needs this form.
    void SetMode(int m, int n) {
        LeaveMode();
        switch (m) {
        case kNormal: mode = kNormal; break;
        case kPaused: mode = kPaused; smoothDt = 0.0f; break;
        case kSlow: {
            mode = kSlow;
            int count = steps = n;
            for (int i = 0; i < count; i++) smoothDt = smoothDt * 0.5f;
            break;
        }
        case kFast: {
            mode = kFast;
            int count = steps = n;
            for (int i = 0; i < count; i++) smoothDt = smoothDt * 2.0f;
            break;
        }
        }
    }

    void SetSmoothing(float weight) {
        if (weight > 1.0f) smoothNew = 1.0f;
        else if (weight < 0.0f) smoothNew = 0.0f;
        else smoothNew = weight;
        smoothOld = 1.0f - smoothNew;
    }
};
SIZE_CHECK(Clock, 0x4C);
OFFSET_CHECK(Clock, dt, 0x1C);
OFFSET_CHECK(Clock, mode, 0x3C);

// Buttons of an InputDevice. No GameCube controller sets L2, R2, SELECT, L3, R3 and 17; their names follow from the soft
// reset (L2 + R2 + START + SELECT) and from the layout of the keyboard device (L3 and R3 are the sticks pressed down).
enum PadButton {
    PADKEY_LEFT = 1,
    PADKEY_DOWN = 2,
    PADKEY_RIGHT = 3,
    PADKEY_UP = 4,
    PADKEY_B = 5,
    PADKEY_A = 6,
    PADKEY_X = 7,
    PADKEY_Y = 8,
    PADKEY_L = 9,
    PADKEY_R = 10,
    PADKEY_L2 = 11,
    PADKEY_R2 = 12,
    PADKEY_START = 13,
    PADKEY_SELECT = 14,
    PADKEY_L3 = 15,
    PADKEY_R3 = 16,
    PADKEY_Z = 18,
    PADKEY_COUNT = 19
};

enum PadAxis {
    PADAXIS_STICK_X = 1,
    PADAXIS_STICK_Y = 2,
    PADAXIS_C_X = 3,
    PADAXIS_C_Y = 4,
    PADAXIS_COUNT = 17
};

// State of a button.
struct PadKey {
    S32 was;              // held in the last frame
    S32 now;              // held in this frame
};

// Base of the input devices (descriptive name; some of its functions are called Controller__*).
class InputDevice {
public:
    PadKey keys[PADKEY_COUNT];
    F32 axes[PADAXIS_COUNT];      // 0x98
    S32 axesOn;                   // 0xDC, otherwise every axis reads 0
    S32 stickIsDpad;              // 0xE0, the stick also presses the direction buttons
    S32 rumbleOn;                 // 0xE4
    // vtable pointer at 0xE8

    InputDevice();                                                                          // 0x801AADF0
    virtual ~InputDevice();                                                                 // slot 0, 0x801AEA84
    virtual const char* GetName() = 0;                                                      // slot 1
    virtual int SetResponse(int axis, int curve, float gain, float lead, float tail) = 0;   // slot 2
    virtual int IsConnected() = 0;                                                          // slot 3
    virtual int IsSoftResetComboHeld();                                                     // slot 4, 0x801AB138
    virtual int StartRumble(int strength, int unused);                                      // slot 5, 0x801AEAB8
    virtual int StartRumbleFor(int ms, int strength, int unused);                           // slot 6, 0x801AEAC0
    virtual int StopRumble(int cancelTimer);                                                // slot 7, 0x801AEAC8
    virtual void BeginFrame();                                                              // slot 8, 0x801AB1F4
    virtual void EndFrame();                                                                // slot 9, 0x801AEAD0
    virtual void InputDevice_v10();                                                         // slot 10, 0x801AEAD4
    virtual int InputDevice_v11();                                                          // slot 11, 0x801AEAD8

    int WasDown(int key) { return keys[key].was; }
    int IsDown(int key) { return keys[key].now; }
    int IsPressed(int key) {
        int on = 0;
        if (!keys[key].was) on = keys[key].now == 1;
        return on;
    }
    float GetAxis(int axis) { return axesOn ? (float)axes[axis] : 0.0f; }
};
SIZE_CHECK(InputDevice, 0xEC);
OFFSET_CHECK(InputDevice, axes, 0x98);
OFFSET_CHECK(InputDevice, axesOn, 0xDC);

// PADStatus of the GameCube library.
struct PadState {
    U16 button;
    S8 stickX;
    S8 stickY;
    S8 cStickX;
    S8 cStickY;
    U8 triggerL;
    U8 triggerR;
    U8 analogA;
    U8 analogB;
    S8 error;             // 0x0A, 0: valid, -1: no controller, -3: transfer failed
    char unk_B;
};
SIZE_CHECK(PadState, 0xC);

class CInputMgr;

// A GameCube controller (descriptive name). Its GetName returns "Controller".
class InputDevicePad : public InputDevice {
public:
    F32 curves[PADAXIS_COUNT][256];   // 0x00EC, axis value of every stick position
    S32 port;                         // 0x44EC
    GP(CInputMgr) manager;            // 0x44F0
    S32 canRumble;                    // 0x44F4
    U32 rumbleEnd;                    // 0x44F8, time in milliseconds, 0 for no end
    U32 rumblePhase;                  // 0x44FC, the motor runs in a frame in which this passes 0xFFFF
    S32 rumbleSpeed;                  // 0x4500, square of the strength
    S32 motorOn;                      // 0x4504

    InputDevicePad(int port, CInputMgr* manager);                                       // 0x801AE1C4
    virtual ~InputDevicePad();                                                          // slot 0, 0x801AE278
    virtual const char* GetName();                                                      // slot 1, 0x801AE2AC
    virtual int SetResponse(int axis, int curve, float gain, float lead, float tail);   // slot 2, 0x801AE2F8
    virtual int IsConnected();                                                          // slot 3, 0x801AE330
    virtual int IsSoftResetComboHeld();                                                 // slot 4, 0x801AE640
    virtual int StartRumble(int strength, int unused);                                  // slot 5, 0x801AE368
    virtual int StartRumbleFor(int ms, int strength, int unused);                       // slot 6, 0x801AE3B4
    virtual int StopRumble(int cancelTimer);                                            // slot 7, 0x801AE420
    virtual void BeginFrame();                                                          // slot 8, 0x801AE470
    virtual void EndFrame();                                                            // slot 9, 0x801AE648

    void SetKey(int key, int down) { keys[key].now = down; }
    void SetAxis(int axis, int position) { axes[axis] = curves[axis][position + 128]; }
};
SIZE_CHECK(InputDevicePad, 0x4508);
OFFSET_CHECK(InputDevicePad, port, 0x44EC);

// Key codes of the controls of a KeyboardDevice. The order up, down, left, right of the sticks is taken from that of the
// direction buttons.
struct KeyboardLayout {
    S32 up;
    S32 down;
    S32 left;
    S32 right;
    S32 stickUp;          // 0x10
    S32 stickDown;
    S32 stickLeft;
    S32 stickRight;
    S32 l3;               // 0x20
    S32 cUp;
    S32 cDown;
    S32 cLeft;
    S32 cRight;           // 0x30
    S32 r3;
    S32 a;
    S32 x;
    S32 y;                // 0x40
    S32 b;
    S32 l;
    S32 r;
    S32 l2;               // 0x50
    S32 r2;
    S32 start;
    S32 select;
};
SIZE_CHECK(KeyboardLayout, 0x60);

// Builds the state of a controller from single keys (descriptive name, its GetName returns "Keyboard"). The game never
// creates one, and the GameCube cannot read the keys.
class KeyboardDevice : public InputDevice {
public:
    S32 unk_EC;
    KeyboardLayout layout;    // 0xF0

    virtual ~KeyboardDevice();                                                          // slot 0, 0x801AEDE8
    virtual const char* GetName();                                                      // slot 1, 0x801AEE1C
    virtual int SetResponse(int axis, int curve, float gain, float lead, float tail);   // slot 2, 0x801AC52C
    virtual int IsConnected();                                                          // slot 3, 0x801AC534
    virtual void BeginFrame();                                                          // slot 8, 0x801AC53C
    virtual void EndFrame();                                                            // slot 9, 0x801AC6B4
};
OFFSET_CHECK(KeyboardDevice, layout, 0xF0);

// Interface of the input manager (descriptive name).
class InputMgrBase {
public:
    // vtable pointer at 0x00

    InputMgrBase();                                                     // sets the vtable, then calls 0x801AEB60
    virtual ~InputMgrBase();                                            // slot 0, 0x801AEB24
    virtual void BeginFrame();                                          // slot 1, 0x801AEB58
    virtual void EndFrame();                                            // slot 2, 0x801AEB5C
    virtual void ResetPlayers();                                        // slot 3, 0x801AEB60, does nothing, for the title screen
    virtual void AssignDevice(int player, unsigned int index);          // slot 4, 0x801AEB64, does nothing
    virtual void InputMgr_v05();                                        // slot 5, 0x801AEB68
    virtual int HasDevice(unsigned int player);                         // slot 6, 0x801AEB6C, always 1
    virtual int IsDeviceAssigned(unsigned int index);                   // slot 7, 0x801AEB74, always 1
    virtual int InputMgr_v08(int index, int);                           // slot 8, 0x801AEB7C, returns index
    virtual unsigned int GetNumDevices() = 0;                           // slot 9
    virtual InputDevice* GetPlayerDevice(unsigned int player) = 0;      // slot 10
    virtual InputDevice* GetDevice(unsigned int index);                 // slot 11, 0x801AEB84, calls GetPlayerDevice
    virtual InputDevice* GetFirstDevice();                              // slot 12, 0x801AEBB8, calls GetPlayerDevice(0)
    virtual int InputMgr_v13();                                         // slot 13, 0x801AEBF0
    virtual unsigned int InputMgr_v14();                                // slot 14, 0x801AEBF8, calls GetNumDevices
};
SIZE_CHECK(InputMgrBase, 0x4);

// The four controllers (name from the recovered functions). Part of the engine at 0x480, gInput points to it.
class CInputMgr : public InputMgrBase {
public:
    enum { kNumDevices = 4 };

    S32 numDevices;                       // 0x04
    GP(InputDevicePad) devices[4];        // 0x08
    PadState pads[4];                     // 0x18, copy of the engine's
    U32 motors[4];                        // 0x48, commands for PADControlAllMotors
    S32 motorsChanged;                    // 0x58
    U32 resetMask;                        // 0x5C, ports to pass to PADReset

    CInputMgr();                                                // 0x801AE734
    virtual ~CInputMgr();                                       // slot 0, 0x801AE7A0
    virtual void BeginFrame();                                  // slot 1, 0x801AE8C8
    virtual void EndFrame();                                    // slot 2, 0x801AE978
    virtual unsigned int GetNumDevices();                       // slot 9, 0x801AEC2C
    virtual InputDevice* GetPlayerDevice(unsigned int player);  // slot 10, 0x801AEC34
};
SIZE_CHECK(CInputMgr, 0x60);
OFFSET_CHECK(CInputMgr, motors, 0x48);

// Actions of a player, mapped to keys by a ControllerMap. The numbers from 9 on need ACTION_SHIFT held as well.
enum { ACTION_SHIFT = 7, ACTION_COUNT = 26 };

// Input of a player: the actions and the stick of one input device (descriptive name). lbl_80404EF0 points to four.
struct ControllerMap {
    GP(InputDevice) device;
    F32 stickX;                       // 0x04
    F32 stickY;                       // 0x08
    F32 stickLength;                  // 0x0C, at most 1
    F32 axisHistory[3];               // 0x10, the last values of axisZ
    S32 unk_1C;
    S32 axisX;                        // 0x20, PadAxis
    S32 axisY;                        // 0x24
    S32 axisZ;                        // 0x28
    S32 stickOnly;                    // 0x2C, the direction buttons do not move the stick
    char unk_30[0x68];
    S32 keys[ACTION_COUNT];           // 0x98, PadButton of an action
    S32 needsShift[ACTION_COUNT];     // 0x100
    S32 shiftAtPress[ACTION_COUNT];   // 0x168, by key: the shift key was held when the key went down
    char unk_1D0[0x30];
    F32 filterX[3];                   // 0x200
    F32 filterY[3];                   // 0x20C
    F32 filterZ[3];                   // 0x218

    int GetKey(int action) { return keys[action]; }
};
SIZE_CHECK(ControllerMap, 0x224);
OFFSET_CHECK(ControllerMap, keys, 0x98);
OFFSET_CHECK(ControllerMap, filterX, 0x200);

// Start settings of the engine, filled in by EngineConfig__SetDefaults and GameApp::Configure (descriptive name).
struct EngineConfig {
    S32 unk_00;
    S32 unk_04;
    S32 unk_08;
    S32 unk_0C;
    S32 unk_10;
    S32 unk_14;
    S32 unk_18;
    S32 unk_1C;
    S32 openFiles;            // 0x20, size of the pools of streams and of handles
    S32 heapHandles;          // 0x24
    S32 heapSize;             // 0x28, of the main heap, which MemInit replaces
    GP(const void) mainHeapPools;     // 0x2C, table of block sizes and counts, which the heap ignores
    GP(const void) virtualHeapPools;  // 0x30, the same for the virtual heap
    // Sizes of the pools of the renderer and the databases
    S32 particles;            // 0x34
    S32 emitters;             // 0x38
    S32 effectHandles;        // 0x3C
    S32 forces;               // 0x40, for WindMgr__Initialize
    S32 attachers;            // 0x44
    S32 swooshStreaks;        // 0x48
    S32 swooshGenerators;     // 0x4C
    S32 scenes;               // 0x50
    S32 sceneNodes;           // 0x54
    S32 textures;             // 0x58
    S32 databaseObjects;      // 0x5C
    S32 databaseRecords;      // 0x60
    S32 chunkHandlers;        // 0x64, for DBFileMgr__Initialize
    S32 matrices;             // 0x68, for MatrixPool__Initialize
    S32 views;                // 0x6C
    S32 attacherInstances;    // 0x70
    char varDir[0x40];        // 0x74, "var\\"
    char varFile[0x40];       // 0xB4, file of console variables, "Tak2.vap"

    void SetSceneCounts(int count, int nodes) { sceneNodes = nodes; scenes = count; }
};
SIZE_CHECK(EngineConfig, 0xF4);
OFFSET_CHECK(EngineConfig, particles, 0x34);
OFFSET_CHECK(EngineConfig, attacherInstances, 0x70);

// System side of the engine: the thread that reads the controllers and watches the reset button (descriptive name).
class EngineBase {
public:
    S32 quit;                         // main leaves its loop when this is 1
    GP(char) vmemEnd;                 // 0x04, end of the auxiliary RAM used as virtual memory
    S32 resetBlocked;                 // 0x08, a reset waits until this is 0
    GP(char) threadStack;             // 0x0C
    char thread[0x318];               // 0x10, OSThread
    GP(void) mainThread;              // 0x328
    PadState pads[4];                 // 0x32C
    char queue[0x20];                 // 0x35C, OSMessageQueue
    GP(void) messages[2];             // 0x37C
    // vtable pointer at 0x384

    EngineBase();                                     // 0x801AC8A0
    virtual ~EngineBase();                            // slot 0, 0x801AEAE0
    virtual int Init(const char* commandLine);        // slot 1, 0x801AEB14
    virtual void Shutdown();                          // slot 2, 0x801AEB1C
    virtual void RunFrame();                          // slot 3, 0x801AEB20
};
SIZE_CHECK(EngineBase, 0x388);

// Where the console prints (descriptive name).
class ConsoleOutput {
public:
    GP(CConsole) console;
    // vtable pointer at 0x04

    virtual ~ConsoleOutput();                         // slot 0, 0x801AEE28
    virtual int Print(const char* text) = 0;          // slot 1
};
SIZE_CHECK(ConsoleOutput, 0x8);

// The output that the engine gives to the console (descriptive name). It drops the text.
class ConsoleLink : public ConsoleOutput {
public:
    ConsoleLink(CConsole* console);                   // 0x801AE1A8
    virtual ~ConsoleLink();                           // slot 0, 0x801AEC54
    virtual int Print(const char* text);              // slot 1, 0x801AE1BC, always 1
};
SIZE_CHECK(ConsoleLink, 0x8);

// Object that the engine would delete at the end; nothing creates one (descriptive name).
struct EngineObject818 {
    S32 unk_00[2];
    // vtable pointer at 0x08

    virtual ~EngineObject818();
};
SIZE_CHECK(EngineObject818, 0xC);

// The engine (name from the recovered functions), the static object gEngineStatic. gEngine points to it.
class CEngine : public EngineBase {
public:
    GP(char) startPath;               // 0x388, argument of Init
    EngineConfig config;              // 0x38C
    CInputMgr input;                  // 0x480
    CSoundMgr sound;                  // 0x4E0
    GP(CConsole) console;             // 0x6F8
    GP(ConsoleLink) consoleLink;      // 0x6FC
    MemoryCard card;                  // 0x700
    GP(EngineObject818) unk_818;      // deleted by Shutdown
    S32 unk_81C;

    CEngine();                                        // 0x801ABEE0
    virtual ~CEngine();                               // slot 0, 0x801ABF7C
    virtual int Init(const char* commandLine);        // slot 1, 0x801AC00C
    virtual void Shutdown();                          // slot 2, 0x801AC230
    virtual void RunFrame();                          // slot 3, 0x801AC300
};
SIZE_CHECK(CEngine, 0x820);
OFFSET_CHECK(CEngine, config, 0x38C);
OFFSET_CHECK(CEngine, input, 0x480);
OFFSET_CHECK(CEngine, sound, 0x4E0);
OFFSET_CHECK(CEngine, console, 0x6F8);
OFFSET_CHECK(CEngine, card, 0x700);

// A part of the program that runs until it is done: the title, the memory card check or a level (descriptive name).
class AppState {
public:
    // vtable pointer at 0x00

    AppState() {}
    virtual ~AppState();              // slot 0, 0x80181250
    virtual int Init() = 0;           // slot 1, 0 if it cannot start
    virtual int Update() = 0;         // slot 2, one frame, 0 when done
    virtual int Exit() = 0;           // slot 3, returns the mode for SetMode
};
SIZE_CHECK(AppState, 0x4);

// The application: runs one AppState at a time (name from the matched functions).
class GameApp {
public:
    // Use of recorded input. kPlaybackStopped: the player ended the playback.
    enum Recording { kNoRecording = 0, kPlayback = 2, kPlaybackDone = 3, kPlaybackStopped = 4 };

    GP(AppState) state;               // running
    GP(AppState) nextState;           // 0x04
    S32 unk_08;
    S32 quit;                         // 0x0C
    S32 recording;                    // 0x10, Recording
    GP(char) recordData;              // 0x14
    GP(char) recordCursor;            // 0x18
    S32 recordSize;                   // 0x1C
    S32 recordPos;                    // 0x20
    char recordName[0x80];            // 0x24
    GP(InputDevice) recordDevice;     // 0xA4, receives the recorded input
    // vtable pointer at 0xA8

    GameApp();                                        // 0x801AB7C4
    virtual ~GameApp();                               // slot 0, 0x801AEA50
    virtual void Configure(EngineConfig* config) = 0; // slot 1
    virtual int GameApp_v02() = 0;                    // slot 2
    virtual void GameApp_v03(int value) = 0;          // slot 3
    virtual int Init();                               // slot 4, 0x801AB81C
    virtual int Update();                             // slot 5, 0x801AB854, 0 when no state is left
    virtual int Shutdown();                           // slot 6, 0x801ABDE0
    virtual void SetMode(int mode) = 0;               // slot 7, called with the result of AppState::Exit
};
SIZE_CHECK(GameApp, 0xAC);
OFFSET_CHECK(GameApp, recordDevice, 0xA4);

// Categories of the profiler, with the names they are registered under.
enum ProfilerSectionId {
    PROFILE_ENTIRE_LOOP = 0,
    PROFILE_RENDER_ASYNC = 1,
    PROFILE_VSYNC = 2,
    PROFILE_RENDER_IMMEDIATE = 3,
    PROFILE_COLLISION_TESTS = 4,
    PROFILE_SPRITE_RENDER = 5,
    PROFILE_PARTICLE_RENDER = 6,
    PROFILE_WALK_SCENE_TREE = 7,
    PROFILE_RENDER_BUCKETS = 8,
    PROFILE_RENDER_SHADOWS = 9,
    PROFILE_CREATE_SHADOWS = 10,
    PROFILE_MASTER_LIST = 11,
    PROFILE_COPY_BONES = 12,
    PROFILE_MOTION_PROCESSING = 13,
    PROFILE_SCRIPT_PROCESSING = 14,
    PROFILE_ANIMATED_HEIGHT_FIELDS = 15,
    PROFILE_FILE_LOAD = 16,
    PROFILE_DBL_PARSE = 17,
    // The steps of an update of the level, registered by Profiler__InitStageTimingBars as "Stage profile: ..."
    PROFILE_STAGE_ADVANCE = 0x12,
    PROFILE_STAGE_BEGIN_FRAME = 0x13,
    PROFILE_STAGE_BUILD_CLUSTER = 0x14,
    PROFILE_STAGE_PROTAGONIST = 0x15,
    PROFILE_STAGE_FIRST_SCATTER = 0x16,
    PROFILE_STAGE_CLUSTER = 0x17,
    PROFILE_STAGE_LAST_SCATTER = 0x18,
    PROFILE_STAGE_NON_PROTAGONIST = 0x19,
    PROFILE_STAGE_ANIMATE = 0x1A,
    PROFILE_STAGE_CHAIN_OBB = 0x1B,
    PROFILE_STAGE_CHAIN_PREP = 0x1C,
    PROFILE_STAGE_ANIM_PROCESS = 0x1D,
    PROFILE_STAGE_CHAIN_SIM = 0x1E,
    PROFILE_STAGE_GARBAGE = 0x1F,
    PROFILE_STAGE_DEBUG = 0x20,
    PROFILE_STAGE_END_FRAME = 0x21,
    PROFILE_GAME_LOGIC = 0x22,
    PROFILE_ENGINE_ADVANCE = 0x23,
    PROFILE_RENDER_MANAGER = 0x24,
    PROFILE_ENV_ACTOR_INIT = 0x25,
    PROFILE_WATER_INIT = 0x26
};

// Times of a category (descriptive name).
struct ProfilerSection {
    U32 ticks[15];                    // time per frame, a ring
    U32 history[100];                 // 0x3C, a longer ring
    long long start;                  // 0x1D0
    U32 overlapping;                  // 0x1D8, 1: runs beside the others, not nested in them
    char name[0x40];                  // 0x1DC
    char unk_21C[0xC];
};
SIZE_CHECK(ProfilerSection, 0x228);
OFFSET_CHECK(ProfilerSection, start, 0x1D0);
OFFSET_CHECK(ProfilerSection, name, 0x1DC);

extern "C" {
extern Clock gTime;
extern CEngine gEngineStatic;
extern GP(CEngine) gEngine;
extern GP(CInputMgr) gInput;
extern GP(GameApp) gGameStatic;
extern GP(ControllerMap) lbl_80404EF0;        // four, one per player
extern GP(ProfilerSection) gProfilerRecords;
extern S32 gProfilerRunning;
extern S32 gProfilerDepth;                    // entries of gProfilerStack
extern S32 gProfilerStack[];
extern long long gTimerLo_A;                  // time of the last Timer__GetMilliseconds call, in ticks
}

#endif
