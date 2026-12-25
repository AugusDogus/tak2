// Sound groups: voices that share a limited number of channels, their second names, and the 2D and 3D kinds.
#define OWNS_802684E0
#include "game/functions.h"
#include "game/offset.h"
#include "game/sound.h"

inline void* operator new(unsigned, void* p) { return p; }

extern "C" {
extern const char soundGroupVtable[] asm("_vt.10SoundGroup");
extern const char soundGroup2DVtable[] asm("_vt.12SoundGroup2D");
extern const char soundGroup3DVtable[] asm("_vt.12SoundGroup3D");

// The voice functions with their real types.
Voice2D* Voice2D_Construct(void* self, SfxPlayer* player, SoundDef* def) asm("Voice2D__Construct");
Voice3D* Voice3D_Construct(void* self, SfxPlayer* player, SoundDef* def) asm("Voice3D__Construct");
SfxPlayer* Voice_GetPlayer(Voice* self) asm("Voice__GetPlayer");
SoundDef* Voice_GetDef(Voice* self) asm("Voice__GetDef");
void Voice_SetChannel(Voice* self, SoundChannel* channel) asm("Voice__SetChannel");
VoiceHandle* VoiceHandle_Construct(void* self, Voice* voice) asm("VoiceHandle__Construct");
SoundSample* SoundDef_GetSample(SoundDef* def) asm("SoundDef__GetSample");
SoundChannel* CreateChannel(SoundSample* sample, const char* name) asm("SoundChannel__Create");   // the name is not used

void Voice__Reclaim(Voice* self, int now);
U32 Voice__GetNextRetry(Voice* self);
void Voice__ScheduleRetry(Voice* self, int now);
int Voice__IsFinished(Voice* self);
U32 Voice__GetNextUpdate(Voice* self);
void Voice__SetHandle(Voice* self, VoiceHandle* handle);
VoiceHandle* Voice__GetHandle(Voice* self);
void Voice__Pause(Voice* self);
void Voice__Resume(Voice* self);
int Voice__IsPaused(Voice* self);
int Voice__IsOneShot(Voice* self);
int Voice__IsLooped_802689FC(Voice* self);

void SoundGroup__ReleaseVoice(SoundGroup* self, Voice* voice);
Voice* SoundGroup__NextVoiceForPlayer(SoundGroup* self, SfxPlayer* player, Voice* previous);
int SoundGroup__ReclaimVoice(SoundGroup* self, Voice* candidate);
void SoundGroup__OnReclaim(SoundGroup* self, Voice* voice);
void SoundGroup__ReleaseAllVoices(SoundGroup* self);
}

// The voices of the pools are constructed only if there was memory for them.
static inline Voice* ConstructVoice(Voice2D* voice, SfxPlayer* player, SoundDef* def)
{
    if (!voice) return 0;
    return Voice2D_Construct(voice, player, def);
}
static inline Voice* ConstructVoice(Voice3D* voice, SfxPlayer* player, SoundDef* def)
{
    if (!voice) return 0;
    return Voice3D_Construct(voice, player, def);
}

// Constructor of SoundGroupAlias.
extern "C" SoundGroupAlias* SoundGroupAlias__Construct(SoundGroupAlias* self, const char* name, SoundGroup* group)
{
    strncpy(self->name, name, sizeof(self->name) - 1);
    self->group = group;
    self->name[sizeof(self->name) - 1] = 0;
    return self;
}

extern "C" const char* SoundGroupAlias__GetName(SoundGroupAlias* self) { return self->name; }

extern "C" SoundGroup* SoundGroupAlias__GetGroup(SoundGroupAlias* self) { return self->group; }

extern "C" SoundGroup* SoundGroup__Construct(SoundGroup* self, const char* name, SoundDriver* driver, int maxChannels, VoiceReclaim* reclaim)
{
    OFF(const char*, self, 0x64) = soundGroupVtable;
    self->driver = driver;
    self->reclaim = reclaim;
    new (&self->voices) List<Voice>;
    strncpy(self->name, name, sizeof(self->name) - 1);
    self->name[sizeof(self->name) - 1] = 0;
    self->maxChannels = maxChannels;
    self->peakChannels = 0;
    self->reclaimCount = 0;
    return self;
}

SoundGroup::~SoundGroup()
{
    DebugPrintf("Sound Group %s used a maximum of %d voices of %d. %d reclaims attempted.\n", name, peakChannels, maxChannels, reclaimCount);
}

extern "C" const char* SoundGroup__GetName(SoundGroup* self) { return self->name; }

extern "C" int SoundGroup__CountActiveChannels(SoundGroup* self)
{
    int count = 0;
    for (Voice* voice = self->voices.head; voice; voice = voice->next)
        if (Voice__HasChannel(voice)) count++;
    return count;
}

extern "C" int SoundGroup__GetMaxChannels(SoundGroup* self) { return self->maxChannels; }

// Makes a voice and the handle to it; it has no channel yet.
extern "C" Voice* SoundGroup__CreateVoice(SoundGroup* self, SfxPlayer* player, SoundDef* def)
{
    Voice* voice = self->NewVoice(player, def);
    if (!voice) return 0;
    VoiceHandle* handle = VoiceHandle_Construct(VoiceHandle__Alloc(sizeof(VoiceHandle)), voice);
    SfxPlayer__GetName(player);   // the name of the player, not used
    if (!handle) {
        SoundGroup__ReleaseVoice(self, voice);
        return 0;
    }
    Voice__SetHandle(voice, handle);
    self->voices.AddTail(voice);
    return voice;
}

// Gives the voice a channel, if necessary that of another voice. If that fails, a voice that is not looped is released.
extern "C" int SoundGroup__StartVoice(SoundGroup* self, Voice* voice)
{
    if (!voice) return 0;
    if (Voice__HasChannel(voice)) return 1;
    const char* name = Voice_GetDef(voice)->name;
    SoundSample* sample = SoundDef_GetSample(Voice_GetDef(voice));
    if (sample) {
        SoundChannel* channel = 0;
        if (voice->Start()) {
            channel = CreateChannel(sample, name);
            if ((channel && SoundGroup__CountActiveChannels(self) < self->maxChannels)
                || (self->reclaimCount++, SoundGroup__ReclaimVoice(self, voice))) {
                if (!channel) channel = CreateChannel(sample, name);
                if (channel) {
                    Voice_SetChannel(voice, channel);
                    return 1;
                }
            }
        }
        if (channel) SoundChannel__Release(sample, channel);
        if (Voice__IsOneShot(voice)) SoundGroup__ReleaseVoice(self, voice);
    }
    return 0;
}

// Deletes the voice; its handle stays and becomes empty.
extern "C" void SoundGroup__ReleaseVoice(SoundGroup* self, Voice* voice)
{
    if (voice) {
        VoiceHandle* handle = Voice__GetHandle(voice);
        if (handle) VoiceHandle__ClearVoice(handle);
        self->voices.Remove(voice);
        self->FreeVoice(voice);
    }
}

// Pauses all voices.
extern "C" void SoundGroup__Pause(SoundGroup* self)
{
    for (Voice* voice = self->voices.head; voice; voice = voice->next) Voice__Pause(voice);
}

// Resumes all voices.
extern "C" void SoundGroup__Resume(SoundGroup* self)
{
    for (Voice* voice = self->voices.head; voice; voice = voice->next) Voice__Resume(voice);
}

// Updates the voices, releases the finished ones and restarts looped ones that lost their channel.
extern "C" void SoundGroup__Update(SoundGroup* self)
{
    int active = 0;
    unsigned now = self->driver->GetTime();
    Voice* next;
    Voice* voice;
    for (voice = self->voices.head; voice; voice = next) {
        next = voice->next;
        if (Voice__GetNextUpdate(voice) && now >= Voice__GetNextUpdate(voice)) voice->Update(now);
        if (Voice__HasChannel(voice)) active++;
        if (Voice__IsFinished(voice)) SoundGroup__ReleaseVoice(self, voice);
    }
    if (active > self->peakChannels) self->peakChannels = active;
    for (voice = self->voices.head; voice; voice = voice->next) {
        if (Voice__IsLooped_802689FC(voice)) {
            if (!Voice__IsPaused(voice) && !Voice__HasChannel(voice) && now >= Voice__GetNextRetry(voice)) {
                if (SoundGroup__StartVoice(self, voice)) voice->PlayChannel(now);
                else Voice__ScheduleRetry(voice, now);
            }
        }
    }
}

extern "C" Voice* SoundGroup__FirstVoiceForPlayer(SoundGroup* self, SfxPlayer* player) { return SoundGroup__NextVoiceForPlayer(self, player, 0); }

// The next voice of the player after the previous one (0: the first); without a player any voice.
extern "C" Voice* SoundGroup__NextVoiceForPlayer(SoundGroup* self, SfxPlayer* player, Voice* previous)
{
    Voice* voice = previous;
    if (!voice) voice = self->voices.head;
    else voice = voice->next;
    while (voice && player) {
        if (player == Voice_GetPlayer(voice)) break;
        voice = voice->next;
    }
    return voice;
}

// Takes a channel from the voice that the policy of the group chooses; 0 if none may be taken for the candidate.
extern "C" int SoundGroup__ReclaimVoice(SoundGroup* self, Voice* candidate)
{
    if (!self->voices.head) return 0;
    Voice* voice = self->reclaim->Pick(self->driver, self->voices.head, candidate);
    SoundGroup__OnReclaim(self, voice);
    if (!voice) return 0;
    if (Voice__IsOneShot(voice)) SoundGroup__ReleaseVoice(self, voice);
    else Voice__Reclaim(voice, self->driver->GetTime());
    return 1;
}

// Empty; called with the voice that loses its channel.
extern "C" void SoundGroup__OnReclaim(SoundGroup* self, Voice* voice) {}

// Releases all voices.
extern "C" void SoundGroup__ReleaseAllVoices(SoundGroup* self)
{
    Voice* voice;
    while ((voice = self->voices.head) != 0) SoundGroup__ReleaseVoice(self, voice);
}

// Constructor of SoundGroup2D.
extern "C" SoundGroup2D* SoundGroup2D__Construct(SoundGroup2D* self, const char* name, SoundDriver* driver, int maxChannels, VoiceReclaim* reclaim)
{
    SoundGroup__Construct(self, name, driver, maxChannels, reclaim);
    OFF(const char*, self, 0x64) = soundGroup2DVtable;
    new (&self->pool) NodePool<Voice2D>(8, 8);
    return self;
}

SoundGroup2D::~SoundGroup2D() { SoundGroup__ReleaseAllVoices(this); }

int SoundGroup2D::GetKind() { return kSound2D; }

Voice* SoundGroup2D::NewVoice(SfxPlayer* player, SoundDef* def)
{
    Voice2D* voice = pool.Alloc();
    return ConstructVoice(voice, player, def);
}

void SoundGroup2D::FreeVoice(Voice* voice) { pool.Free((Voice2D*)voice); }

// Constructor of SoundGroup3D.
extern "C" SoundGroup3D* SoundGroup3D__Construct(SoundGroup3D* self, const char* name, SoundDriver* driver, int maxChannels, VoiceReclaim* reclaim)
{
    SoundGroup__Construct(self, name, driver, maxChannels, reclaim);
    OFF(const char*, self, 0x64) = soundGroup3DVtable;
    new (&self->pool) NodePool<Voice3D>(8, 8);
    return self;
}

SoundGroup3D::~SoundGroup3D() { SoundGroup__ReleaseAllVoices(this); }

int SoundGroup3D::GetKind() { return kSound3D; }

Voice* SoundGroup3D::NewVoice(SfxPlayer* player, SoundDef* def)
{
    Voice3D* voice = pool.Alloc();
    return ConstructVoice(voice, player, def);
}

void SoundGroup3D::FreeVoice(Voice* voice) { pool.Free((Voice3D*)voice); }
