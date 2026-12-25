// Sources of the environment sounds: zones with a reverb and a background sound, emitters at a fixed place, and sounds that
// a spawner scatters around the listener.
#define OWNS_80264854
#include "game/functions.h"
#include "game/offset.h"
#include "game/sound.h"
#include "math/geom.h"

extern "C" {
extern char lbl_80382418[];             // vtable of EnvZone
extern char lbl_803823D0[];             // vtable of EnvSoundSource
extern char lbl_803823A8[];             // vtables of EnvSoundEmitter
extern char lbl_80382368[];

int SetVoicePosition(Sfx3DPlayer* player, VoiceHandle* voice, const Vec3f* pos) asm("Sfx3DPlayer__SetVoicePosition");
int SetVoiceVelocity(Sfx3DPlayer* player, VoiceHandle* voice, const Vec3f* vel) asm("Sfx3DPlayer__SetVoiceVelocity");
int SetVoicePanReduction(Sfx3DPlayer* player, VoiceHandle* voice, float offset) asm("Sfx3DPlayer__SetVoicePanReductionOffset");
int SetVoiceInnerRadius(float offset, Sfx3DPlayer* player, VoiceHandle* voice) asm("Sfx3DPlayer__SetVoiceInnerRadiusOffset");
int SetVoiceRange(float range, Sfx3DPlayer* player, VoiceHandle* voice) asm("Sfx3DPlayer__SetVoiceRange");

int SfxPlayer__SetVoiceVolume(SfxPlayer* player, VoiceHandle* voice, float volume);
int SfxPlayer__SetVoicePitch(SfxPlayer* player, VoiceHandle* voice, float pitch);
int SfxPlayer__StartVoice(SfxPlayer* player, VoiceHandle* voice);
int SfxPlayer__IsVoiceLooped(SfxPlayer* player, VoiceHandle* voice);
int SfxPlayer__StopVoice(SfxPlayer* player, GP(VoiceHandle)* voice);
AmbientTrack* AmbientTrack__Copy(AmbientTrack* self, const AmbientTrack* other);
}

static inline float Product(const Vec3f& v) { return v.x * v.y * v.z; }
static inline float SmallestOf(float a, float b, float c) { return MinN(MinN(a, b), c); }

// Constructor of EnvZone. The reverb falls off from innerRadius to the corners of the box; falloff 0 to 1 is the part of the
// way from the nearest side to the corner that it takes.
extern "C" EnvZone* EnvZone__Construct(EnvZone* self, int id, const ObbShape* box, int environment, float reverbGain,
                                const AmbientTrack* ambient, float falloff)
{
    ZoneBox__ctor(self, id, (void*)box);
    OFF(void*, self, 4) = lbl_80382418;
    self->environment = environment;
    self->reverbGain = reverbGain;
    AmbientTrack__Copy(&self->ambient, ambient);
    const Vec3f& half = box->Half();
    self->volume = Product(half);
    float side = SmallestOf(half.x, half.y, half.z);
    float corner = half.Length();
    self->innerRadius = (corner - side) * (1.0f - falloff) + side;
    float width = corner - self->innerRadius;
    if (__builtin_fabsf(width) < 0.0000001f) {
        self->hasFalloff = 0;
    } else {
        self->hasFalloff = 1;
        self->falloffScale = 1.0f / width;
    }
    return self;
}

// Reverb gain at a place.
extern "C" float EnvZone__GetReverbGain(EnvZone* self, const Vec3f* pos)
{
    if (!self->hasFalloff) return self->reverbGain;
    Vec3f d = *pos - self->box.Pos();
    float t = Clamp((d.Length() - self->innerRadius) * self->falloffScale, 0.0f, 1.0f);
    return (1.0f - t) * self->reverbGain;
}

// Picks a place in a box around the listener when the delay is over.
int RandomSoundSpawner::Spawn(SoundListener* listener, unsigned now, EnvSoundSpawn* out)
{
    if (now < nextSpawn) return 0;
    nextSpawn = now + Random__IntRange(minDelay, maxDelay);
    out->pos = listener->pos;
    out->pos += Vec3f(Random__FloatSigned() * radius, Random__Float() * height, Random__FloatSigned() * radius);
    ZeroVec(out->vel);
    out->volume = ClampN(volume + Random__FloatSigned() * volumeVariation * volume, 0.0f, 1.0f);
    out->pitch = pitch + Random__FloatSigned() * pitchVariation * pitch;
    out->panReductionOffset = panReductionOffset;
    out->innerRadiusOffset = innerRadiusOffset;
    return 1;
}

// Constructor.
extern "C" EnvSoundSource* EnvSoundSource__Construct(EnvSoundSource* self, const char* name)
{
    OFF(void*, self, 0x28) = lbl_803823D0;
    strncpy(self->name, name, sizeof(self->name) - 1);
    self->name[sizeof(self->name) - 1] = 0;
    self->voice = 0;
    self->enabled = 1;
    return self;
}

EnvSoundSource::~EnvSoundSource() { EnvSoundSource::StopVoice(); }

void EnvSoundSource::StopVoice()
{
    if (!voice) return;
    Voice* playing = (Voice*)VoiceHandle__GetVoice(voice);
    if (playing) {
        SfxPlayer__StopVoice((SfxPlayer*)Voice__GetPlayer(playing), &voice);
    } else {
        delete voice;
        voice = 0;
    }
}

// Constructor of EnvSoundEmitter. The delays between two plays are in seconds, both 0 for a looped sound.
extern "C" EnvSoundEmitter* EnvSoundEmitter__Construct(EnvSoundEmitter* self, int id, const char* name, const Vec3f* pos, float range,
                                        float volume, float pitch, float panReductionOffset, float innerRadiusOffset,
                                        int minDelay, int maxDelay)
{
    EnvSoundSource__Construct(self, name);
    ZoneSphere__ctor((char*)self + 0x2C, id, (void*)pos, range);
    OFF(void*, self, 0x30) = lbl_80382368;
    OFF(void*, self, 0x28) = lbl_803823A8;
    self->volume = volume;
    self->pitch = pitch;
    self->panReductionOffset = panReductionOffset;
    self->innerRadiusOffset = innerRadiusOffset;
    self->minDelay = minDelay * 1000;
    self->maxDelay = maxDelay * 1000;
    if (self->IsTimed())
        DebugPrintf("Found a min/max trigger time for source %s [%d %d]\n", name, self->minDelay, self->maxDelay);
    self->nextPlay = 0;
    return self;
}

// Whether an emitter should play now. A timed one that has not played for longer than twice its maximum delay waits for a
// random time first.
extern "C" int EnvSoundSource__CheckTriggerTime(EnvSoundEmitter* self, unsigned now)
{
    if (!self->IsActive()) return 0;
    int timed = self->IsTimed();
    unsigned next = self->nextPlay;
    if (timed) {
        int maxDelay = self->maxDelay;
        if (now > next + maxDelay * 2) {
            self->nextPlay = now + Random__IntBelow(maxDelay);
            return 0;
        }
    }
    return now >= next;
}

// Plays an emitter. Only a looped sound keeps its handle; one without a loop repeats after 5 to 10 seconds if the level
// gives no delays.
extern "C" void EnvSoundSource__Start(EnvSoundEmitter* self, Sfx3DPlayer* player, unsigned now)
{
    if (self->HasVoice()) self->StopVoice();
    self->voice = player->CreateVoiceForSound(self->name);
    SfxPlayer__SetVoiceVolume(player, self->voice, self->volume);
    SfxPlayer__SetVoicePitch(player, self->voice, self->pitch);
    SetVoicePanReduction(player, self->voice, self->panReductionOffset);
    SetVoiceInnerRadius(self->innerRadiusOffset, player, self->voice);
    SetVoicePosition(player, self->voice, &self->center);
    SetVoiceRange(self->radius, player, self->voice);
    SfxPlayer__StartVoice(player, self->voice);
    if (!SfxPlayer__IsVoiceLooped(player, self->voice)) {
        if (!self->IsTimed()) {
            self->minDelay = 5000;
            self->maxDelay = 10000;
            DebugPrintf("Set a min/max trigger time for unlooped source %s [%d %d]\n", self->name, 5000, 10000);
        }
    }
    if (!SfxPlayer__IsVoiceLooped(player, self->voice)) {
        delete self->voice;
        self->voice = 0;
    }
    if (self->IsTimed()) self->nextPlay = now + Random__IntRange(self->minDelay, self->maxDelay);
}

EnvSoundPoint::~EnvSoundPoint() { delete spawner; }

// Update of an EnvSoundPoint: plays its sound around a random listener when the spawner says so.
extern "C" void EnvSoundSource__Update(EnvSoundPoint* self, SoundDriver* driver, Sfx3DPlayer* player, unsigned now)
{
    if (!self->enabled) return;
    int i = rand() % driver->GetListenerCount();
    SoundListener* listener = driver->GetListener(i);
    if (!self->spawner->Spawn(listener, now, &self->spawn)) {
        if (self->HasVoice()) self->StopVoice();
        return;
    }
    self->voice = player->CreateVoiceForSound(self->name);
    SfxPlayer__SetVoiceVolume(player, self->voice, self->spawn.volume);
    SfxPlayer__SetVoicePitch(player, self->voice, self->spawn.pitch);
    SetVoicePosition(player, self->voice, &self->spawn.pos);
    SetVoiceVelocity(player, self->voice, &self->spawn.vel);
    SetVoicePanReduction(player, self->voice, self->spawn.panReductionOffset);
    SetVoiceInnerRadius(self->spawn.innerRadiusOffset, player, self->voice);
    SfxPlayer__StartVoice(player, self->voice);
    if (!SfxPlayer__IsVoiceLooped(player, self->voice)) {
        delete self->voice;
        self->voice = 0;
    }
}
