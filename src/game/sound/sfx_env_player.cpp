// The environment sound player at work: zones with a reverb and a background sound, and the emitters that each listener hears.
#define OWNS_802665F8
#include "game/functions.h"
#include "game/collision.h"
#include "game/query.h"
#include "game/sound.h"

extern "C" {
void SfxEnvPlayer__UpdateEnvironmentZones(SfxEnvPlayer* self, const Vec3f* pos, unsigned now);
void SfxEnvPlayer__ReserveTriggerQuery(SfxEnvPlayer* self, int count);
void SfxEnvPlayer__ApplyEnvironment(SfxEnvPlayer* self, int environment, float gain);
void SfxEnvPlayer__UpdateEmitters(SfxEnvPlayer* self, const Vec3f* pos, EnvSourceLists* lists, unsigned now);
void SfxEnvPlayer__AllocSourceLists(SfxEnvPlayer* self, EnvSourceLists* lists, int capacity);
void SfxEnvPlayer__SwapSourceLists(SfxEnvPlayer* self, EnvSourceLists* lists);
}

// Builds the grid of the zones and tells the driver which reverb environments the level uses.
extern "C" int SfxEnvPlayer__BuildTriggerTree(SfxEnvPlayer* self)
{
    if (self->zones) SpatialGrid__Build(self->zones);
    self->driver->BeginEnvironments();
    self->driver->AddEnvironment(self->defaultEnvironment);
    if (self->zones) {
        for (int i = 0; i < SpatialGrid__GetZoneCount(self->zones); i++) {
            EnvZone* zone = (EnvZone*)SpatialGrid__GetZone(self->zones, i);
            self->driver->AddEnvironment(zone->environment);
        }
    }
    self->driver->EndEnvironments();
    return 1;
}

// Zones and emitters are looked at every 100 ms. The zones are only followed with a single listener.
void SfxEnvPlayer::Update()
{
    if (skipUpdate) {
        skipUpdate = 0;
        return;
    }
    if (paused == 0) {
        Sfx3DPlayer::Update();
        unsigned now = driver->GetTime();
        AmbientMixer__Update(&mixer, now);
        if (now >= nextUpdate) {
            nextUpdate = now + 100;
            if (driver->GetListenerCount() == 1)
                SfxEnvPlayer__UpdateEnvironmentZones(this, &driver->GetListener(0)->pos, now);
            for (int i = 0; i < driver->GetListenerCount(); i++)
                SfxEnvPlayer__UpdateEmitters(this, &driver->GetListener(i)->pos, &sources[i], now);
            for (EnvSoundPoint* point = points.head; point; point = point->next)
                EnvSoundSource__Update(point, driver, this, now);
        }
    }
}

extern "C" void SfxEnvPlayer__Pause(SfxEnvPlayer* self) { self->paused = 1; }

extern "C" void SfxEnvPlayer__Resume(SfxEnvPlayer* self) { self->paused = 0; }

struct Extent : Aabb {
    Extent(const Vec3f& a, const Vec3f& b) { lo = a; hi = b; }
};

// An OwnedObbShape; its constructor sets the members in another order.
struct ZoneShape : ObbShape {
    Mtx33 ownRot;
    Vec3f ownPos;

    ZoneShape()
    {
        type = kShapeObb;
        rot = &ownRot;
        pos = &ownPos;
    }
    void SetBounds(const Aabb& b)
    {
        box.lo = b.lo;
        box.hi = b.hi;
        radius = box.hi.Ref().Length();
    }
    void SetPos(const Vec3f& p) { ownPos = p; }
};

// Creates the zone described by def and enters it in the grid (made on first use, cells of 8 m or more); 0 when that fails.
extern "C" EnvZone* SfxEnvPlayer__CreateZone(SfxEnvPlayer* self, EnvZoneDef* def)
{
    if (self->zones == 0) {
        void* mem = operator new(sizeof(ZoneGrid));
        RectXZ rect;
        CCollisionMgr__GetArea(&rect, gCollision);
        self->zones = (ZoneGrid*)SpatialGrid__ctor(mem, &rect, 8.0f, 32);
        if (self->zones == 0) return 0;
    }
    AmbientTrack ambient;
    int environment = EaxEnvironment__FromName(def->environment);
    float gain = def->reverbGain;
    AmbientTrack__InitFromDef((char*)&ambient, (char*)def);
    ZoneShape box;
    box.SetBounds(Extent(-def->halfSize, def->halfSize));
    Vec3f unused0, unused1, unused2, unused3, unused4;  // the stack frame needs them
    box.ownRot.Assign(def->rot);
    box.SetPos(def->pos);
    EnvZone* zone = (EnvZone*)EnvZone__Construct(operator new(sizeof(EnvZone)), self->nextZoneId++, &box, environment, gain, (int)&ambient, def->falloff);
    if (!zone) return 0;
    SpatialGrid__AddZone(self->zones, zone);
    return zone;
}

static inline void ApplyDefault(SfxEnvPlayer* self) { SfxEnvPlayer__ApplyEnvironment(self, self->defaultEnvironment, self->defaultReverbGain); }

// Plays the smallest active zone at the position, or the default environment when there is none.
extern "C" void SfxEnvPlayer__UpdateEnvironmentZones(SfxEnvPlayer* self, const Vec3f* pos, unsigned now)
{
    if (self->zones == 0 || SpatialGrid__GetZoneCount(self->zones) == 0) {
        ApplyDefault(self);
        return;
    }
    SfxEnvPlayer__ReserveTriggerQuery(self, SpatialGrid__GetZoneCount(self->zones));
    if (self->foundZones == 0) {
        ApplyDefault(self);
        return;
    }
    EnvZone* best = 0;
    int count = SpatialGrid__FindZones(self->zones, (int)pos, self->foundZones, self->foundCapacity, 0);
    for (int i = 0; i < count; i++) {
        EnvZone* zone = self->foundZones[i];
        if (zone->IsActive() && (best == 0 || zone->volume < best->volume)) best = zone;
    }
    if (best == 0) {
        ApplyDefault(self);
        return;
    }
    SfxEnvPlayer__ApplyEnvironment(self, best->environment, EnvZone__GetReverbGain(best, (Vec3f*)pos));
    AmbientMixer__QueueTrack(&self->mixer, &best->ambient);
}

// Makes room for count zones in the result of the zone search.
extern "C" void SfxEnvPlayer__ReserveTriggerQuery(SfxEnvPlayer* self, int count)
{
    if (count > self->foundCapacity) {
        if (self->foundZones) delete[] self->foundZones;
        self->foundZones = new GP(EnvZone)[count];
        self->foundCapacity = count;
        if (!self->foundZones) self->foundCapacity = 0;
    }
}

// Sets the reverb of the driver if it differs from the present one.
extern "C" void SfxEnvPlayer__ApplyEnvironment(SfxEnvPlayer* self, int environment, float gain)
{
    if (environment != self->environment || !(__builtin_fabsf(gain - self->reverbGain) < 0.0000001f)) {
        self->driver->SetReverbEnvironment(environment, gain);
        self->environment = environment;
        self->reverbGain = gain;
    }
}

// Updates the emitters around one listener: stops those it no longer hears, starts the others when they are due.
// Both hit lists are sorted by zone id.
extern "C" void SfxEnvPlayer__UpdateEmitters(SfxEnvPlayer* self, const Vec3f* pos, EnvSourceLists* lists, unsigned now)
{
    if (!self->emitters || !SpatialGrid__GetZoneCount(self->emitters)) return;
    int next = 1;
    SfxEnvPlayer__AllocSourceLists(self, lists, SpatialGrid__GetMaxZones(self->emitters));
    lists->now->count = SpatialGrid__FindZones(self->emitters, (int)pos, lists->now->data, lists->capacity, 1);
    EnvSoundEmitter* old = lists->old->Get(0);
    for (int i = 0; i < lists->now->count; i++) {
        EnvSoundEmitter* emitter = lists->now->At(i);
        while (old && old->Id() < emitter->Id()) {
            old->StopVoice();
            old = lists->old->Get(next++);
        }
        int due = EnvSoundSource__CheckTriggerTime(emitter, now);
        int playing = emitter->HasVoice();
        if (!emitter->IsActive()) emitter->StopVoice();
        else if (due && !playing) EnvSoundSource__Start(emitter, self, (void*)now);
        if (old && old->Id() == emitter->Id()) old = lists->old->Get(next++);
    }
    while (old) {
        old->StopVoice();
        old = lists->old->Get(next++);
    }
    SfxEnvPlayer__SwapSourceLists(self, lists);
}

extern "C" void SfxEnvPlayer__InitSourceLists(SfxEnvPlayer* self, EnvSourceLists* lists)
{
    memset(&lists->lists[0], 0, sizeof(ZoneHits));
    memset(&lists->lists[1], 0, sizeof(ZoneHits));
    lists->now = &lists->lists[0];
    lists->old = &lists->lists[1];
    lists->capacity = 0;
}

// Allocates both lists, once.
extern "C" void SfxEnvPlayer__AllocSourceLists(SfxEnvPlayer* self, EnvSourceLists* lists, int capacity)
{
    if (!lists->capacity && capacity) {
        lists->lists[0].data = new GP(Zone)[capacity];
        lists->lists[1].data = new GP(Zone)[capacity];
        lists->capacity = capacity;
    }
}

extern "C" void SfxEnvPlayer__FreeSourceLists(SfxEnvPlayer* self, EnvSourceLists* lists)
{
    if (lists->lists[0].data) delete[] lists->lists[0].data;
    if (lists->lists[1].data) delete[] lists->lists[1].data;
    SfxEnvPlayer__InitSourceLists(self, lists);
}

// The emitters heard now become the old ones.
extern "C" void SfxEnvPlayer__SwapSourceLists(SfxEnvPlayer* self, EnvSourceLists* lists)
{
    ZoneHits* now = lists->now;
    ZoneHits* old = lists->old;
    lists->old = now;
    lists->now = old;
}
