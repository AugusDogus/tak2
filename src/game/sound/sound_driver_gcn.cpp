// SoundDriverGcn, the sound hardware of the GameCube: creation, start and end, sample rate and output mode.
#define OWNS_80260044
#include "game/functions.h"
#include "game/sound.h"
#include "game/offset.h"

extern "C" {
void* SoundDriver__ReverbAlloc(int size);
int SoundDriver__ReverbFree(void* block);
SoundDriverGcn* SoundDriver__Construct(SoundDriverGcn* self);

void ARQInit();
void AIInit(void* stack);
void AXInit();
void ARStartDMA(int toMainMemory, void* mainMemory, int aram, int size);
int ARGetDMAStatus();
void DCStoreRange(void* start, int size);
void AISetStreamVolLeft(int volume);
void AISetStreamVolRight(int volume);
void AISetStreamPlayState(int on);
void AISetDSPSampleRate(int rate);

extern char lbl_80382740[];                 // vtable of SoundDriverGcn
extern F32 lbl_80405790;                    // output rate in Hz
}

// AXFX hook: allocates memory for the reverb.
extern "C" void* SoundDriver__ReverbAlloc(int size)
{
    void* block = MemAlloc(size, 32);
    MemDebugStub(block);
    return block;
}

// AXFX hook: frees memory of the reverb.
extern "C" int SoundDriver__ReverbFree(void* block)
{
    return MemFree(block);
}

// Creates and starts the driver at 32 kHz; path is the directory of the sound files. 0 on failure.
extern "C" SoundDriver* SoundDriver__Create(int arg, const char* path)
{
    SoundDriver* driver = SoundDriver__Construct((SoundDriverGcn*)operator new(sizeof(SoundDriverGcn)));
    if (driver == 0) return 0;
    strcpy(driver->path, path);
    if (!driver->Initialize(arg)) {
        delete driver;
        return 0;
    }
    if (!driver->SetSampleRate(32000, 1)) {
        driver->Shutdown();
        delete driver;
        return 0;
    }
    return driver;
}

template <class T> static inline void InitList(List<T>* list)
{
    list->tail = 0;
    list->head = 0;
    list->owns = 0;
    list->count = 0;
}

// Constructor of SoundDriverGcn.
extern "C" SoundDriverGcn* SoundDriver__Construct(SoundDriverGcn* self)
{
    SoundDriver__ConstructBase((char*)self);
    OFF(void*, self, 0x60) = lbl_80382740;
    InitList(&self->channels);
    InitList(&self->usedNodes);
    InitList(&self->freeNodes);
    self->ref = 0;
    self->axStream = 0;
    self->outputMode = self->SoundDriverGcn::GetOutputMode();
    return self;
}

SoundDriverGcn::~SoundDriverGcn()
{
    SoundDriverGcn::Shutdown();
}

// Callback of the auxiliary bus.
extern "C" void SoundDriver__ReverbCallback(int buffers, int reverb)
{
    AXFXReverbStdCallback(buffers, reverb);
}

// Starts the audio libraries, takes the auxiliary RAM behind the virtual memory and clears its first 0x400 bytes.
int SoundDriverGcn::Initialize(int)
{
    lbl_80405794 = this;
    ARQInit();
    AIInit(0);
    AXInit();
    AXSetCompressor(0);
    MIXInit();
    AXRegisterCallback((void*)SoundDriver__AxFrameCallback);
    AXFXSetHooks((void*)SoundDriver__ReverbAlloc, (void*)SoundDriver__ReverbFree);
    CEngine* engine = gEngine;
    reverbEnvironment = 0;
    int start = ((int)engine->vmemEnd + 7) & ~7;
    aramStart = start;
    aramSilence = start;
    void* silence = MemAlloc(0x400, 32);
    memset(silence, 0, 0x400);
    DCStoreRange(silence, 0x400);
    ARStartDMA(0, silence, aramSilence, 0x400);
    while (ARGetDMAStatus()) {}
    MemFree(silence);
    int top = aramSilence + 0x400;
    aramStart = top;
    aramTop = top;
    int size = (ARGetSize() + 7) & ~7;
    aramSize = size;
    aramEnd = size;
    SoundDriverRef* cell = new SoundDriverRef;
    cell->driver = this;
    ref = cell;
    if (!cell) return 0;
    for (int i = 0; i < 64; i++) {
        nodes[i].voice = 0;
        freeNodes.AddHead(&nodes[i]);
    }
    AISetStreamVolLeft(0);
    AISetStreamVolRight(0);
    AISetStreamPlayState(0);
    fn_80262DAC(0);
    return 1;
}

int SoundDriverGcn::Shutdown()
{
    SoundDriverRef* cell = ref;
    if (cell) {
        delete cell;
        ref = 0;
    }
    return 1;
}

// Takes 32000 or 48000 Hz.
int SoundDriverGcn::SetSampleRate(int rate, int)
{
    switch (rate) {
    default:
        return 0;
    case 32000:
        lbl_80405790 = 32000.0f;
        AISetDSPSampleRate(0);
        break;
    case 48000:
        lbl_80405790 = 48000.0f;
        AISetDSPSampleRate(1);
        break;
    }
    int mode = GetOutputMode();
    outputMode = mode;
    SetOutputMode(mode);
    return 1;
}

// 1: stereo, as set in the console's menu.
int SoundDriverGcn::GetOutputMode()
{
    if (!OSGetSoundMode()) return 0;
    return 1;
}
