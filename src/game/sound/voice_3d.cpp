// Voice3D, a sound at a place in the world: its position and velocity, and the volume, pan, doppler pitch and occlusion that follow from them.
#define OWNS_80267760
#include "game/functions.h"
#include "game/offset.h"
#include "game/sound.h"
#include "math/geom.h"
#include "math/mtx.h"

extern "C" {
extern const char voice3DVtable[] asm("_vt.7Voice3D");

float Voice3D__GetMinDistance(Voice3D* self);
float Voice3D__GetMaxDistance(Voice3D* self);
int Voice3D__UpdateSpatialization(Voice3D* self, unsigned now);
void Voice3D__ApplySpatialization(Voice3D* self);
Sfx3DPlayer* Voice3D__GetPlayer(Voice3D* self);
Voice* Voice__Construct(Voice* self, SfxPlayer* player, SoundDef* def);
int Voice__IsLooped_8026849C(Voice* self);
}

static inline bool IsZero(float f) { return !(Abs(f) >= 0.0000001f); }
static inline Sound3DParams* GetParams(Voice3D* voice) { return (Sound3DParams*)Sfx3DPlayer__GetParams(Voice3D__GetPlayer(voice)); }

extern "C" Voice3D* Voice3D__Construct(Voice3D* self, SfxPlayer* player, SoundDef* def)
{
    Voice__Construct(self, player, def);
    OFF(const char*, self, 0x54) = voice3DVtable;
    self->pos.Zero();
    self->vel.Zero();
    self->posSource = 0;
    self->velSource = 0;
    self->worldPos.Zero();
    self->worldVel.Zero();
    self->range = 0.0f;
    self->distanceGain = 0.0f;
    self->pan = 0.0f;
    self->dopplerPitch = 0.0f;
    self->occlusionVolume = 1.0f;
    self->occlusionPitch = 1.0f;
    self->nextOcclusionTest = 1;
    self->reverb = Sound3DParams__GetReverb(GetParams(self));
    self->dry = Sound3DParams__GetDry(GetParams(self));
    self->panReductionOffset = 0.0f;
    self->innerRadiusOffset = 0.0f;
    return self;
}

Voice3D::~Voice3D() {}

int Voice3D::GetKind() { return kSound3D; }

// Unlike the other setters it leaves the running sound as it is until the next update.
extern "C" void Voice3D__SetStaticPosition(Voice3D* self, const Vec3f& pos)
{
    self->pos = pos;
    self->posSource = 0;
}

// The voice follows *source from now on.
extern "C" void Voice3D__SetPositionSource(Voice3D* self, Vec3f* source)
{
    self->posSource = source;
    Voice3D__ApplySpatialization(self);
}

// Despite its name it sets a constant velocity.
extern "C" void Voice3D__SetFixedPosition(Voice3D* self, const Vec3f& vel)
{
    self->vel = vel;
    self->velSource = 0;
    Voice3D__ApplySpatialization(self);
}

// The velocity follows *source from now on.
extern "C" void Voice3D__SetVelocitySource(Voice3D* self, Vec3f* source)
{
    self->velSource = source;
    Voice3D__ApplySpatialization(self);
}

// Keeps the last position and velocity.
extern "C" void Voice3D__ClearSources(Voice3D* self)
{
    self->posSource = 0;
    self->velSource = 0;
}

extern "C" Vec3f* Voice3D__GetWorldPosition(Voice3D* self) { return &self->worldPos; }

// Sets the pan reduction that is added to the one of the sound, 0 to 1.
extern "C" void Voice3D__SetMinDistanceOffset(Voice3D* self, float offset)
{
    self->panReductionOffset = Clamp(offset, 0.0f, 1.0f);
    Voice3D__ApplySpatialization(self);
}

// Sets the inner radius that is added to the one of the sound, 0 to 1 (a part of the range).
extern "C" void Voice3D__SetMaxDistanceOffset(Voice3D* self, float offset)
{
    self->innerRadiusOffset = Clamp(offset, 0.0f, 1.0f);
    Voice3D__ApplySpatialization(self);
}

extern "C" void Voice3D__SetRange(Voice3D* self, float range)
{
    self->range = range;
    Voice3D__ApplySpatialization(self);
}

// The first update comes after a random time of half an interval to a whole one, so that voices started together do not all update at once.
int Voice3D::PlayChannel(int now)
{
    int playing = Voice::PlayChannel(now);
    if (playing) {
        unsigned half;
        if ((U32)GetParams(this)->updateInterval >> 1 > 1) half = (U32)GetParams(this)->updateInterval >> 1;
        else half = 1;
        nextUpdate = half + (unsigned)rand() % half;
    }
    return playing;
}

int Voice3D::Start()
{
    RandomizeVariation();
    return Voice3D__UpdateSpatialization(this, 0);
}

void Voice3D::Update(unsigned now)
{
    Voice::Update(now);
    if (state != kVoicePlaying) {
        nextUpdate = 0;
    } else {
        Voice3D__UpdateSpatialization(this, now);
        ApplyAll();
        nextUpdate = now + GetParams(this)->updateInterval;
    }
}

// Also takes the range of the sound, unless one has been set.
void Voice3D::RandomizeVariation()
{
    Voice::RandomizeVariation();
    if (Abs(range) < 0.0000001f) range = SoundDef__GetRange((char*)(SoundDef*)def);
}

float Voice3D::ComputeVolume() { return Voice::ComputeVolume() * distanceGain * occlusionVolume; }

float Voice3D::ComputePitch() { return dopplerPitch * occlusionPitch + Voice::ComputePitch(); }

// How much less than the full pan the voice gets, 0 to 1.
extern "C" float Voice3D__GetMinDistance(Voice3D* self)
{
    return ClampN(self->panReductionOffset + SoundDef__GetMinDistance(self->def), 0.0f, 1.0f);
}

// Radius of full volume as a part of the range, 0 to 1.
extern "C" float Voice3D__GetMaxDistance(Voice3D* self)
{
    return ClampN(self->innerRadiusOffset + SoundDef__GetMaxDistance(self->def), 0.0f, 1.0f);
}

void Voice3D::ApplyVolume() { Voice3D__ApplySpatialization(this); }

void Voice3D::ApplyPitch() { Voice3D__ApplySpatialization(this); }

void Voice3D::ApplyAll()
{
    SoundChannel* c = channel;
    if (c) SoundChannel__SetVolumeAndPan((char*)c, ComputeVolume(), pan);
    Voice::ApplyEffectSend();
    Voice::ApplyPitch();
}

// Values of Sfx3DPlayer::frameMode.
enum {
    kFrameNone = 0,
    kFrameSources = 1,
    kFrameCopies = 2
};

static inline Vec3f PosToWorld(Sfx3DPlayer* player, const Vec3f& v)
{
    if (player->frameMode == kFrameNone) return v;
    if (player->frameMode == kFrameSources) return (v * *player->frameRotSource).Ref() + *player->framePosSource;
    if (player->frameMode == kFrameCopies) return (v * player->frameRot).Ref() + player->framePos;
    return v;
}

// Multiplies by the matrix from the other side than PosToWorld, which turns the velocity the wrong way.
static inline Vec3f VelToWorld(Sfx3DPlayer* player, const Vec3f& v)
{
    Vec3f r;
    if (player->frameMode == kFrameNone) r = v;
    else if (player->frameMode == kFrameSources) r = *player->frameRotSource * v;
    else if (player->frameMode == kFrameCopies) r = player->frameRot * v;
    if (player->frameVelSource) Self(r) += *player->frameVelSource;
    return r;
}

// Moves the voice into world space, finds the nearest listener and computes gain, pan, occlusion and doppler pitch.
// now is in ms, 0 forces the occlusion test. Returns whether the voice can be heard.
extern "C" int Voice3D__UpdateSpatialization(Voice3D* self, unsigned now)
{
    if (self->posSource) self->pos = *self->posSource;
    if (self->velSource) self->vel = *self->velSource;
    Sfx3DPlayer* player = Voice3D__GetPlayer(self);
    self->worldPos = PosToWorld(player, self->pos);
    self->worldVel = VelToWorld(player, self->vel);
    SoundListener* listener = player->driver->NearestListener(&self->worldPos);
    Sound3DParams* params = &player->params;
    float range = IsZero(self->range) ? params->range : self->range;
    float innerRadius = range * Voice3D__GetMaxDistance(self);
    float panScale = params->panScale;
    panScale *= 1.0f - Voice3D__GetMinDistance(self);
    int audible = Sound__ComputePanAndVolume(listener->view, &self->worldPos, &self->pan, &self->distanceGain, panScale, innerRadius, range);
    SoundOcclusion* occlusion = params->occlusion;
    if (audible && occlusion) {
        if (!now || now > self->nextOcclusionTest) {
            SoundEffectParams__ComputeOcclusion(occlusion, &self->worldPos, &listener->pos, &self->occlusionVolume, &self->occlusionPitch);
            int delay = Voice__IsLooped_8026849C(self) ? params->loopOcclusionDelay : params->occlusionDelay;
            if (delay) self->nextOcclusionTest = now + delay;
        }
        audible = Abs(self->occlusionVolume) >= 0.0000001f;
    }
    if (!params->doppler || !self->channel || !audible) {
        self->dopplerPitch = 0.0f;
    } else {
        float rate = (U32)self->channel->sample->format.rate;
        // 12 / log10(2) semitones per factor of ten
        self->dopplerPitch = log10f(Sound__ComputeDopplerFrequency(&self->worldPos, &self->worldVel, &listener->pos, &listener->vel, rate, params->speedOfSound) / rate) * 39.863136f;
    }
    return audible;
}

// Recomputes everything that depends on the position and hands it to the channel.
extern "C" void Voice3D__ApplySpatialization(Voice3D* self)
{
    if (self->state == kVoicePlaying) {
        Voice3D__UpdateSpatialization(self, 0);
        self->ApplyAll();
    }
}

extern "C" Sfx3DPlayer* Voice3D__GetPlayer(Voice3D* self) { return (Sfx3DPlayer*)(SfxPlayer*)self->player; }
