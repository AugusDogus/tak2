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

int SetVoicePosition(Sfx3DPlayer* player, VoiceHandle* voice, const Vec3f* pos) asm("fn_8026410C");
int SetVoiceVelocity(Sfx3DPlayer* player, VoiceHandle* voice, const Vec3f* vel) asm("fn_8026419C");
int SetVoicePanReduction(Sfx3DPlayer* player, VoiceHandle* voice, float offset) asm("fn_8026422C");
int SetVoiceInnerRadius(float offset, Sfx3DPlayer* player, VoiceHandle* voice) asm("fn_80264274");
int SetVoiceRange(float range, Sfx3DPlayer* player, VoiceHandle* voice) asm("fn_802642BC");

int fn_802648D4(SfxPlayer* player, VoiceHandle* voice, float volume);
int fn_8026491C(SfxPlayer* player, VoiceHandle* voice, float pitch);
int SfxPlayer__StartVoice(SfxPlayer* player, VoiceHandle* voice);
int fn_80264A80(SfxPlayer* player, VoiceHandle* voice);
int SfxPlayer__StopVoice(SfxPlayer* player, GP(VoiceHandle)* voice);
AmbientTrack* AmbientTrack__Copy(AmbientTrack* self, const AmbientTrack* other);
}

static inline float Product(const Vec3f& v) { return v.x * v.y * v.z; }
static inline float SmallestOf(float a, float b, float c) { return MinN(MinN(a, b), c); }

// Constructor of EnvZone. The reverb falls off from innerRadius to the corners of the box; falloff 0 to 1 is the part of the
// way from the nearest side to the corner that it takes.
extern "C" EnvZone* fn_802656C0(EnvZone* self, int id, const ObbShape* box, int environment, float reverbGain,
                                const AmbientTrack* ambient, float falloff)
{
    fn_802C401C(self, id, (void*)box);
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
extern "C" float fn_80265804(EnvZone* self, const Vec3f* pos)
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
    nextSpawn = now + fn_8020CB54(minDelay, maxDelay);
    out->pos = listener->pos;
    out->pos += Vec3f(fn_8020CAB0() * radius, fn_8020CA60() * height, fn_8020CAB0() * radius);
    ZeroVec(out->vel);
    out->volume = ClampN(volume + fn_8020CAB0() * volumeVariation * volume, 0.0f, 1.0f);
    out->pitch = pitch + fn_8020CAB0() * pitchVariation * pitch;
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
    Voice* playing = (Voice*)fn_8026A61C(voice);
    if (playing) {
        SfxPlayer__StopVoice((SfxPlayer*)fn_80268480(playing), &voice);
    } else {
        delete voice;
        voice = 0;
    }
}

// Constructor of EnvSoundEmitter. The delays between two plays are in seconds, both 0 for a looped sound.
extern "C" EnvSoundEmitter* fn_80265BB0(EnvSoundEmitter* self, int id, const char* name, const Vec3f* pos, float range,
                                        float volume, float pitch, float panReductionOffset, float innerRadiusOffset,
                                        int minDelay, int maxDelay)
{
    EnvSoundSource__Construct(self, name);
    fn_802C3DA8((char*)self + 0x2C, id, (void*)pos, range);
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
            self->nextPlay = now + fn_8020CAE0(maxDelay);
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
    fn_802648D4(player, self->voice, self->volume);
    fn_8026491C(player, self->voice, self->pitch);
    SetVoicePanReduction(player, self->voice, self->panReductionOffset);
    SetVoiceInnerRadius(self->innerRadiusOffset, player, self->voice);
    SetVoicePosition(player, self->voice, &self->center);
    SetVoiceRange(self->radius, player, self->voice);
    SfxPlayer__StartVoice(player, self->voice);
    if (!fn_80264A80(player, self->voice)) {
        if (!self->IsTimed()) {
            self->minDelay = 5000;
            self->maxDelay = 10000;
            DebugPrintf("Set a min/max trigger time for unlooped source %s [%d %d]\n", self->name, 5000, 10000);
        }
    }
    if (!fn_80264A80(player, self->voice)) {
        delete self->voice;
        self->voice = 0;
    }
    if (self->IsTimed()) self->nextPlay = now + fn_8020CB54(self->minDelay, self->maxDelay);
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
    fn_802648D4(player, self->voice, self->spawn.volume);
    fn_8026491C(player, self->voice, self->spawn.pitch);
    SetVoicePosition(player, self->voice, &self->spawn.pos);
    SetVoiceVelocity(player, self->voice, &self->spawn.vel);
    SetVoicePanReduction(player, self->voice, self->spawn.panReductionOffset);
    SetVoiceInnerRadius(self->spawn.innerRadiusOffset, player, self->voice);
    SfxPlayer__StartVoice(player, self->voice);
    if (!fn_80264A80(player, self->voice)) {
        delete self->voice;
        self->voice = 0;
    }
}
