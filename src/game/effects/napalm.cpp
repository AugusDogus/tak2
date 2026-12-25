// Napalm blobs: drops that fly, stick where they land, join each other, wobble and burn, and their manager.
#include "game/functions.h"
#include "game/camera.h"
#include "game/effect.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/files.h"
#include "game/model.h"
#include "game/pool.h"
#include "game/query.h"
#include "game/sound.h"
#include "game/tuning.h"
#include "game/variables.h"
#include "game/inline/helpers.h"

enum { kMaxStuckBlobs = 90 };
enum { kBlastToAll = EVENT_TO_LEVEL | EVENT_TO_ACTORS | EVENT_TO_AVATARS | EVENT_BLAST };

extern "C" {
ModelRef gNapalmModel = { 0, 0 };           // the model of a blob
ModelRef gWaterBlobModel = { 0, 0 };        // not used
GP(Aabb) gNapalmModelBox = 0;               // the box of gNapalmModel
GP(Vec3f) gNapalmModelCenter = 0;           // its center
extern GP(char) kNapalmLandEffects[2];      // effect of a blob that lands, by kind
extern GP(char) kNapalmTouchEffects[2];     // effect of a blob that is touched or absorbed, by kind

int SetVoicePosition(Sfx3DPlayer* player, VoiceHandle* voice, const Vec3f* pos) asm("Sfx3DPlayer__SetVoicePosition");
void ShakeCamera(float, float, float, float near, float far, CCameraMgr* camera, Vec3f pos) asm("CCameraMgr__ShakeFrom");
void RegisterHandler(CEventDispatcher* events, EventHandler* handler, int groups) asm("CEventDispatcher__Register");
int FreeSoundGroup(CSoundMgr* sounds, const char* name) asm("Audio__DestroySoundGroup");
Sfx3DPlayer* CreateSfxPlayer(CSoundMgr* sounds, const char* name, const char* group) asm("Audio__CreateSfx3DPlayer");
int DestroySfxPlayer(CSoundMgr* sounds, SfxPlayer* player, int) asm("Audio__DestroySfxPlayer");
}

__asm__(".set _._10NapalmBlob,NapalmBlob__dtor");

#ifdef WHOLE_UNIT
GP(char) kNapalmLandEffects[2] = { "NMHappyBallTrail", "NMHappyBallTrail" };
GP(char) kNapalmTouchEffects[2] = { "NMHappyBallTrail", "NMHappyBallTrail" };

static inline NapalmBlobSettings* FindSettings(const char* name, const char* extension)
{
    NapalmBlobVars* table = (NapalmBlobVars*)TuningTable__FindByName(gTuning, name, sizeof(NapalmBlobSettings));
    if (!table) {
        table = new NapalmBlobVars;
        TuningTable__Load(table, name, extension);
        TuningTableList__Add(gTuning, table);
    }
    return table->Settings();
}

// Makes a blob. Nothing calls this, so it is not in retail: its linker dropped it but kept the constants. The code is a guess.
extern "C" void NapalmBlob__Dropped(NapalmBlob* self, NapalmManager* mgr, const Vec3f* pos, const Vec3f* vel, int kind)
{
    self->mgr = mgr;
    self->kind = kind;
    if (kind == kNapalmFuel) self->settings = FindSettings("napalmblob", "var");
    else self->settings = FindSettings("waterblob", "var");
    self->pos = *pos;
    self->vel = *vel;
    self->scale.Set(1.0f, 1.0f, 1.0f);
    self->sizeSpeed = 0.0f;
    self->fuse = 0.0f;
    self->lifetime = 0.0f;
    self->size = RandRange(&gRandomSeed, 0.8f, 1.2f);
    self->pulseAngle = -1.0f;
    self->flyTime = 2.5f;
}
#endif

static inline GP(char)& SplashEffect(int kind) { return kNapalmTouchEffects[kind]; }
// The sum goes through the accessors: written with the members, the loops of NapalmManager__MergeBlobs come out differently.
static inline float Total(const Vec3f& v) { return X(v) + Y(v) + Z(v); }
static inline void NormalizeXyz(Vec3f& v)
{
    float length = sqrtf(Total((v * v).Ref()));
    if (!IsZero(length, 1.0f)) v *= 1.0f / length;
}
static inline int Same_Napalm(const Vec3f& a, const Vec3f& b) { return a.x == b.x && a.y == b.y && a.z == b.z; }

// Directions to the 26 neighbours of a cube: the sides, the edges and the corners. Not used.
#define DIAGONAL 0.70710677f
static Vec3Data gNeighbourDirections[] = {
    { 0.0f, -1.0f, 0.0f },
    { 0.0f, 1.0f, 0.0f },
    { 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, -1.0f },
    { 1.0f, 0.0f, 0.0f },
    { -1.0f, 0.0f, 0.0f },
    { 0.0f, DIAGONAL, DIAGONAL },
    { 0.0f, DIAGONAL, -DIAGONAL },
    { 0.0f, -DIAGONAL, DIAGONAL },
    { 0.0f, -DIAGONAL, -DIAGONAL },
    { DIAGONAL, 0.0f, DIAGONAL },
    { DIAGONAL, 0.0f, -DIAGONAL },
    { -DIAGONAL, 0.0f, DIAGONAL },
    { -DIAGONAL, 0.0f, -DIAGONAL },
    { DIAGONAL, DIAGONAL, 0.0f },
    { DIAGONAL, -DIAGONAL, 0.0f },
    { -DIAGONAL, DIAGONAL, 0.0f },
    { -DIAGONAL, -DIAGONAL, 0.0f },
    { DIAGONAL, DIAGONAL, DIAGONAL },
    { DIAGONAL, DIAGONAL, -DIAGONAL },
    { -DIAGONAL, DIAGONAL, DIAGONAL },
    { -DIAGONAL, DIAGONAL, -DIAGONAL },
    { DIAGONAL, -DIAGONAL, DIAGONAL },
    { DIAGONAL, -DIAGONAL, -DIAGONAL },
    { -DIAGONAL, -DIAGONAL, DIAGONAL },
    { -DIAGONAL, -DIAGONAL, -DIAGONAL },
};
#undef DIAGONAL

// Destructor of NapalmBlob.
extern "C" void NapalmBlob__dtor(NapalmBlob* self, int flags)
{
    if (self->emitter) ParticleEmitter__Kill(self->emitter);
    if (self->flags & kNapalmHasInstance) {
        SceneMgr__DetachInstance(&self->instance, 0);
        self->flags &= ~kNapalmHasInstance;
    }
    RenderInstance__ReleaseRuntimeData(&self->instance);
    if (flags & 1) delete (char*)self;
}

// One frame of a blob, 0 when it is used up. A flying blob falls and sticks to the first surface on its way.
extern "C" int NapalmBlob__Update(NapalmBlob* self, float dt)
{
    if (!NapalmBlob__UpdateFuse(self, dt)) return 0;
    if (!NapalmBlob__UpdateSize(self, dt)) return 0;
    NapalmBlob__UpdatePulse(self, dt);
    Segment way;
    Vec3f gravity(0.0f, self->settings->fGravity, 0.0f);
    if (!(self->flags & kNapalmStuck)) {
        if (self->flyTime != 0.0f) {
            Approach(self->flyTime, 0.0f, dt);
            if (self->flyTime == 0.0f) return 0;
        }
        way.a = self->pos;
        self->vel += gravity * dt;
        self->pos += self->vel * dt;
        way.b = self->pos;
        CQueryLine query;
        query.GetRay().SetSegment(way.a, way.b);
        query.GetRay().SetMode(kRayNearest);
        RayHit hit;
        gCollision->pool.Rewind();
        query.excludeMask = kLayer00000001.Plus(kLayer01000000).Plus(kLayer02000000).Plus(kLayer00000020);
        if (Cast(query, hit)) {
            self->pos = hit.pos;
            NapalmBlob__StartPulse(self, -kPI);
            self->sizeSpeed = -1.0f / self->settings->fShrinkTime;
            ParticleEffect__Spawn(kNapalmLandEffects[self->kind], &self->pos, &hit.normal, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            Sfx3DPlayer* player = self->mgr->sfx;
            if (player) {
                VoiceHandle* voice = player->CreateVoiceForSound("glop");
                SetVoicePosition(player, voice, &self->pos);
                SfxPlayer__SetVoiceVolume(player, voice, 1.0f);
                SfxPlayer__StartVoice(player, voice);
                if (voice) VoiceHandle__Destroy(voice, 3);
            }
            ZeroVec(self->vel);
            NapalmBlob__Ignite(self, 2.0f);
            self->flags |= kNapalmStuck;
            self->normal = hit.normal;
            // On an actor it starts to shrink at once.
            if (hit.actor) self->lifetime = 0.001f;
            else self->lifetime = self->settings->fLifetime;
        }
    }
    self->instance.center = self->pos;
    self->instance.box.hi = self->pos + gNapalmModelBox->hi * self->size;
    self->instance.box.lo = self->pos + gNapalmModelBox->lo * self->size;
    Matrix__FromDirection(&self->rot, &self->normal, 2, 1, 1);
    Vec3f scale = self->scale * self->size;
    self->instance.mtx.SetScale(scale.x, scale.y, scale.z);
    self->instance.mtx.Mul(self->instance.mtx, self->rot);
    self->instance.mtx.SetPos(self->pos);
    return 1;
}

// Lights the blob: it smokes and explodes after `time` seconds. A blob that cannot burn gives off steam instead.
extern "C" void NapalmBlob__Ignite(NapalmBlob* self, float time)
{
    if (self->canBurn) {
        if (self->fuse == 0.0f) {
            self->fuse = time;
            U32 smoke = ParticleEmitter__Create("Zipline_Smoke", &self->pos, 0, 0, 0, 0, 1, 0, -1);
            Emitter__SetScale(smoke, 0x14, self->size);
            if (smoke) Emitter__SetLife(smoke, time);
            self->sizeSpeed = 0.0f;
            self->lifetime = 0.0f;
        }
    } else if (!self->emitter) {
        self->emitter = ParticleEmitter__Create("SteamWisp", &self->pos, &self->vel, 0, 0, 0, 0, 0, -1);
        if (self->emitter) Emitter__SetScale(self->emitter, 10, self->size);
    }
}

// Makes the blob wobble, larger ones less, unless it wobbles more already.
extern "C" void NapalmBlob__StartPulse(NapalmBlob* self, float angle)
{
    float amplitude = 0.35f;
    if (self->size > 1.0f && self->size < 3.0f) amplitude = (1.0f - self->size) * 0.075f + amplitude;
    else amplitude = 0.2f;
    if (amplitude < self->pulse) return;
    self->pulse = amplitude;
    self->pulseAngle = angle;
    float base = 0.6f;
    self->pulseBase = base;
    if (self->size > 1.0f && self->size < 3.0f) self->pulseBase = (1.0f - self->size) * 0.1f + base;
    else self->pulseBase = 0.4f;
}

// The wobble, once a second and weaker by 0.2 each second: height and width change against each other, the volume stays.
extern "C" void NapalmBlob__UpdatePulse(NapalmBlob* self, float dt)
{
    Approach(self->pulse, 0.0f, dt * 0.2f);
    if (self->pulse != 0.0f) {
        Vec3f* scale = &self->scale;
        self->pulseAngle = kTwoPI * dt + self->pulseAngle;
        float height = self->pulse * sinf(self->pulseAngle) + self->pulseBase;
        scale->z = height;
        float width = sqrtf(1.0f / height);
        self->scale.x = width;
        scale->y = width;
    }
}

// Shrinks the blob after its lifetime; 0 when nothing is left. A blob that still flies then disappears at once.
extern "C" int NapalmBlob__UpdateSize(NapalmBlob* self, float dt)
{
    if (self->sizeSpeed != 0.0f) {
        if (self->lifetime != 0.0f) {
            Approach(self->lifetime, 0.0f, dt);
            if (self->lifetime != 0.0f) goto alive;
        }
        if (!(self->flags & kNapalmStuck)) return 0;
        self->size = self->sizeSpeed * dt + self->size;
        if (self->size <= 0.0f) return 0;
    }
alive:
    return 1;
}

// Burns the fuse. At its end the blob explodes: effect, blast, camera shake and sound by its size. Returns 0 then.
extern "C" int NapalmBlob__UpdateFuse(NapalmBlob* self, float dt)
{
    if (self->fuse > 0.0f) {
        float left = self->fuse - dt;
        self->fuse = left;
        if (!(left > 0.0f)) {
            Vec3f* pos = &self->pos;
            ParticleEffect__Spawn("FireAcornHit", pos, &self->normal, 0, 0, 0.0f, self->size, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            BlastEvent blast;
            blast.kind = 3;
            blast.pos = *pos;
            float size = self->size;
            blast.innerRadius = size;
            blast.radius = size + size;
            blast.power = 0.2f;
            blast.knockUp = 1;
            CEventDispatcher__SendToAll(&gEvents, kBlastToAll, &blast, 0);
            ShakeCamera(self->size, self->size * 0.25f, 20.0f, 5.0f, 15.0f, gCameraMgr, *pos);
            if (self->size > 0.9f) Sfx__Play3DAtPos("large_explode", pos, 0);
            else Sfx__Play3DAtPos("napalm_ignite", pos, 0);
            return 0;
        }
    }
    return 1;
}

#ifdef WHOLE_UNIT
inline void NapalmBlobVars::Register() {
    TuningTable__AddFloat(this, &values.fStickiness, "fStickiness", 0.49f, 0.0f, 1.0f, -1);
    TuningTable__AddFloat(this, &values.fElasticity, "fElasticity", 0.0f, -1.0f, 1.0f, -1);
    TuningTable__AddFloat(this, &values.fTimeConstant, "fTimeConstant", 0.5f, 0.0f, 1.0f, -1);
    TuningTable__AddFloat(this, &values.fGravity, "fGravity", -9.8f, 0.0f, -19.6f, -1);
    TuningTable__AddFloat(this, &values.fAlpha, "fAlpha", 1.0f, 0.0f, 1.0f, -1);
    TuningTable__AddFloat(this, &values.fLifetime, "fLifetime", 40.0f, 0.0f, 100.0f, -1);
    TuningTable__AddFloat(this, &values.fShrinkTime, "fShrinkTime", 2.0f, 0.0f, 10.0f, -1);
}
#endif

NapalmManager::NapalmManager() : blobs(16, 16)
{
    RegisterHandler(&gEvents, this, EVENT_TO_LEVEL | EVENT_TO_ACTORS);
    ready = 0;
    ModelRef* model = LoadContext__LoadModel(&gDataPath, "replace\\napalmblob.dbl", 0, 0);
    if (model) {
        gNapalmModel = *model;
        Model* first = gNapalmModel.model ? gNapalmModel.model : gNapalmModel.lods->models[0];
        gNapalmModelBox = &first->box;
        gNapalmModelCenter = &first->center;
        ready = 1;
    }
    Audio__CreateSoundGroup3D(gSound, "Napalm", 8, kReclaimQuietest);
    sfx = CreateSfxPlayer(gSound, "napalm", "Napalm");
    Sfx3DPlayer__GetParams((Sfx3DPlayer*)sfx)->range = 20.0f;
}

NapalmManager::~NapalmManager()
{
    DestroySfxPlayer(gSound, sfx, 0);
    sfx = 0;
    FreeSoundGroup(gSound, "Napalm");
}

// Moves all blobs by the frame time, joins those that touch and limits their number.
extern "C" void NapalmManager__Update(NapalmManager* self)
{
    float dt = gTime.dt;
    if (Abs(dt) < 1e-7f) return;
    for (NapalmBlob* next = self->blobs.head; next;) {
        NapalmBlob* blob = next;
        next = next->next;
        if (!NapalmBlob__Update(blob, dt)) self->blobs.Free(blob);
    }
    NapalmManager__MergeBlobs(self);
    NapalmManager__LimitCount(self);
}

// With more than kMaxStuckBlobs waiting blobs, the one with the shortest rest of its lifetime starts to shrink.
extern "C" void NapalmManager__LimitCount(NapalmManager* self)
{
    float least = 10000.0f;
    NapalmBlob* oldest = 0;
    int count = 0;
    for (NapalmBlob* next = self->blobs.head; next;) {
        NapalmBlob* blob = next;
        next = next->next;
        float left = blob->lifetime;
        if (left > 0.0f) {
            count++;
            if (left < least) {
                least = left;
                oldest = blob;
            }
        }
    }
    if (count > kMaxStuckBlobs && oldest) {
        oldest->lifetime = 0.0f;
        oldest->sizeSpeed = -1.0f;
    }
}

// Something steps at a point: the blobs there wobble, splash and slosh.
extern "C" void NapalmManager__StepAt(NapalmManager* self, const Vec3f* point)
{
    for (NapalmBlob* next = self->blobs.head; next;) {
        NapalmBlob* blob = next;
        next = next->next;
        if (blob->flags & kNapalmStuck) {
            Vec3f d = blob->pos - *point;
            float reach = blob->size * 0.2f;
            if ((d * d).Ref().Sum() < reach * reach) {
                NapalmBlob__StartPulse(blob, -kPI);
                GP(char)* effects = kNapalmTouchEffects;
                ParticleEffect__Spawn(effects[blob->kind], &blob->pos, &blob->normal, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
                Sfx__Play3DAtPos("slosh_steps", &blob->pos, 0);
            }
        }
    }
}

// Is the point in a puddle, a stuck blob of kind 1?
extern "C" int NapalmManager__IsInPuddle(NapalmManager* self, const Vec3f* point)
{
    for (NapalmBlob* next = self->blobs.head; next;) {
        NapalmBlob* blob = next;
        next = next->next;
        if ((blob->flags & kNapalmStuck) && blob->kind == kNapalmPuddle) {
            Vec3f d = blob->pos - *point;
            float radius = blob->size * 0.1f;
            if (d.Length() < blob->size * 0.25f + radius) return 1;
        }
    }
    return 0;
}

// Stuck blobs of one kind on the same plane that touch: the larger one takes in the smaller one if they overlap, otherwise they are
// pushed along the line between them. A blob meets at most one other in a frame.
extern "C" void NapalmManager__MergeBlobs(NapalmManager* self)
{
    for (NapalmBlob* next = self->blobs.head; next;) {
        NapalmBlob* blob = next;
        next = next->next;
        blob->flags &= ~kNapalmTouched;
    }
    for (NapalmBlob* nextA = self->blobs.head; nextA;) {
        NapalmBlob* a = nextA;
        nextA = nextA->next;
        for (NapalmBlob* nextB = self->blobs.head; nextB;) {
            NapalmBlob* b = nextB;
            nextB = nextB->next;
            if (a != b && (a->flags & kNapalmStuck) && (b->flags & kNapalmStuck) && !(a->flags & kNapalmTouched) &&
                !(b->flags & kNapalmTouched) && a->kind == b->kind && Same_Napalm(a->normal, b->normal)) {
                Vec3f sideA = a->pos;
                Vec3f sideB = b->pos;
                Vec3f d = sideB - sideA;
                float distanceSq = Total((d * d).Ref());
                Vec3f n = d;
                NormalizeXyz(n);
                float radiusA = a->size * 0.1f;
                float radiusB = b->size * 0.1f;
                int overlap = distanceSq <= radiusA * radiusA + radiusB * radiusB;
                sideA += n * radiusA;
                sideB -= n * radiusB;
                d = sideB - sideA;
                float gapSq = Total((d * d).Ref());
                if (!overlap && gapSq >= 1e-4f) continue;
                a->flags |= kNapalmTouched;
                b->flags |= kNapalmTouched;
                if (!overlap && distanceSq > 2.5e-5f) {
                    float sizeA = a->size * 0.1f, sizeB = b->size * 0.1f;
                    float weightA, weightB;
                    if (sizeA > sizeB) {
                        weightA = (sizeA - sizeB) / (sizeA + sizeB);
                        weightB = 1.0f - weightA;
                    } else {
                        weightB = (sizeB - sizeA) / (sizeA + sizeB);
                        weightA = 1.0f - weightB;
                    }
                    a->vel += n * (weightA * 0.0025f);
                    b->vel += -(n * (weightB * 0.0025f));
                } else {
                    float sizeA = a->size, sizeB = b->size;
                    a->vel.Zero();
                    b->vel.Zero();
                    float lifetime;
                    if (a->lifetime < b->lifetime) lifetime = a->lifetime;
                    else lifetime = b->lifetime;
                    if (sizeA > sizeB) {
                        a->Grow(sizeB);
                        NapalmBlob__StartPulse(a, 0.0f);
                        a->lifetime = lifetime;
                        ParticleEffect__Spawn(SplashEffect(b->kind), &b->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
                        self->blobs.Free(b);
                    } else {
                        b->Grow(sizeA);
                        NapalmBlob__StartPulse(b, 0.0f);
                        b->lifetime = lifetime;
                        ParticleEffect__Spawn(SplashEffect(a->kind), &a->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
                        self->blobs.Free(a);
                        break;
                    }
                }
            }
        }
    }
}

// An explosion lights the blobs of kind 0 in its radius that do not burn yet.
void NapalmManager::HandleEvent(int id, void* data, CActor* sender)
{
    if (id != kBlastToAll) return;
    BlastEvent* blast = (BlastEvent*)data;
    float radiusSq = blast->radius * blast->radius;
    for (NapalmBlob* blob = blobs.head; blob; blob = blob->next) {
        int lit = blob->kind == kNapalmFuel;
        if (blob->fuse > 0.0f) lit = 0;
        else {
            Vec3f d = blast->pos - blob->pos;
            if (!(LenSq(d) <= radiusSq)) lit = 0;
        }
        if (lit) NapalmBlob__Ignite(blob, 0.25f);
    }
}
