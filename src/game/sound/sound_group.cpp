// Sound groups: voices that share a limited number of channels, their second names, and the 2D and 3D kinds.
#include "game/functions.h"
#include "game/sound.h"
#include "game/inline/placement_new.h"

// The voices of the pools are constructed only if there was memory for them.
static inline Voice* ConstructVoice(Voice2D* voice, SfxPlayer* player, SoundDef* def)
{
    if (!voice) return 0;
    return new (voice) Voice2D(player, def);
}
static inline Voice* ConstructVoice(Voice3D* voice, SfxPlayer* player, SoundDef* def)
{
    if (!voice) return 0;
    return new (voice) Voice3D(player, def);
}

SoundGroupAlias::SoundGroupAlias(const char* name, SoundGroup* group)
{
    strncpy(this->name, name, sizeof(this->name) - 1);
    this->group = group;
    this->name[sizeof(this->name) - 1] = 0;
}

extern "C" const char* SoundGroupAlias__GetName(SoundGroupAlias* self) { return self->name; }

extern "C" SoundGroup* SoundGroupAlias__GetGroup(SoundGroupAlias* self) { return self->group; }

SoundGroup::SoundGroup(const char* name, SoundDriver* driver, int maxChannels, VoiceReclaim* reclaim) : driver(driver), reclaim(reclaim)
{
    strncpy(this->name, name, sizeof(this->name) - 1);
    this->name[sizeof(this->name) - 1] = 0;
    this->maxChannels = maxChannels;
    peakChannels = 0;
    reclaimCount = 0;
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
    VoiceHandle* handle = new VoiceHandle(voice);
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
    const char* name = Voice__GetDef(voice)->name;
    SoundSample* sample = SoundDef__GetSample(Voice__GetDef(voice));
    if (sample) {
        SoundChannel* channel = 0;
        if (voice->Start()) {
            channel = SoundChannel__Create(sample, name);
            if ((channel && SoundGroup__CountActiveChannels(self) < self->maxChannels)
                || (self->reclaimCount++, SoundGroup__ReclaimVoice(self, voice))) {
                if (!channel) channel = SoundChannel__Create(sample, name);
                if (channel) {
                    Voice__SetChannel(voice, channel);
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
        if (Voice__IsLooped(voice)) {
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
        if (player == Voice__GetPlayer(voice)) break;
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

// Empty; called with the voice that loses its channel, 0 if there is none.
extern "C" void SoundGroup__OnReclaim(SoundGroup* self, Voice* voice) {}

// Releases all voices.
extern "C" void SoundGroup__ReleaseAllVoices(SoundGroup* self)
{
    Voice* voice;
    while ((voice = self->voices.head) != 0) SoundGroup__ReleaseVoice(self, voice);
}

SoundGroup2D::SoundGroup2D(const char* name, SoundDriver* driver, int maxChannels, VoiceReclaim* reclaim)
    : SoundGroup(name, driver, maxChannels, reclaim), pool(8, 8) {}

SoundGroup2D::~SoundGroup2D() { SoundGroup__ReleaseAllVoices(this); }

int SoundGroup2D::GetKind() { return kSound2D; }

Voice* SoundGroup2D::NewVoice(SfxPlayer* player, SoundDef* def)
{
    Voice2D* voice = pool.Alloc();
    return ConstructVoice(voice, player, def);
}

void SoundGroup2D::FreeVoice(Voice* voice) { pool.Free((Voice2D*)voice); }

SoundGroup3D::SoundGroup3D(const char* name, SoundDriver* driver, int maxChannels, VoiceReclaim* reclaim)
    : SoundGroup(name, driver, maxChannels, reclaim), pool(8, 8) {}

SoundGroup3D::~SoundGroup3D() { SoundGroup__ReleaseAllVoices(this); }

int SoundGroup3D::GetKind() { return kSound3D; }

Voice* SoundGroup3D::NewVoice(SfxPlayer* player, SoundDef* def)
{
    Voice3D* voice = pool.Alloc();
    return ConstructVoice(voice, player, def);
}

void SoundGroup3D::FreeVoice(Voice* voice) { pool.Free((Voice3D*)voice); }
