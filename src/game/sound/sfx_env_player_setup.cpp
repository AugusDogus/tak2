// SfxEnvPlayer, the player of the environment sounds: its life and the entry of the emitters of a level.
#define OWNS_80264854
#include "game/functions.h"
#include "game/offset.h"
#include "game/query.h"
#include "game/sound.h"
#include "math/geom.h"

inline void* operator new(unsigned, void* p) { return p; }

extern "C" {
extern char lbl_80382290[];             // vtable of SfxEnvPlayer

void* Sfx3DPlayer_Construct(void* self, const char* name, SoundDriver* driver, SoundGroup* group) asm("Sfx3DPlayer__Construct");
void InitSourceLists(SfxEnvPlayer* self, EnvSourceLists* lists) asm("SfxEnvPlayer__InitSourceLists");

AmbientMixer* AmbientMixer__Construct(AmbientMixer* self);
void AmbientMixer__SetPlayer(AmbientMixer* self, SfxPlayer* player);
void AmbientMixer__Stop(AmbientMixer* self);
EnvSoundEmitter* EnvSoundEmitter__Construct(EnvSoundEmitter* self, int id, const char* name, const Vec3f* pos, float range, float volume,
                             float pitch, float panReductionOffset, float innerRadiusOffset, int minDelay, int maxDelay);
void SfxEnvPlayer__ClearEmitters(SfxEnvPlayer* self);

// Returns a double: the original converts the range back to float.
static inline double RangeOf(const EnvSoundDef* def) { return def->range; }

// Constructor.
SfxEnvPlayer* SfxEnvPlayer__Construct(SfxEnvPlayer* self, const char* name, SoundDriver* driver, SoundGroup* group)
{
    Sfx3DPlayer_Construct(self, name, driver, group);
    OFF(void*, self, 0x3C) = lbl_80382290;
    AmbientMixer__Construct(&self->mixer);
    new (&self->points) List<EnvSoundPoint>;
    self->zones = 0;
    self->foundZones = 0;
    self->foundCapacity = 0;
    self->nextZoneId = 0;
    self->defaultEnvironment = 0;
    self->environment = 0;
    self->defaultReverbGain = 1.0f;
    self->emitters = 0;
    self->reverbGain = 1.0f;
    self->nextEmitterId = 0;
    for (int i = 0; i < 4; i++) InitSourceLists(self, &self->sources[i]);
    self->nextUpdate = 0;
    self->paused = 0;
    self->skipUpdate = 1;
    return self;
}

}

SfxEnvPlayer::~SfxEnvPlayer() { SfxEnvPlayer__ClearEmitters(this); }

extern "C" {

// Sets the player that plays the background sounds.
void SfxEnvPlayer__SetAmbientPlayer(SfxEnvPlayer* self, SfxPlayer* player) { AmbientMixer__SetPlayer(&self->mixer, player); }

// Removes all emitters and zones and goes back to the default environment.
void SfxEnvPlayer__ClearEmitters(SfxEnvPlayer* self)
{
    if (self->emitters) SpatialGrid__dtor(self->emitters, 3);
    self->emitters = 0;
    self->nextEmitterId = 0;
    for (int i = 0; i < 4; i++) SfxEnvPlayer__FreeSourceLists(self, &self->sources[i]);
    for (EnvSoundPoint* point = self->points.head; point; point = self->points.head) self->points.Delete(point);
    if (self->zones) SpatialGrid__dtor(self->zones, 3);
    self->zones = 0;
    if (self->foundZones) delete[] self->foundZones;
    self->foundZones = 0;
    self->foundCapacity = 0;
    SfxEnvPlayer__ApplyEnvironment(self, self->defaultEnvironment, self->defaultReverbGain);
    AmbientMixer__Stop(&self->mixer);
}

// Adds an emitter of the level, 0 if the grid cannot be made. The first one makes the grid, over the whole collision world.
EnvSoundEmitter* SfxEnvPlayer__AddEmitter(SfxEnvPlayer* self, EnvSoundDef* def)
{
    if (!self->emitters) {
        void* grid = operator new(sizeof(ZoneGrid));
        RectXZ bounds;
        CCollisionMgr__GetArea(&bounds, gCollision);
        self->emitters = (ZoneGrid*)SpatialGrid__ctor(grid, &bounds, 5.0f, 0x30);
        if (!self->emitters) return 0;
    }
    float range;
    if (!(__builtin_fabsf(def->range) < 0.0000001f)) range = RangeOf(def);
    else range = self->params.range;
    EnvSoundEmitter* emitter = (EnvSoundEmitter*)operator new(sizeof(EnvSoundEmitter));
    emitter = EnvSoundEmitter__Construct(emitter, self->nextEmitterId++, def->name, &def->pos, range, def->volume, def->pitch,
                          def->panReductionOffset, def->innerRadiusOffset, def->minDelay, def->maxDelay);
    SpatialGrid__AddZone(self->emitters, static_cast<ZoneSphere*>(emitter));
    return emitter;
}

// Sorts the emitters into the cells of the grid, after the last one has been added.
int SfxEnvPlayer__BuildEmitterGrid(SfxEnvPlayer* self)
{
    if (self->emitters) return SpatialGrid__Build(self->emitters);
    return 1;
}

// Adds a zone of the level.
bool SfxEnvPlayer__AddZone(SfxEnvPlayer* self, EnvZoneDef* def) { return SfxEnvPlayer__CreateZone(self, (int)def) != 0; }

}
