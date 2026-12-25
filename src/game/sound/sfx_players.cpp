// Sound players: Sfx2DPlayer, Sfx3DPlayer and ActorSfxPlayer, the settings of 3D sounds, and the start of their base SfxPlayer.
#include "game/functions.h"
#include "game/offset.h"
#include "game/sound.h"
#include "math/mtx.h"

extern "C" {
extern const char actorSfxPlayerVtable[] asm("_vt.14ActorSfxPlayer");
extern const char sfx3DPlayerVtable[] asm("_vt.11Sfx3DPlayer");
extern const char sfx2DPlayerVtable[] asm("_vt.11Sfx2DPlayer");
extern const char sfxPlayerVtable[] asm("_vt.9SfxPlayer");
}

inline void* operator new(unsigned, void* at) { return at; }

static inline Voice* FirstVoice(SfxPlayer* player) { return SoundGroup__FirstVoiceForPlayer(player->group, player); }
static inline Voice* NextVoice(SfxPlayer* player, Voice* voice)
{
    return SoundGroup__NextVoiceForPlayer(player->group, player, voice);
}

// Frees the channel of a voice and the handle on it.
static inline void StopVoice(Voice* voice)
{
    VoiceHandle* handle = Voice__GetHandle(voice);
    Voice__StopChannel(voice);
    delete handle;
}

extern "C" Sound3DParams* Sound3DParams__SetDefaults(Sound3DParams* self)
{
    self->reverb = 1.0f;
    self->dry = 1.0f;
    self->range = 50.0f;
    self->panScale = 0.9f;
    self->unk_10 = 0.9f;
    self->doppler = 0;
    self->speedOfSound = 343.0f;
    self->updateInterval = 33;
    self->occlusion = 0;
    self->occlusionDelay = 0;
    self->loopOcclusionDelay = 200;
    return self;
}

extern "C" float Sound3DParams__GetReverb(Sound3DParams* self) { return self->reverb; }

extern "C" float Sound3DParams__GetDry(Sound3DParams* self) { return self->dry; }

extern "C" void Sound3DParams__SetOcclusion(Sound3DParams* self, SoundOcclusion* occlusion) { self->occlusion = occlusion; }

// ---------------------------------------------------------------------------------------------
// Sfx2DPlayer

// Constructor.
extern "C" Sfx2DPlayer* Sfx2DPlayer__Construct(Sfx2DPlayer* self, const char* name, SoundDriver* driver, SoundGroup* group)
{
    SfxPlayer__ConstructBase(self, name, driver, group);
    OFF(const char*, self, 0x3C) = sfx2DPlayerVtable;
    return self;
}

Sfx2DPlayer::~Sfx2DPlayer() {}

// -1 is left, 1 is right.
extern "C" int Sfx2DPlayer__SetPan(Sfx2DPlayer* self, VoiceHandle* handle, float pan)
{
    Voice2D* voice = Sfx2DPlayer__GetVoice(self, handle);
    if (!voice) return 0;
    Voice2D__SetPan(voice, pan);
    return 1;
}

extern "C" Voice2D* Sfx2DPlayer__GetVoice(Sfx2DPlayer* self, VoiceHandle* handle)
{
    Voice* voice = SfxPlayer__GetVoice(self, handle);
    if (!voice) return 0;
    return (Voice2D*)voice;
}

// ---------------------------------------------------------------------------------------------
// Sfx3DPlayer

// Constructor.
extern "C" Sfx3DPlayer* Sfx3DPlayer__Construct(Sfx3DPlayer* self, const char* name, SoundDriver* driver, SoundGroup* group)
{
    SfxPlayer__ConstructBase(self, name, driver, group);
    OFF(const char*, self, 0x3C) = sfx3DPlayerVtable;
    new (&self->params) Sound3DParams;
    Sfx3DPlayer__ClearFrame(self);
    Sfx3DPlayer__SetFrameVelocity(self, 0);
    return self;
}

Sfx3DPlayer::~Sfx3DPlayer() {}

extern "C" Sound3DParams* Sfx3DPlayer__GetParams(Sfx3DPlayer* self) { return &self->params; }

// The positions of the voices are relative to this frame from now on. The player keeps the pointers.
extern "C" void Sfx3DPlayer__SetFrame(Sfx3DPlayer* self, const Mtx33* rot, const Vec3f* pos)
{
    self->frameMode = kFrameFollow;
    self->frameRotSource = rot;
    self->framePosSource = pos;
}

extern "C" void Sfx3DPlayer__ClearFrame(Sfx3DPlayer* self) { self->frameMode = kFrameNone; }

extern "C" void Sfx3DPlayer__SetFrameVelocity(Sfx3DPlayer* self, const Vec3f* vel) { self->frameVelSource = vel; }

// The setters of a voice return 0 if the voice is gone.
extern "C" int Sfx3DPlayer__SetVoicePosition(Sfx3DPlayer* self, VoiceHandle* handle, const Vec3f* pos)
{
    Voice3D* voice = Sfx3DPlayer__GetVoice(self, handle);
    if (!voice) return 0;
    Voice3D__SetStaticPosition(voice, *pos);
    return 1;
}

// The voice reads its position from *pos at each update.
extern "C" int Sfx3DPlayer__SetVoicePositionSource(Sfx3DPlayer* self, VoiceHandle* handle, const Vec3f* pos)
{
    Voice3D* voice = Sfx3DPlayer__GetVoice(self, handle);
    if (!voice) return 0;
    Voice3D__SetPositionSource(voice, pos);
    return 1;
}

// Gives the voice a constant velocity.
extern "C" int Sfx3DPlayer__SetVoiceVelocity(Sfx3DPlayer* self, VoiceHandle* handle, const Vec3f* vel)
{
    Voice3D* voice = Sfx3DPlayer__GetVoice(self, handle);
    if (!voice) return 0;
    Voice3D__SetFixedPosition(voice, *vel);
    return 1;
}

// The voice reads its velocity from *vel at each update.
extern "C" int Sfx3DPlayer__SetVoiceVelocitySource(Sfx3DPlayer* self, VoiceHandle* handle, const Vec3f* vel)
{
    Voice3D* voice = Sfx3DPlayer__GetVoice(self, handle);
    if (!voice) return 0;
    Voice3D__SetVelocitySource(voice, vel);
    return 1;
}

// Sets Voice3D::panReductionOffset.
extern "C" int Sfx3DPlayer__SetVoicePanReductionOffset(Sfx3DPlayer* self, VoiceHandle* handle, float offset)
{
    Voice3D* voice = Sfx3DPlayer__GetVoice(self, handle);
    if (!voice) return 0;
    Voice3D__SetMinDistanceOffset(voice, offset);
    return 1;
}

// Sets Voice3D::innerRadiusOffset.
extern "C" int Sfx3DPlayer__SetVoiceInnerRadiusOffset(Sfx3DPlayer* self, VoiceHandle* handle, float offset)
{
    Voice3D* voice = Sfx3DPlayer__GetVoice(self, handle);
    if (!voice) return 0;
    Voice3D__SetMaxDistanceOffset(voice, offset);
    return 1;
}

// Sets Voice3D::range.
extern "C" int Sfx3DPlayer__SetVoiceRange(Sfx3DPlayer* self, VoiceHandle* handle, float range)
{
    Voice3D* voice = Sfx3DPlayer__GetVoice(self, handle);
    if (!voice) return 0;
    Voice3D__SetRange(voice, range);
    return 1;
}

void Sfx3DPlayer::Update() { SfxPlayer::Update(); }

// The owner goes away: the voices drop their pointers to it and end where they are.
int Sfx3DPlayer::Activate()
{
    for (Voice* voice = FirstVoice(this); voice; voice = NextVoice(this, voice)) Voice3D__ClearSources((Voice3D*)voice);
    frameVelSource = 0;
    if (frameMode == kFrameFollow) {
        frameMode = kFrameFrozen;
        frameRot.Assign(*frameRotSource);
        framePos = *framePosSource;
    }
    return SfxPlayer::Activate();
}

// 0 if the voice is gone or is not a 3D voice.
extern "C" Voice3D* Sfx3DPlayer__GetVoice(Sfx3DPlayer* self, VoiceHandle* handle)
{
    Voice* voice = SfxPlayer__GetVoice(self, handle);
    Voice3D* result;
    if (voice) {
        if (voice->GetKind() == kSound3D) result = (Voice3D*)voice;
        else result = 0;
    } else {
        result = 0;
    }
    return result;
}

// ---------------------------------------------------------------------------------------------
// ActorSfxPlayer

// Constructor.
extern "C" ActorSfxPlayer* ActorSfxPlayer__Construct(ActorSfxPlayer* self, const char* name, SoundDriver* driver, SoundGroup* group)
{
    Sfx3DPlayer__Construct(self, name, driver, group);
    OFF(const char*, self, 0x3C) = actorSfxPlayerVtable;
    return self;
}

ActorSfxPlayer::~ActorSfxPlayer()
{
    for (Voice* voice = FirstVoice(this); voice; voice = NextVoice(this, voice)) StopVoice(voice);
}

// 0 if the sound plays already.
VoiceHandle* ActorSfxPlayer::CreateVoiceForSound(const char* sound)
{
    if (!ActorSfxPlayer__FindPlayingVoice(this, sound)) return SfxPlayer::CreateVoiceForSound(sound);
    return 0;
}

// Gives up the handle of a sound that ends by itself. A looped sound keeps it, so that it can be stopped.
extern "C" void ActorSfxPlayer__ReleaseUnlessLooped(ActorSfxPlayer* self, VoiceHandle* handle)
{
    if (handle) {
        if (!SfxPlayer__IsVoiceLooped(self, handle)) delete handle;
    }
}

// 0 if the sound does not play. The same holds for the setters below.
extern "C" int ActorSfxPlayer__StopSound(ActorSfxPlayer* self, const char* sound)
{
    Voice* voice = ActorSfxPlayer__FindPlayingVoice(self, sound);
    int stopped = 0;
    if (voice) {
        StopVoice(voice);
        stopped = 1;
    }
    return stopped;
}

extern "C" bool ActorSfxPlayer__IsSoundPlaying(ActorSfxPlayer* self, const char* sound) { return ActorSfxPlayer__FindPlayingVoice(self, sound) != 0; }

extern "C" int ActorSfxPlayer__SetSoundVolume(ActorSfxPlayer* self, const char* sound, float volume)
{
    Voice* voice = ActorSfxPlayer__FindPlayingVoice(self, sound);
    if (!voice) return 0;
    Voice__SetVolume(voice, volume);
    return 1;
}

extern "C" int ActorSfxPlayer__SetSoundPitch(ActorSfxPlayer* self, const char* sound, float pitch)
{
    Voice* voice = ActorSfxPlayer__FindPlayingVoice(self, sound);
    if (!voice) return 0;
    Voice__SetPitch(voice, pitch);
    return 1;
}

extern "C" Voice* ActorSfxPlayer__FindPlayingVoice(ActorSfxPlayer* self, const char* sound)
{
    for (Voice* voice = FirstVoice(self); voice; voice = NextVoice(self, voice)) {
        if (!Voice__IsFinished(voice)) {
            if (!strcasecmp(Voice__GetName(voice), sound)) return voice;
        }
    }
    return 0;
}

// ---------------------------------------------------------------------------------------------
// SfxPlayer

// Constructor.
extern "C" SfxPlayer* SfxPlayer__ConstructBase(SfxPlayer* self, const char* name, SoundDriver* driver, SoundGroup* group)
{
    self->driver = driver;
    OFF(const char*, self, 0x3C) = sfxPlayerVtable;
    self->group = group;
    strncpy(self->name, name, sizeof(self->name) - 1);
    self->name[sizeof(self->name) - 1] = 0;
    self->state = kPlayerOpen;
    self->volume = 1.0f;
    self->pitch = 0.0f;
    return self;
}

SfxPlayer::~SfxPlayer() { SfxPlayer__StopAllVoices(this); }

extern "C" char* SfxPlayer__GetName(SfxPlayer* self) { return self->name; }

extern "C" float SfxPlayer__GetVolume(SfxPlayer* self) { return self->volume; }

extern "C" float SfxPlayer__GetPitch(SfxPlayer* self) { return self->pitch; }
