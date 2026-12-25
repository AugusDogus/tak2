// The GameCube controllers: buttons, sticks and the rumble motor, and the manager of the four ports. Also the
// object that links the engine to the console.
#define OWNS_801ACD7C
#include "game/functions.h"
#include "game/engine.h"

extern "C" {
extern U32 lbl_80405658;                        // time of the last Timer__GetMilliseconds call in milliseconds

void PADReset(U32 mask);

int CInputMgr__Init(CInputMgr* manager);
void CInputMgr__Shutdown(CInputMgr* manager);
}

// Buttons in PadState::button.
enum PadStateButton {
    kPadLeft = 0x0001,
    kPadRight = 0x0002,
    kPadDown = 0x0004,
    kPadUp = 0x0008,
    kPadZ = 0x0010,
    kPadR = 0x0020,
    kPadL = 0x0040,
    kPadA = 0x0100,
    kPadB = 0x0200,
    kPadX = 0x0400,
    kPadY = 0x0800,
    kPadStart = 0x1000
};

// PadState::error
enum { kPadNoController = -1, kPadTransferFailed = -3 };

// Commands for PADControlAllMotors.
enum { kMotorStop = 0, kMotorRumble = 1 };

inline InputDevice::~InputDevice() {}
inline InputMgrBase::InputMgrBase() { ResetPlayers(); }
inline InputMgrBase::~InputMgrBase() {}

static inline void SetMotor(CInputMgr* manager, int port, int command) {
    manager->motors[port] = command;
    manager->motorsChanged = 1;
}

ConsoleLink::ConsoleLink(CConsole* console) : console(console) {}

int ConsoleLink::ConsoleLink_v01() { return 1; }

InputDevicePad::InputDevicePad(int port, CInputMgr* manager) {
    for (int axis = 0; axis < PADAXIS_COUNT; axis++) SetResponse(axis, 0, 1.0f, 15.0f, 39.0f);
    this->port = port;
    this->manager = manager;
    canRumble = 1;
    rumbleEnd = 0;
    rumblePhase = 0;
    rumbleSpeed = 0;
    motorOn = 0;
    SetMotor(manager, port, kMotorStop);
    rumbleOn = 1;
}

InputDevicePad::~InputDevicePad() {}

const char* InputDevicePad::GetName() {
    if (!IsConnected()) return 0;
    return "Controller";
}

// Fills the response curve of an axis. In each direction the first lead percent of the way read 0, the last tail percent
// 1; curve and gain set the shape between them.
int InputDevicePad::SetResponse(int axis, int curve, float gain, float lead, float tail) {
    Controller__BuildResponseCurve(this, curves[axis], 256, curve, gain, lead, tail);
    return 1;
}

// A failed transfer still counts as connected.
int InputDevicePad::IsConnected() {
    PadState* pad = &manager->pads[port];
    return pad->error == 0 || pad->error == kPadTransferFailed;
}

// Starts the motor until StopRumble. A timed rumble is not interrupted.
int InputDevicePad::StartRumble(int strength, int unused) {
    if (!rumbleOn) return 0;
    if (!canRumble) return 0;
    if (rumbleEnd) return 0;
    rumbleEnd = 0;
    rumblePhase = 0;
    rumbleSpeed = strength * strength;
    return 1;
}

int InputDevicePad::StartRumbleFor(int ms, int strength, int unused) {
    if (!StartRumble(strength, unused)) return 0;
    rumbleEnd = lbl_80405658 + ms;
    return 1;
}

int InputDevicePad::StopRumble(int cancelTimer) {
    if (cancelTimer) rumbleEnd = 0;
    return StartRumble(0, 0);
}

void InputDevicePad::BeginFrame() {
    InputDevice::BeginFrame();
    PadState* pad = &manager->pads[port];
    if (pad->error != 0) {
        if (pad->error == kPadNoController) manager->resetMask |= 0x80000000u >> port;
        pad->stickX = 0;
        pad->stickY = 0;
        pad->cStickX = 0;
        pad->cStickY = 0;
        pad->button = 0;
        pad->triggerL = 0;
        pad->triggerR = 0;
        pad->analogA = 0;
        pad->analogB = 0;
    }
    SetAxis(PADAXIS_STICK_X, pad->stickX);
    SetAxis(PADAXIS_STICK_Y, pad->stickY);
    SetAxis(PADAXIS_C_X, pad->cStickX);
    SetAxis(PADAXIS_C_Y, pad->cStickY);
    SetKey(PADKEY_LEFT, (pad->button & kPadLeft) != 0);
    SetKey(PADKEY_RIGHT, (pad->button & kPadRight) != 0);
    SetKey(PADKEY_UP, (pad->button & kPadUp) != 0);
    SetKey(PADKEY_DOWN, (pad->button & kPadDown) != 0);
    SetKey(PADKEY_START, (pad->button & kPadStart) != 0);
    SetKey(14, 0);
    SetKey(PADKEY_A, (pad->button & kPadA) != 0);
    SetKey(PADKEY_B, (pad->button & kPadB) != 0);
    SetKey(PADKEY_X, (pad->button & kPadX) != 0);
    SetKey(PADKEY_Y, (pad->button & kPadY) != 0);
    SetKey(PADKEY_Z, (pad->button & kPadZ) != 0);
    SetKey(PADKEY_R, (pad->button & kPadR) != 0);
    SetKey(12, 0);
    SetKey(16, 0);
    SetKey(PADKEY_L, (pad->button & kPadL) != 0);
    SetKey(11, 0);
    SetKey(15, 0);
    SetKey(17, 0);
    Controller__DeriveStickDirections(this);
}

int InputDevicePad::IsSoftResetComboHeld() { return 0; }

// Drives the motor, which is only on or off: the strength sets in how many frames it is on.
void InputDevicePad::EndFrame() {
    if (rumbleEnd != 0 && rumbleEnd <= lbl_80405658) {
        StopRumble(1);
        rumbleEnd = 0;
    }
    if (rumbleSpeed == 0) {
        if (motorOn != 0) {
            motorOn = 0;
            SetMotor(manager, port, kMotorStop);
        }
    } else {
        rumblePhase += rumbleSpeed;
        if (rumblePhase > 0xFFFF) {
            rumblePhase = 0;
            if (motorOn != 1) {
                motorOn = 1;
                SetMotor(manager, port, kMotorRumble);
            }
        }
    }
}

CInputMgr::CInputMgr() {
    numDevices = 0;
    for (int i = 0; i < kNumDevices; i++) devices[i] = 0;
}

CInputMgr::~CInputMgr() { CInputMgr__Shutdown(this); }

extern "C" {

int CInputMgr__Init(CInputMgr* manager) {
    for (int i = 0; i < CInputMgr::kNumDevices; i++) {
        manager->devices[i] = new InputDevicePad(i, manager);
        manager->numDevices++;
    }
    return 1;
}

// Deletes the devices.
void CInputMgr__Shutdown(CInputMgr* manager) {
    for (int i = 0; i < CInputMgr::kNumDevices; i++) {
        if (manager->devices[i]) {
            delete manager->devices[i];
            manager->devices[i] = 0;
        }
    }
}

}

// Takes over the state the controller thread of the engine has read.
void CInputMgr::BeginFrame() {
    struct PadStates { PadState pads[4]; };
    *(PadStates*)pads = *(PadStates*)gEngine->pads;
    resetMask = 0;
    for (unsigned int i = 0; i < kNumDevices; i++) {
        if (devices[i]) devices[i]->BeginFrame();
    }
}

void CInputMgr::EndFrame() {
    if (motorsChanged) PADControlAllMotors(motors);
    if (resetMask) PADReset(resetMask);
    for (unsigned int i = 0; i < kNumDevices; i++) {
        if (devices[i]) devices[i]->EndFrame();
    }
}
