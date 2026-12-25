// Sound players: Sfx2DPlayer, Sfx3DPlayer and ActorSfxPlayer, the settings of 3D sounds, and the start of their base SfxPlayer.
#define OWNS_80263438
#include "game/functions.h"
#include "game/offset.h"
#include "game/sound.h"
#include "math/mtx.h"

// Sfx3DPlayer::frameMode
enum {
    kFrameNone = 0,
    kFrameFollow = 1,           // the voices move with the sources
    kFrameFrozen = 2            // the last frame was copied, its owner may go away
};

extern "C" {
extern char lbl_80382458[];     // vtable of ActorSfxPlayer
extern char lbl_80382490[];     // vtable of Sfx3DPlayer
extern char lbl_80382538[];     // vtable of Sfx2DPlayer
extern char lbl_803825E0[];     // vtable of SfxPlayer

Voice* GetVoice(SfxPlayer* player, VoiceHandle* handle) asm("SfxPlayer__GetVoice");

Voice2D* fn_80264024(Sfx2DPlayer* self, VoiceHandle* handle);
void fn_802640F8(Sfx3DPlayer* self);
void fn_80264104(Sfx3DPlayer* self, Vec3f* vel);
Voice3D* Sfx3DPlayer__GetVoice(Sfx3DPlayer* self, VoiceHandle* handle);
Voice* ActorSfxPlayer__FindPlayingVoice(ActorSfxPlayer* self, const char* sound);
SfxPlayer* SfxPlayer__ConstructBase(SfxPlayer* self, const char* name, SoundDriver* driver, SoundGroup* group);
}

static inline Voice* FirstVoice(SfxPlayer* player) { return (Voice*)fn_80269408(player->group, player); }
static inline Voice* NextVoice(SfxPlayer* player, Voice* voice)
{
    return (Voice*)SoundGroup__NextVoiceForPlayer(player->group, player, voice);
}

// Frees the channel of a voice and the handle on it.
static inline void StopVoice(Voice* voice)
{
    VoiceHandle* handle = (VoiceHandle*)fn_8026884C(voice);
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

extern "C" float fn_80263F58(Sound3DParams* self) { return self->reverb; }

extern "C" float fn_80263F60(Sound3DParams* self) { return self->dry; }

extern "C" void fn_80263F68(Sound3DParams* self, SoundOcclusion* occlusion) { self->occlusion = occlusion; }

// ---------------------------------------------------------------------------------------------
// Sfx2DPlayer

// Constructor.
extern "C" Sfx2DPlayer* fn_80263F70(Sfx2DPlayer* self, const char* name, SoundDriver* driver, SoundGroup* group)
{
    SfxPlayer__ConstructBase(self, name, driver, group);
    OFF(void*, self, 0x3C) = lbl_80382538;
    return self;
}

Sfx2DPlayer::~Sfx2DPlayer() {}

// -1 is left, 1 is right.
extern "C" int fn_80263FDC(Sfx2DPlayer* self, VoiceHandle* handle, float pan)
{
    Voice2D* voice = fn_80264024(self, handle);
    if (!voice) return 0;
    Voice2D__SetPan(voice, pan);
    return 1;
}

extern "C" Voice2D* fn_80264024(Sfx2DPlayer* self, VoiceHandle* handle)
{
    Voice* voice = GetVoice(self, handle);
    if (!voice) return 0;
    return (Voice2D*)voice;
}

// ---------------------------------------------------------------------------------------------
// Sfx3DPlayer

// Constructor.
extern "C" Sfx3DPlayer* fn_80264054(Sfx3DPlayer* self, const char* name, SoundDriver* driver, SoundGroup* group)
{
    SfxPlayer__ConstructBase(self, name, driver, group);
    OFF(void*, self, 0x3C) = lbl_80382490;
    Sound3DParams__SetDefaults(&self->params);
    fn_802640F8(self);
    fn_80264104(self, 0);
    return self;
}

Sfx3DPlayer::~Sfx3DPlayer() {}

extern "C" Sound3DParams* fn_802640DC(Sfx3DPlayer* self) { return &self->params; }

// The positions of the voices are relative to this frame from now on. The player keeps the pointers.
extern "C" void fn_802640E4(Sfx3DPlayer* self, Mtx33* rot, Vec3f* pos)
{
    self->frameMode = kFrameFollow;
    self->frameRotSource = rot;
    self->framePosSource = pos;
}

extern "C" void fn_802640F8(Sfx3DPlayer* self) { self->frameMode = kFrameNone; }

extern "C" void fn_80264104(Sfx3DPlayer* self, Vec3f* vel) { self->frameVelSource = vel; }

// The setters of a voice return 0 if the voice is gone.
extern "C" int fn_8026410C(Sfx3DPlayer* self, VoiceHandle* handle, const Vec3f* pos)
{
    Voice3D* voice = Sfx3DPlayer__GetVoice(self, handle);
    if (!voice) return 0;
    Voice3D__SetStaticPosition(voice, (void*)pos);
    return 1;
}

// The voice reads its position from *pos at each update.
extern "C" int fn_80264154(Sfx3DPlayer* self, VoiceHandle* handle, Vec3f* pos)
{
    Voice3D* voice = Sfx3DPlayer__GetVoice(self, handle);
    if (!voice) return 0;
    fn_802678B0(voice, pos);
    return 1;
}

// Constant velocity. Voice3D__SetFixedPosition has a wrong name, it stores Voice3D::vel.
extern "C" int fn_8026419C(Sfx3DPlayer* self, VoiceHandle* handle, const Vec3f* vel)
{
    Voice3D* voice = Sfx3DPlayer__GetVoice(self, handle);
    if (!voice) return 0;
    Voice3D__SetFixedPosition(voice, (void*)vel);
    return 1;
}

// The voice reads its velocity from *vel at each update.
extern "C" int fn_802641E4(Sfx3DPlayer* self, VoiceHandle* handle, Vec3f* vel)
{
    Voice3D* voice = Sfx3DPlayer__GetVoice(self, handle);
    if (!voice) return 0;
    fn_8026791C(voice, vel);
    return 1;
}

// Sets Voice3D::panReductionOffset.
extern "C" int fn_8026422C(Sfx3DPlayer* self, VoiceHandle* handle, float offset)
{
    Voice3D* voice = Sfx3DPlayer__GetVoice(self, handle);
    if (!voice) return 0;
    Voice3D__SetMinDistanceOffset((char*)voice, offset);
    return 1;
}

// Sets Voice3D::innerRadiusOffset.
extern "C" int fn_80264274(Sfx3DPlayer* self, VoiceHandle* handle, float offset)
{
    Voice3D* voice = Sfx3DPlayer__GetVoice(self, handle);
    if (!voice) return 0;
    Voice3D__SetMaxDistanceOffset(voice, offset);
    return 1;
}

// Sets Voice3D::range.
extern "C" int fn_802642BC(Sfx3DPlayer* self, VoiceHandle* handle, float range)
{
    Voice3D* voice = Sfx3DPlayer__GetVoice(self, handle);
    if (!voice) return 0;
    fn_802679F8(voice, range);
    return 1;
}

void Sfx3DPlayer::Update() { SfxPlayer::Update(); }

// The owner goes away: the voices drop their pointers to it and end where they are.
int Sfx3DPlayer::Activate()
{
    for (Voice* voice = FirstVoice(this); voice; voice = NextVoice(this, voice)) fn_80267940(voice);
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
    Voice* voice = GetVoice(self, handle);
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
extern "C" ActorSfxPlayer* fn_80264474(ActorSfxPlayer* self, const char* name, SoundDriver* driver, SoundGroup* group)
{
    fn_80264054(self, name, driver, group);
    OFF(void*, self, 0x3C) = lbl_80382458;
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
extern "C" void fn_80264590(ActorSfxPlayer* self, VoiceHandle* handle)
{
    if (handle) {
        if (!fn_80264A80(self, (int)handle)) delete handle;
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

extern "C" bool fn_80264638(ActorSfxPlayer* self, const char* sound) { return ActorSfxPlayer__FindPlayingVoice(self, sound) != 0; }

extern "C" int fn_80264668(ActorSfxPlayer* self, const char* sound, float volume)
{
    Voice* voice = ActorSfxPlayer__FindPlayingVoice(self, sound);
    if (!voice) return 0;
    Voice__SetVolume(voice, volume);
    return 1;
}

extern "C" int fn_802646B0(ActorSfxPlayer* self, const char* sound, float pitch)
{
    Voice* voice = ActorSfxPlayer__FindPlayingVoice(self, sound);
    if (!voice) return 0;
    fn_8026880C(voice, pitch);
    return 1;
}

extern "C" Voice* ActorSfxPlayer__FindPlayingVoice(ActorSfxPlayer* self, const char* sound)
{
    for (Voice* voice = FirstVoice(self); voice; voice = NextVoice(self, voice)) {
        if (!fn_802685A8(voice)) {
            if (!strcasecmp(fn_80268490(voice), sound)) return voice;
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
    OFF(void*, self, 0x3C) = lbl_803825E0;
    self->group = group;
    strncpy(self->name, name, 0x1F);
    self->name[0x1F] = 0;
    self->state = kPlayerOpen;
    self->volume = 1.0f;
    self->pitch = 0.0f;
    return self;
}

SfxPlayer::~SfxPlayer() { SfxPlayer__StopAllVoices(this); }

extern "C" char* fn_80264840(SfxPlayer* self) { return self->name; }

extern "C" float fn_80264844(SfxPlayer* self) { return self->volume; }

extern "C" float fn_8026484C(SfxPlayer* self) { return self->pitch; }
