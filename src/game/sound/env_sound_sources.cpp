// Sources of the environment sounds: zones with a reverb and a background sound, emitters at a fixed place, and sounds that
// a spawner scatters around the listener.
#include "game/functions.h"
#include "game/sound.h"
#include "math/geom.h"

static inline float Product(const Vec3f& v) { return v.x * v.y * v.z; }
static inline float SmallestOf(float a, float b, float c) { return MinN(MinN(a, b), c); }

// The reverb falls off from innerRadius to the corners of the box; falloff 0 to 1 is the part of the way from the nearest side
// to the corner that it takes.
EnvZone::EnvZone(int id, const ObbShape* box, int environment, float reverbGain, const AmbientTrack* ambient, float falloff) : ZoneBox(id, *box)
{
    this->environment = environment;
    this->reverbGain = reverbGain;
    AmbientTrack__Copy(&this->ambient, ambient);
    const Vec3f& half = box->Half();
    volume = Product(half);
    float side = SmallestOf(half.x, half.y, half.z);
    float corner = half.Length();
    innerRadius = (corner - side) * (1.0f - falloff) + side;
    float width = corner - innerRadius;
    if (__builtin_fabsf(width) < 0.0000001f) {
        hasFalloff = 0;
    } else {
        hasFalloff = 1;
        falloffScale = 1.0f / width;
    }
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

EnvSoundSource::EnvSoundSource(const char* name)
{
    strncpy(this->name, name, sizeof(this->name) - 1);
    this->name[sizeof(this->name) - 1] = 0;
    voice = 0;
    enabled = 1;
}

EnvSoundSource::~EnvSoundSource() { EnvSoundSource::StopVoice(); }

void EnvSoundSource::StopVoice()
{
    if (!voice) return;
    Voice* playing = VoiceHandle__GetVoice(voice);
    if (playing) {
        SfxPlayer__StopVoice(Voice__GetPlayer(playing), &voice);
    } else {
        delete voice;
        voice = 0;
    }
}

// The delays between two plays are in seconds; they are only used if neither is 0.
EnvSoundEmitter::EnvSoundEmitter(int id, const char* name, const Vec3f* pos, float range, float volume, float pitch, float panReductionOffset,
                                 float innerRadiusOffset, int minDelay, int maxDelay)
    : EnvSoundSource(name), ZoneSphere(id, *pos, range)
{
    this->volume = volume;
    this->pitch = pitch;
    this->panReductionOffset = panReductionOffset;
    this->innerRadiusOffset = innerRadiusOffset;
    this->minDelay = minDelay * 1000;
    this->maxDelay = maxDelay * 1000;
    if (IsTimed()) DebugPrintf("Found a min/max trigger time for source %s [%d %d]\n", name, this->minDelay, this->maxDelay);
    nextPlay = 0;
}

// Whether an emitter should play now. A timed one that is overdue by more than twice its maximum delay waits for a random
// time first.
extern "C" int EnvSoundEmitter__IsDue(EnvSoundEmitter* self, unsigned now)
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
extern "C" void EnvSoundEmitter__Start(EnvSoundEmitter* self, Sfx3DPlayer* player, unsigned now)
{
    if (self->HasVoice()) self->StopVoice();
    self->voice = player->CreateVoiceForSound(self->name);
    SfxPlayer__SetVoiceVolume(player, self->voice, self->volume);
    SfxPlayer__SetVoicePitch(player, self->voice, self->pitch);
    Sfx3DPlayer__SetVoicePanReductionOffset(player, self->voice, self->panReductionOffset);
    Sfx3DPlayer__SetVoiceInnerRadiusOffset(player, self->voice, self->innerRadiusOffset);
    Sfx3DPlayer__SetVoicePosition(player, self->voice, &self->center);
    Sfx3DPlayer__SetVoiceRange(player, self->voice, self->radius);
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
extern "C" void EnvSoundPoint__Update(EnvSoundPoint* self, SoundDriver* driver, Sfx3DPlayer* player, unsigned now)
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
    Sfx3DPlayer__SetVoicePosition(player, self->voice, &self->spawn.pos);
    Sfx3DPlayer__SetVoiceVelocity(player, self->voice, &self->spawn.vel);
    Sfx3DPlayer__SetVoicePanReductionOffset(player, self->voice, self->spawn.panReductionOffset);
    Sfx3DPlayer__SetVoiceInnerRadiusOffset(player, self->voice, self->spawn.innerRadiusOffset);
    SfxPlayer__StartVoice(player, self->voice);
    if (!SfxPlayer__IsVoiceLooped(player, self->voice)) {
        delete self->voice;
        self->voice = 0;
    }
}
