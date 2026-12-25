// The entry point, the system side of the engine (start of the hardware, reset, thread that reads the controllers) and
// the constructors of the memory card.
#define OWNS_801AADF0
#include "game/functions.h"
#include "game/files.h"
#include "game/gfx.h"
#include "game/offset.h"

// Actions of OSResetSystem: start the game again, or restart the console.
enum { OS_RESET_RESTART = 0, OS_RESET_HOTRESET = 1 };

// Buttons of PadState that reset the game: START, X and B.
enum { PAD_RESET_COMBO = 0x1000 | 0x0400 | 0x0200 };

enum {
    kVirtualMemorySize = 0xC00000,
    kVirtualMemoryCache = 0x180000,     // main memory that holds its pages
    kThreadStackSize = 0x1000
};

extern "C" {
extern S32 lbl_804055C8;            // FileError of the disc drive, 0 when it is fine
void OSInit();
void OSResumeThread(void* thread);
void OSSuspendThread(void* thread);
int OSGetResetButtonState();
void OSResetSystem(int reset, int resetCode, int forceMenu);
void DVDInit();
void DVDSetAutoFatalMessaging(int on);
int DVDGetDriveStatus();
int DVDCheckDisk();
void VIInit();
void VISetBlack(int black);
void VIFlush();
void VIWaitForRetrace();
void PADInit();
int PADRead(PadState* pads);
void CARDInit();
void ARInit(int* stack, int entries);
void EngineBase__InitializeSystem(EngineBase* self, int argc, char** argv);
void EngineBase__SystemThread(EngineBase* self);
void EngineBase__Reset(EngineBase* self, int reset, int resetCode, int forceMenu);
}

StorageDevice::StorageDevice() {
    version = 0xBADBAD;
    initialised = 0;
    unk_04 = 0;
}

extern "C" int main(int argc, char** argv) {
    CEngine* engine = gEngine;
    EngineBase__InitializeSystem(engine, argc, argv);
    int length = 0;
    int i;
    for (i = 1; i < argc; i++) {
        int withSpace = length + 1;
        length = withSpace + strlen(argv[i]);
    }
    for (i = 0; i < argc; i++) DebugPrintf("arg %d = %s\n", i, argv[i]);
    char* commandLine = new char[length + 1];
    commandLine[0] = 0;
    for (i = 1; i < argc; i++) {
        strcat(commandLine, argv[i]);
        if (i != argc - 1) strcat(commandLine, " ");
    }
    DebugPrintf("Command line: %s\n", commandLine);
    engine->Init(commandLine);
    if (commandLine) delete[] commandLine;
    while (engine->quit != 1) engine->RunFrame();
    engine->Shutdown();
    return 0;
}

EngineBase::EngineBase() {
    quit = 0;
    gGfxContext = CGfxContext__ctor((CGfxContext*)operator new(sizeof(CGfxContext)));
    resetBlocked = 0;
}

extern "C" {
void EngineBase__Quit(EngineBase* self) { self->quit = 1; }

// Starts the libraries of the console, the virtual memory in the auxiliary RAM, and the thread.
void EngineBase__InitializeSystem(EngineBase* self, int argc, char** argv) {
    OSInit();
    DVDInit();
    DVDSetAutoFatalMessaging(1);
    VIInit();
    PADInit();
    CARDInit();
    ARInit(0, 0);
    char* base = ARGetBaseAddress();
    VMInit(kVirtualMemoryCache, base, kVirtualMemorySize);
    self->vmemEnd = base + kVirtualMemorySize;
    self->mainThread = OSGetCurrentThread();
    char* stack = new char[kThreadStackSize];
    self->threadStack = stack;
    OSCreateThread(self->thread, (void*)EngineBase__SystemThread, self, stack + kThreadStackSize, kThreadStackSize, 1, 1);
    OSInitMessageQueue(self->queue, self->messages, 2);
    OSResumeThread(self->thread);
}

// Asks the thread for a reset. `request` holds the three arguments of OSResetSystem.
void EngineBase__RequestReset(EngineBase* self, int* request) { OSSendMessage(self->queue, request, 1); }

// The thread, once per retrace: carries out requests for a reset, reads the controllers, checks the disc drive and
// watches the reset button, which works when it is let go. The reset combo of the first controller works after 750 ms,
// but not if it is held when the thread starts: it must be up for 500 ms first. `held` has no value until then.
void EngineBase__SystemThread(EngineBase* self) {
    int buttonWasDown = 0;
    unsigned last = Timer__GetMilliseconds();
    int pending = 0;
    int grace = 500;
    unsigned held;
    for (;;) {
        VIWaitForRetrace();
        int* request;
        if (OSReceiveMessage(self->queue, &request, 0)) EngineBase__Reset(self, request[0], request[1], request[2]);
        unsigned now = Timer__GetMilliseconds();
        int elapsed = now - last;
        last = now;
        PADRead(self->pads);
        if ((self->pads[0].button & PAD_RESET_COMBO) == PAD_RESET_COMBO) {
            if (grace == 0) held += elapsed;
        } else {
            if (grace > 0) {
                grace -= elapsed;
                if (grace < 0) grace = 0;
            } else if (grace < 0) {
                grace += elapsed;
                if (grace > 0) grace = 0;
            }
            held = 0;
        }
        lbl_804055C8 = DVD__MapStatusToFileError(DVDGetDriveStatus(), 0);
        // No input while there is a message about the disc.
        if (lbl_804055C8) {
            for (int i = 0; i < CInputMgr::kNumDevices; i++) {
                self->pads[i].stickX = 0;
                self->pads[i].stickY = 0;
                self->pads[i].cStickX = 0;
                self->pads[i].cStickY = 0;
                self->pads[i].button = 0;
                self->pads[i].triggerL = 0;
                self->pads[i].triggerR = 0;
                self->pads[i].analogA = 0;
                self->pads[i].analogB = 0;
            }
        }
        int buttonDown = OSGetResetButtonState() ? 1 : 0;
        if (!pending) {
            if ((!buttonDown && buttonWasDown) || held > 749) {
                if (self->resetBlocked) pending = 1;
                else if (DVDCheckDisk()) EngineBase__Reset(self, OS_RESET_RESTART, 0, 0);
                else EngineBase__Reset(self, OS_RESET_HOTRESET, 0, 0);
            }
        } else if (!self->resetBlocked) {
            if (DVDCheckDisk()) EngineBase__Reset(self, OS_RESET_RESTART, 0, 0);
            else EngineBase__Reset(self, OS_RESET_HOTRESET, 0, 0);
        }
        buttonWasDown = buttonDown;
    }
}

// Stops the main thread, the picture and the rumble motors, then resets. Does not return.
void EngineBase__Reset(EngineBase* self, int reset, int resetCode, int forceMenu) {
    OSSuspendThread(self->mainThread);
    GXAbortFrame();
    VISetBlack(1);
    VIFlush();
    VIWaitForRetrace();
    if (gInput) {
        gInput->BeginFrame();
        for (unsigned i = 0; i < gInput->GetNumDevices(); i++) {
            InputDevice* device = gInput->GetPlayerDevice(i);
            if (device) device->StopRumble(1);
        }
        gInput->EndFrame();
    }
    VIWaitForRetrace();
    OSResetSystem(reset, resetCode, forceMenu);
}
}

MemoryCard::MemoryCard() {
    banner = text + 0x21;
    fileName = text;
    // Work areas of the CARD library for the two slots. Heap__SetNextAlign sets the alignment of the next block.
    Heap__SetNextAlign(0x20);
    OFF(char*, this, 0x54) = new char[2 * 0xA000];
    OFF(char*, this, 0x58) = OFF(char*, this, 0x54) + 0xA000;
    Heap__SetNextAlign(0x20);
    work = new char[0x10000];
    memset(comment, ' ', sizeof(comment));
    hasComment = 0;
}
