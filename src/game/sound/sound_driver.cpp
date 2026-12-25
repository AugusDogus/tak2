// SoundDriver, the part of the sound driver that does not depend on the hardware: its banks and listeners. The last function
// is the constructor of StreamQueue.
#define OWNS_8025DAE0
#include "game/functions.h"
#include "game/files.h"
#include "game/offset.h"
#include "game/sound.h"

inline void* operator new(unsigned, void* p) { return p; }

enum { kChunkSoundBank = 0x302 };       // chunk type of a sound bank in a database

extern "C" {
extern void* lbl_803828B0[];      // vtable of SoundDriver
extern void* lbl_80382250[];      // vtable of StreamQueue
extern void* lbl_80382318[];      // vtable of FadeCurve
extern void* lbl_803822C8[];      // vtable of FadeInCurve
extern void* lbl_803822F0[];      // vtable of FadeOutCurve

SoundListener* SoundListener__Construct(void* mem, Mtx44* view);
SoundBank* SoundBank__Construct(void* mem, SoundDriver* driver);
int SoundBank__GetSampleCount(SoundBank* bank);
SoundSample* SoundBank__GetSample(SoundBank* bank, int i);
SoundDef* SoundBank__FindSound(SoundBank* bank, const char* name);
void Dba__BuildPath(const char* name, const char* directory, char* out);
int SoundSample_Pause(SoundSample* sample) asm("SoundSample__PauseChannels");
int SoundSample_Resume(SoundSample* sample) asm("SoundSample__ResumeChannels");
}

// Constructor.
extern "C" SoundDriver* SoundDriver__ConstructBase(SoundDriver* self)
{
    OFF(void**, self, 0x60) = lbl_803828B0;
    new (&self->banks) RingRef<SoundBank>(40, 8);
    self->banks.r->f14 = 1;
    self->outputMode = 1;
    self->listenerCount = 0;
    for (int i = 0; i < 4; i++) self->listeners[i] = 0;
    return self;
}

SoundDriver::~SoundDriver()
{
}

int SoundDriver::GetOutputMode() { return outputMode; }

int SoundDriver::SetOutputMode(int mode)
{
    if (!SupportsOutputMode(mode)) return 0;
    outputMode = mode;
    return 1;
}

int SoundDriver::Shutdown()
{
    UnloadAllBanks();
    return 1;
}

unsigned SoundDriver::GetTime() { return Timer__GetMilliseconds(); }

void SoundDriver::Update()
{
    for (int i = 0; i < listenerCount; i++) listeners[i]->Update();
}

// Loads a bank file and waits for it. The result is the sound bank in the database, 0 if the file cannot be opened.
void* SoundDriver::LoadBank(const char* name)
{
    char path[0x80];
    int data;
    int size;
    int done;
    Dba__BuildPath(name, GetBankDirectory(), path);
    void* file = UberFile__OpenAsync(path, &data, &size);
    void* bank;
    if (file) {
        do {
            LoadIdleCallback();
        } while (FileHandle__WaitForCompletion(file, 0, 0, 0, &done) != 1);
        FileHandle__Close(file, 0);
        int database = Database__LoadFromMemory(path, data, size, 0, 0, 0);
        bank = dblFindSection(kChunkSoundBank, "1000", (void*)database, 0);
    } else {
        bank = 0;
    }
    return bank;
}

// Makes a bank from a chunk of a database, whose data is not needed afterwards.
extern "C" int SoundDriver__LoadBankFromImage(SoundDriver* self, SoundBankFile* file, DatabaseChunk* chunk, GP(SoundBank)* out)
{
    chunk->flags |= kChunkDiscard;
    SoundBank* bank = self->CreateBank();
    if (!bank) return 0;
    if (!bank->LoadFromImage(file)) {
        bank->unloaded = 1;
        self->DestroyBank(bank);
        return 0;
    }
    self->banks.Add(bank);
    *out = bank;
    return 1;
}

int SoundDriver::GetBankCount() { return banks.Count(); }

int SoundDriver::UnloadBank(SoundBank* bank)
{
    int found;
    if (bank) {
        bank->unloaded = 1;
        FreeUnloadedBanks();
        found = 1;
    } else {
        found = 0;
    }
    return found;
}

int SoundDriver::UnloadAllBanks()
{
    for (int i = 0; i < banks.Count(); i++) banks.At(i)->unloaded = 1;
    FreeUnloadedBanks();
    return 1;
}

// Adds a listener, at most 4.
int SoundDriver::PushLevelScope(Mtx44* view)
{
    if (view && listenerCount != 4) {
        listeners[listenerCount] = CreateListener(view);
        if (listeners[listenerCount]) {
            listenerCount++;
            return 1;
        }
    }
    return 0;
}

int SoundDriver::PopAllLevelScopes()
{
    for (int i = 0; i < listenerCount; i++) {
        ReleaseLevelScope(listeners[i]);
        listeners[i] = 0;
    }
    listenerCount = 0;
    return 1;
}

int SoundDriver::GetListenerCount() { return listenerCount; }

SoundListener* SoundDriver::GetListener(int i) { return listeners[i]; }

SoundListener* SoundDriver::NearestListener(Vec3f* pos)
{
    float best = DistSq(*pos, listeners[0]->pos);
    int nearest = 0;
    for (int i = 1; i < listenerCount; i++) {
        float distSq = DistSq(*pos, listeners[i]->pos);
        if (distSq < best) {
            best = distSq;
            nearest = i;
        }
    }
    return listeners[nearest];
}

// Squared distance to the nearest listener.
float SoundDriver::ListenerDistanceSq(Vec3f* pos)
{
    float best = DistSq(*pos, listeners[0]->pos);
    for (int i = 1; i < listenerCount; i++) {
        float distSq = DistSq(*pos, listeners[i]->pos);
        if (distSq < best) best = distSq;
    }
    return best;
}

SoundListener* SoundDriver::CreateListener(Mtx44* view)
{
    return SoundListener__Construct(operator new(sizeof(SoundListener)), view);
}

void SoundDriver::ReleaseLevelScope(SoundListener* listener) { delete listener; }

// Pauses every channel that plays a sample of a bank.
void SoundDriver::PauseChannels()
{
    for (int i = 0; i < banks.Count(); i++) {
        SoundBank* bank = banks.At(i);
        for (int j = 0; j < SoundBank__GetSampleCount(bank); j++) {
            SoundSample* sample = SoundBank__GetSample(bank, j);
            if (sample) SoundSample_Pause(sample);
        }
    }
}

void SoundDriver::ResumeChannels()
{
    for (int i = 0; i < banks.Count(); i++) {
        SoundBank* bank = banks.At(i);
        for (int j = 0; j < SoundBank__GetSampleCount(bank); j++) {
            SoundSample* sample = SoundBank__GetSample(bank, j);
            if (sample) SoundSample_Resume(sample);
        }
    }
}

// The reverb environment with this name, kEaxNone for an unknown one.
extern "C" int EaxEnvironment__FromName(const char* name)
{
    if (!strcasecmp("PADDEDCELL", name)) return kEaxPaddedCell;
    if (!strcasecmp("ROOM", name)) return kEaxRoom;
    if (!strcasecmp("BATHROOM", name)) return kEaxBathroom;
    if (!strcasecmp("LIVINGROOM", name)) return kEaxLivingRoom;
    if (!strcasecmp("STONEROOM", name)) return kEaxStoneRoom;
    if (!strcasecmp("AUDITORIUM", name)) return kEaxAuditorium;
    if (!strcasecmp("CONCERTHALL", name)) return kEaxConcertHall;
    if (!strcasecmp("CAVE", name)) return kEaxCave;
    if (!strcasecmp("ARENA", name)) return kEaxArena;
    if (!strcasecmp("HANGAR", name)) return kEaxHangar;
    if (!strcasecmp("CARPETEDHALLWAY", name)) return kEaxCarpetedHallway;
    if (!strcasecmp("HALLWAY", name)) return kEaxHallway;
    if (!strcasecmp("STONECORRIDOR", name)) return kEaxStoneCorridor;
    if (!strcasecmp("ALLEY", name)) return kEaxAlley;
    if (!strcasecmp("FOREST", name)) return kEaxForest;
    if (!strcasecmp("CITY", name)) return kEaxCity;
    if (!strcasecmp("MOUNTAINS", name)) return kEaxMountains;
    if (!strcasecmp("QUARRY", name)) return kEaxQuarry;
    if (!strcasecmp("PLAIN", name)) return kEaxPlain;
    if (!strcasecmp("PARKINGLOT", name)) return kEaxParkingLot;
    if (!strcasecmp("SEWERPIPE", name)) return kEaxSewerPipe;
    if (!strcasecmp("UNDERWATER", name)) return kEaxUnderwater;
    return kEaxNone;
}

SoundBank* SoundDriver::CreateBank()
{
    return SoundBank__Construct(operator new(sizeof(SoundBank)), this);
}

// Deletes unloaded banks from the end of the list up to the first one that is still in use: the samples are a stack.
void SoundDriver::FreeUnloadedBanks()
{
    for (int i = banks.Count() - 1; i >= 0; i--) {
        SoundBank* bank = banks.Get(i);
        if (!bank->unloaded) return;
        DestroyBank(bank);
        banks.Delete(i);
    }
}

void SoundDriver::DestroyBank(SoundBank* bank) { delete bank; }

// Looks in all banks; *bank becomes the bank that has the sound, or 0.
SoundDef* SoundDriver::FindSound(const char* name, GP(SoundBank)* bank)
{
    if (name && *name) {
        for (int i = 0; i < banks.Count(); i++) {
            SoundBank* candidate = banks.At(i);
            SoundDef* def = SoundBank__FindSound(candidate, name);
            if (def) {
                if (bank) *bank = candidate;
                return def;
            }
        }
    }
    if (bank) *bank = 0;
    return 0;
}

// Constructors of the two fade curves of a queue.
static inline void ConstructFadeIn(FadeInCurve* curve)
{
    OFF(void**, curve, 8) = lbl_80382318;
    curve->scale = 1.0f;
    curve->start = 0.0f;
    curve->length = 1.0f;
    OFF(void**, curve, 8) = lbl_803822C8;
}
static inline void ConstructFadeOut(FadeOutCurve* curve)
{
    OFF(void**, curve, 8) = lbl_80382318;
    curve->scale = 1.0f;
    curve->start = 0.0f;
    curve->length = 1.0f;
    OFF(void**, curve, 8) = lbl_803822F0;
}

// Constructor of StreamQueue.
extern "C" StreamQueue* StreamQueue__Construct(StreamQueue* self)
{
    OFF(void**, self, 0xB0) = lbl_80382250;
    ConstructFadeIn(&self->fadeIn);
    ConstructFadeOut(&self->fadeOut);
    new (&self->requests) List<StreamRequest>;
    self->driver = 0;
    self->hasPath = 0;
    self->path[0] = 0;
    self->volume = 1.0f;
    self->stream = 0;
    self->onStart = 0;
    self->onStop = 0;
    self->user = 0;
    self->started = 0;
    self->cycle = 0;
    self->paused = 0;
    self->delayFrames = 0;
    self->trackVolume = 1.0f;
    self->fadeMode = kStreamSteady;
    self->nextUpdate = 0;
    return self;
}
