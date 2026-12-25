// Swooshes: ribbons that follow a bone, two points or the path of a thrown object, and the generators that move sets of
// swooshes around a point.
#define OWNS_802A080C
#include "game/functions.h"
#include "game/actor.h"
#include "game/camera.h"
#include "game/effect.h"
#include "math/color.h"

// SwooshGenerator::flags
enum {
    kGeneratorRising,               // spirals that rise from the center
    kGeneratorRings,                // three rings, one in each coordinate plane
    kGeneratorTypeMask = 0x7,
    kGeneratorActive = 0x8,
    kGeneratorStopped = 0x10        // its swooshes only fade out, another generator may take them
};
enum { kSwooshKeepEnd = 0x400 };    // SwooshStreak::flags: the last vertex is drawn too
enum { kNoLibrary = kParticleLibraries };

extern "C" {
extern S32 lbl_8040605C;            // state of the random numbers of the particles
// Texture coordinates of the two edges, set at the first use.
extern Vec2f lbl_80406040;
extern S32 lbl_80406048;
extern Vec2f lbl_8040604C;
extern S32 lbl_80406054;
extern Mtx44 lbl_803D5F38;          // identity matrix

void SwooshStreak__FreeLibraryAssets(int library);
void SwooshStreak__KillLibraryStreaks(int library);
int SwooshStreak__CreateFromDef(int library, int index, Vec3f* from, Vec3f* to, float detail);
SwooshGenerator* SwooshGenerator__Construct(SwooshGenerator* self);
void SwooshGenerator__Destroy(SwooshGenerator* self, int flags);
void SwooshGenerator__Init(SwooshGenerator* self, SwooshGeneratorDef* def, int library, Vec3f* center, int copyCenter);
void SwooshGenerator__InitSpirals(SwooshGenerator* self, SwooshGeneratorDef* def);
void SwooshGenerator__InitRings(SwooshGenerator* self, SwooshGeneratorDef* def);
void SwooshGenerator__CreateSwooshes(SwooshGenerator* self, SwooshGeneratorDef* def);
int SwooshGenerator__Advance(SwooshGenerator* self, float dt);
int SwooshGenerator__AdvanceSpirals(SwooshGenerator* self, float dt);
int SwooshGenerator__AdvanceRings(SwooshGenerator* self, float dt);
void SwooshGenerator__Stop(SwooshGenerator* self);
SwooshStreak* SwooshStreak__Create(SwooshDef* def, int library, float detail, int count, Color* color, float alpha, float life, int additive, float range);
void SwooshStreak__Advance(SwooshStreak* self, float dt);
void SwooshStreak__AddFramePoint(SwooshStreak* self, float dt);
void SwooshStreak__AddPoint(SwooshStreak* self, float dt, Vec3f* ends);
void SwooshStreak__AddCurvePoints(SwooshStreak* self, SwooshPoint* a, SwooshPoint* b);
void SwooshStreak__BuildFromArc(SwooshStreak* self, float dt);
void SwooshStreak__FreeEntry(SwooshStreak* self);
Vec3f SwooshPoint__GetTangent(SwooshPoint* point, Vec3f* neighbour);
void SwooshStreak__Start(unsigned id);
void SwooshStreak__Stop(unsigned id, int now);
int SwooshStreak__Free(unsigned id);
float SwooshDef__EvalCurve(SwooshDef* def, int curve, float t);
void SwooshDef__MixColor(SwooshDef* def, U8* color, float t);
float Swoosh__RandomVary(float value, int variance);

int FindSwoosh(const char* name, int* library, int* index) asm("ParticleMgr__FindSwoosh");
int FindSwooshGenerator(const char* name, int* library, int* index) asm("ParticleMgr__FindSwooshGenerator");
Vec3f GetBoneStart(void* actor, int bone) asm("CActor__GetBoneStartPos");
void* memset_varargs(void*, int, ...) asm("memset");
void SetTexture(void* model, int stage, short texture, int tevMode, int wrapS, int wrapT, int filter, int blend) asm("ProcModel__SetLayer");
void AddStrip(void* model, U16* indices, unsigned short count) asm("ProcModel__AddStrip");
}

static inline SwooshDef* GetSwooshDef(int library, int index) { return (SwooshDef*)ParticleMgr__GetSwooshDef(library, index); }

// The pool and the list destroy a generator with SwooshGenerator__Destroy.
template <> inline void NodePool<SwooshGenerator>::Free(SwooshGenerator* p)
{
    if (p) {
        SwooshGenerator__Destroy(p, 2);
        Link(p)->next = Link(head);
        head = p;
    }
}
template <> inline void List<SwooshGenerator>::Delete(SwooshGenerator* n)
{
    if (head == n) head = n->next;
    else n->prev->next = n->next;
    if (tail == n) tail = n->prev;
    else n->next->prev = n->prev;
    if (owns) {
        if (n) SwooshGenerator__Destroy(n, 3);
    } else {
        n->prev = 0;
        n->next = 0;
    }
    count--;
}

// Frees everything. Only the first free swoosh gets an empty box, as in the original.
extern "C" void SwooshStreak__ResetSystem()
{
    SwooshStreak__KillLibraryStreaks(0);
    SwooshStreak__FreeLibraryAssets(0);
    memset(lbl_803D7078.limitDefs, 0, sizeof(lbl_803D7078.limitDefs));
    SwooshStreak* s = (SwooshStreak*)lbl_803D7078.free.head;
    AABB__SetEmpty(&s->box);
    for (; s; s = s->next) s->id = 0;
}

// Shuts the system down.
extern "C" void SwooshStreak__ShutdownSystem()
{
    SwooshStreak__KillLibraryStreaks(0);
    SwooshStreak__FreeLibraryAssets(0);
    if (lbl_803D7078.generators) delete lbl_803D7078.generators;
    lbl_803D7078.generators = 0;
    if (lbl_803D7078.streaks) MemFree(lbl_803D7078.streaks);
    memset(&lbl_803D7078, 0, sizeof(SwooshMgr));
}

// Gives the swoosh a new id, which is not 0, and puts it on the list of those in use. The returned 0 is needed for the
// order of the instructions in SwooshStreak__AllocateEntry.
static inline int Register(SwooshMgr* mgr, SwooshStreak* s)
{
    unsigned short serial = mgr->nextSerial;
    mgr->nextSerial = serial + 1;
    s->serial = serial;
    if (s->id == 0) {
        serial = mgr->nextSerial;
        mgr->nextSerial = serial + 1;
        s->serial = serial;
    }
    SList__PushFront(&mgr->used, s);
    int none = 0;
    s->flags = 0;
    return none;
}

// A cleared swoosh from the free list, or 0.
extern "C" SwooshStreak* SwooshStreak__AllocateEntry()
{
    SwooshMgr* mgr = &lbl_803D7078;
    if (!mgr->free.head) return 0;
    SwooshStreak* s = (SwooshStreak*)SList__PopFront(mgr);
    s->index = s - mgr->streaks;
    int none = Register(mgr, s);
    s->vertices = (VertexBufferRef*)none;
    s->model = (ProcModel*)none;
    s->actor = (CActor*)none;
    s->from = (Vec3f*)none;
    s->to = (Vec3f*)none;
    s->arc = (SwooshArc*)none;
    AABB__SetEmpty(&s->box);
    return s;
}

// Frees the swooshes of a particle library (a database handle), or all of them for 0.
extern "C" void SwooshStreak__FreeLibraryAssets(int library)
{
    int index = -1;
    if (library) {
        index = ParticleMgr__FindLibrary(library);
        if (index == kNoLibrary) return;
    }
    SwooshStreak* s = (SwooshStreak*)lbl_803D7078.used.head;
    while (s) {
        SwooshStreak* cur = s;
        s = s->next;
        if (!library || cur->library == index) SwooshStreak__FreeEntry(cur);
    }
}

// Frees the generators of a particle library (a database handle), or all of them for 0.
extern "C" void SwooshStreak__KillLibraryStreaks(int library)
{
    int index = -1;
    if (library) {
        index = ParticleMgr__FindLibrary(library);
        if (index == kNoLibrary) return;
    }
    SwooshGenerator* g = lbl_803D7078.generators->head;
    while (g) {
        SwooshGenerator* cur = g;
        g = g->next;
        if (!library || cur->library == index) lbl_803D7078.generators->Free(cur);
    }
}

// Creates a swoosh without a definition that follows the part from start to end (0 to 1) of a bone.
// These functions return the id of the swoosh, 0 if there is none left.
extern "C" int SwooshStreak__CreateOnBone(CActor* actor, int bone, Color* color, float alpha, float life, float detail, float range, float start, float end, int additive)
{
    SwooshStreak* s = SwooshStreak__Create(0, -1, detail, 0, color, alpha, life, additive, range);
    if (!s) return 0;
    s->actor = actor;
    s->bone = bone;
    s->insetStart = start;
    s->insetEnd = end;
    if (start == 1.0f && end == 0.0f) s->flags |= kSwooshReversed;
    else if (start != 0.0f || end != 1.0f) s->flags |= kSwooshInset;
    return s->id;
}

// Creates a swoosh of `count` points that the caller sets with SwooshStreak__SetPoint.
extern "C" int SwooshStreak__CreateManual(int count, Color* color, int additive, float alpha, float life, float range)
{
    SwooshStreak* s = SwooshStreak__Create(0, -1, 1.0f, count, color, alpha, life, additive, range);
    if (!s) return 0;
    s->flags |= kSwooshKeepEnd | kSwooshManual;
    return s->id;
}

// Creates the named swoosh; it follows two points of the caller.
extern "C" int SwooshStreak__CreateByName(const char* name, Vec3f* from, Vec3f* to, float detail)
{
    int library;
    int index;
    int id;
    if (FindSwoosh(name, &library, &index)) id = SwooshStreak__CreateFromDef(library, index, from, to, detail);
    else id = 0;
    return id;
}

extern "C" int SwooshStreak__CreateFromDef(int library, int index, Vec3f* from, Vec3f* to, float detail)
{
    SwooshStreak* s = SwooshStreak__Create(GetSwooshDef(library, index), library, detail, 0, 0, 0.0f, 0.0f, 0, 0.0f);
    int id;
    if (s) {
        unsigned short flags = s->flags;
        s->from = from;
        flags |= kSwooshPoints;
        s->to = to;
        s->flags = flags;
        id = s->id;
    } else {
        id = 0;
    }
    return id;
}

// Creates the named swoosh on the part from start to end (0 to 1) of a bone.
extern "C" int SwooshStreak__CreateByNameOnBone(const char* name, CActor* actor, int bone, float start, float end, float detail)
{
    int library;
    int index;
    if (!FindSwoosh(name, &library, &index)) return 0;
    SwooshStreak* s = SwooshStreak__Create(GetSwooshDef(library, index), library, detail, 0, 0, 0.0f, 0.0f, 0, 0.0f);
    if (!s) return 0;
    s->actor = actor;
    s->bone = bone;
    s->insetStart = start;
    s->insetEnd = end;
    if (start == 1.0f && end == 0.0f) s->flags |= kSwooshReversed;
    else if (start != 0.0f || end != 1.0f) s->flags |= kSwooshInset;
    return s->id;
}

static inline SwooshGenerator* Construct(SwooshGenerator* g)
{
    if (!g) return 0;
    return SwooshGenerator__Construct(g);
}
static inline SwooshGenerator* NewGenerator(PoolList<SwooshGenerator>* list)
{
    SwooshGenerator* g = Construct(list->pool.Alloc());
    if (g) list->AddTail(g);
    return g;
}

// Creates the named generator. It follows `center`, or stays where that is now.
extern "C" SwooshGenerator* SwooshGenerator__Create(const char* name, Vec3f* center, int copyCenter)
{
    int library;
    int index;
    if (!FindSwooshGenerator(name, &library, &index)) return 0;
    SwooshGenerator* g = NewGenerator(lbl_803D7078.generators);
    if (!g) return 0;
    SwooshGenerator__Init(g, (SwooshGeneratorDef*)ParticleMgr__GetSwooshGeneratorDef(library, index), library, center, copyCenter);
    return g;
}

extern "C" void SwooshGenerator__Remove(SwooshGenerator* self) { lbl_803D7078.generators->Free(self); }

// Advances the generators, then the swooshes.
extern "C" void SwooshStreak__AdvanceAll()
{
    float dt = gTime.dt;
    if (dt == 0.0f) return;
    SwooshGenerator* g = lbl_803D7078.generators->head;
    while (g) {
        SwooshGenerator* cur = g;
        g = cur->next;
        if (!SwooshGenerator__Advance(cur, dt)) lbl_803D7078.generators->Free(cur);
    }
    for (SwooshStreak* s = (SwooshStreak*)lbl_803D7078.used.head; s; s = s->next) SwooshStreak__Advance(s, dt);
}

extern "C" int SwooshStreak__RenderAll()
{
    SwooshMgr* mgr = &lbl_803D7078;
    if (mgr->used.head) {
        fn_8028D338(0);
        RenderState__Change(kRenderState_DepthWrite, 0);
        RenderState__Lock(kRenderState_DepthWrite);
        SwooshStreak* s = (SwooshStreak*)mgr->used.head;
        while (s) {
            SwooshStreak* cur = s;
            s = s->next;
            if ((cur->flags & (kSwooshActive | kSwooshVisible)) == (kSwooshActive | kSwooshVisible)) {
                if (!cur->opacity || *cur->opacity != 0.0f) {
                    if (Frustum__TestAABBIn(&((View*)SceneMgr__GetCurrentView())->frustum, (int)&cur->box, 0))
                        ProcModel__DrawWithTextureMatrices(cur->model, &lbl_803D5F38, &lbl_803D5FB8, &lbl_803D5F38, 0);
                }
            }
        }
        fn_8028D378(0);
        RenderState__Unlock(kRenderState_DepthWrite);
    }
}

// Constructor
extern "C" SwooshGenerator* SwooshGenerator__Construct(SwooshGenerator* self)
{
    self->swooshes = 0;
    self->from = 0;
    self->to = 0;
    self->heights = 0;
    self->angles = 0;
    self->radii = 0;
    self->riseSpeeds = 0;
    self->halfWidths = 0;
    self->halfHeights = 0;
    self->heightOffsets = 0;
    return self;
}

// Destructor
extern "C" void SwooshGenerator__Destroy(SwooshGenerator* self, int flags)
{
    if (self->swooshes) {
        for (int i = 0; i < self->count; i++) SwooshStreak__Free(self->swooshes[i]);
        MemFree(self->swooshes);
        self->swooshes = 0;
    }
    if (self->from) { MemFree(self->from); self->from = 0; }
    if (self->to) { MemFree(self->to); self->to = 0; }
    if (self->heights) { MemFree(self->heights); self->heights = 0; }
    if (self->angles) { MemFree(self->angles); self->angles = 0; }
    if (self->radii) { MemFree(self->radii); self->radii = 0; }
    if (self->riseSpeeds) { MemFree(self->riseSpeeds); self->riseSpeeds = 0; }
    if (self->halfWidths) { MemFree(self->halfWidths); self->halfWidths = 0; }
    if (self->halfHeights) { MemFree(self->halfHeights); self->halfHeights = 0; }
    if (self->heightOffsets) { MemFree(self->heightOffsets); self->heightOffsets = 0; }
    if (flags & 1) operator delete(self);
}

// Sets a new generator up. It counts as stopped until its first update near a camera.
extern "C" void SwooshGenerator__Init(SwooshGenerator* self, SwooshGeneratorDef* def, int library, Vec3f* center, int copyCenter)
{
    self->library = library;
    if (copyCenter) {
        self->center = &self->ownCenter;
        self->ownCenter = *center;
    } else {
        self->center = center;
    }
    self->delay = Swoosh__RandomVary(def->delay, def->delayVar);
    self->rangeSq = def->range * def->range;
    unsigned flags = def->type & kGeneratorTypeMask;
    flags |= kGeneratorActive | kGeneratorStopped;
    self->flags = flags;
    switch (flags & kGeneratorTypeMask) {
    case kGeneratorRising: SwooshGenerator__InitSpirals(self, def); break;
    case kGeneratorRings: SwooshGenerator__InitRings(self, def); break;
    }
}

// Sets up the rising spirals: enough swooshes for the time that one of them rises and fades out.
extern "C" void SwooshGenerator__InitSpirals(SwooshGenerator* self, SwooshGeneratorDef* def)
{
    self->orbitRadius = def->orbitRadius;
    self->orbitRadiusVar = def->orbitRadiusVar;
    self->height = def->height;
    self->riseSpeed = def->riseSpeed;
    self->riseSpeedVar = def->riseSpeedVar;
    self->orbitSpeed = def->orbitSpeed;
    self->width = def->width;
    self->widthVar = def->widthVar;
    self->heightOffset = def->heightOffset;
    self->heightOffsetVar = def->heightOffsetVar;
    self->perInterval = def->perInterval;
    self->interval = def->interval;
    self->turn = def->turn;
    SwooshDef* swoosh = GetSwooshDef(self->library, def->swoosh);
    float t = self->height / self->riseSpeed + (float)swoosh->life * (10.0f / 255.0f);
    self->count = self->perInterval;
    while (t > 0.0f) {
        t -= self->interval;
        self->count += self->perInterval;
    }
    SwooshGenerator__CreateSwooshes(self, def);
    self->heights = (F32*)MemAlloc(self->count * sizeof(F32), 8);
    self->angles = (F32*)MemAlloc(self->count * sizeof(F32), 8);
    self->radii = (F32*)MemAlloc(self->count * sizeof(F32), 8);
    self->riseSpeeds = (F32*)MemAlloc(self->count * sizeof(F32), 8);
    self->halfWidths = (F32*)MemAlloc(self->count * sizeof(F32), 8);
    self->halfHeights = (F32*)MemAlloc(self->count * sizeof(F32), 8);
    self->heightOffsets = (F32*)MemAlloc(self->count * sizeof(F32), 8);
    self->flags &= ~kGeneratorTypeMask;
    self->current = 0;
    self->time = 0.0f;
    self->firstAngle = 0.0f;
}

// Sets up the three rings.
extern "C" void SwooshGenerator__InitRings(SwooshGenerator* self, SwooshGeneratorDef* def)
{
    self->count = 3;
    SwooshGenerator__CreateSwooshes(self, def);
    self->time = 0.0f;
    self->flags = (self->flags & ~kGeneratorTypeMask) | kGeneratorRings;
}

// Creates the swooshes. If the definition has a limit and it is reached, the generator gets none; it takes them from a
// stopped generator in SwooshGenerator__Advance.
extern "C" void SwooshGenerator__CreateSwooshes(SwooshGenerator* self, SwooshGeneratorDef* def)
{
    int i;
    for (i = 0; i < SwooshMgr::kLimits; i++) if ((int)def == lbl_803D7078.limitDefs[i]) break;
    if (i == SwooshMgr::kLimits) {
        self->limit = -1;
    } else {
        self->limit = i;
        if (lbl_803D7078.limitCounts[i] >= lbl_803D7078.limits[i]) return;
        lbl_803D7078.limitCounts[i]++;
    }
    self->swooshes = (U32*)MemAlloc(self->count * sizeof(U32), 8);
    self->from = (Vec3f*)MemAlloc(self->count * sizeof(Vec3f), 8);
    self->to = (Vec3f*)MemAlloc(self->count * sizeof(Vec3f), 8);
    for (i = 0; i < self->count; i++)
        self->swooshes[i] = SwooshStreak__CreateFromDef(self->library, def->swoosh, &self->from[i], &self->to[i], 1.0f);
}

// Advances a generator; 0 when it is to be removed.
extern "C" int SwooshGenerator__Advance(SwooshGenerator* self, float dt)
{
    if (!(self->flags & kGeneratorActive)) return 1;
    // `delay` is in fact the time that the generator lives; 0 is for ever.
    if (self->delay > 0.0f) {
        self->delay -= dt;
        if (self->delay < 0.0f) return 0;
    }
    float nearest = 3.39e38f;
    for (Scene* scene = (Scene*)SceneMgr__FindSceneByType(kSceneScreen); scene; scene = (Scene*)SceneMgr__FindSceneInListByType(scene, kSceneScreen)) {
        Vec3f d = scene->pos - *self->center;
        float distSq = LenSq(d);
        if (distSq < nearest) nearest = distSq;
    }
    if (nearest > self->rangeSq) {
        SwooshGenerator__Stop(self);
        return 1;
    }
    if (!self->swooshes) {
        // Take them from an inactive generator with the same limit, or from the one that was stopped first.
        SwooshGenerator* old = 0;
        for (SwooshGenerator* n = lbl_803D7078.generators->head; n; n = n->next) {
            if (n->limit == self->limit && n->swooshes) {
                SwooshGenerator* g = n;
                if (!(g->flags & kGeneratorActive)) {
                    old = g;
                    break;
                }
                if (g->flags & kGeneratorStopped) {
                    if (!old || g->stopSerial < old->stopSerial) old = g;
                }
            }
        }
        if (!old) return 1;
        self->swooshes = old->swooshes;
        self->from = old->from;
        self->to = old->to;
        old->swooshes = 0;
        old->from = 0;
        old->to = 0;
    }
    int type = self->flags & kGeneratorTypeMask;
    self->flags &= ~kGeneratorStopped;
    switch (type) {
    case kGeneratorRising: return SwooshGenerator__AdvanceSpirals(self, dt);
    case kGeneratorRings: return SwooshGenerator__AdvanceRings(self, dt);
    }
    return 1;
}

static inline void Move(Vec3f& v, float x, float y, float z) { v.Set(v.x + x, v.y + y, v.z + z); }

// Rising spirals: starts `perInterval` swooshes at each interval and moves the active ones.
extern "C" int SwooshGenerator__AdvanceSpirals(SwooshGenerator* self, float dt)
{
    self->time -= dt;
    if (self->time <= 0.0f) {
        float step = lbl_80406F6C / (float)self->perInterval;
        float angle = self->firstAngle;
        for (int i = 0; i < self->perInterval; i++) {
            SwooshStreak__Stop(self->swooshes[self->current], 1);
            SwooshStreak__Start(self->swooshes[self->current]);
            // With a `heightOffset`, which is the life of a swoosh, it starts at a random height and angle.
            if (self->heightOffset == 0.0f) {
                self->heights[self->current] = 0.0f;
                self->angles[self->current] = angle;
                self->radii[self->current] = Swoosh__RandomVary(self->orbitRadius, self->orbitRadiusVar);
                self->riseSpeeds[self->current] = Swoosh__RandomVary(self->riseSpeed, self->riseSpeedVar);
                self->heightOffsets[self->current] = 0.0f;
            } else {
                self->heights[self->current] = Rand__FloatMax(&lbl_8040605C, self->height);
                self->angles[self->current] = Rand__FloatMax(&lbl_8040605C, lbl_80406F6C);
                self->radii[self->current] = Swoosh__RandomVary(self->orbitRadius, self->orbitRadiusVar);
                self->riseSpeeds[self->current] = Swoosh__RandomVary(self->riseSpeed, self->riseSpeedVar);
                self->heightOffsets[self->current] = Swoosh__RandomVary(self->heightOffset, self->heightOffsetVar);
            }
            if (self->riseSpeeds[self->current] <= 0.0f) self->riseSpeeds[self->current] = 0.1f;
            // The ribbon is at a right angle to its path.
            float half = Swoosh__RandomVary(self->width, self->widthVar) * 0.5f;
            float slope = Atan2(-(self->radii[self->current] * self->orbitSpeed), self->riseSpeeds[self->current]);
            float s = sinf(slope);
            float c = cosf(slope);
            self->halfWidths[self->current] = half * c;
            self->halfHeights[self->current] = half * s;
            self->current++;
            if (self->current == self->count) self->current = 0;
            angle += step;
        }
        self->time += self->interval;
        self->firstAngle = WrapPi(self->firstAngle + self->turn);
    }
    for (int i = 0; i < self->count; i++) {
        if (lbl_803D7078.Get(self->swooshes[i])->flags & kSwooshActive) {
            self->heights[i] += self->riseSpeeds[i] * dt;
            self->angles[i] += self->orbitSpeed * dt;
            float angle = self->angles[i];
            float s = sinf(angle);
            float c = cosf(angle);
            Vec3f p = *self->center;
            Move(p, self->radii[i] * s, self->heights[i], self->radii[i] * c);
            Vec3f across(self->halfWidths[i] * c, self->halfHeights[i], self->halfWidths[i] * -s);
            self->from[i] = p + across;
            self->to[i] = p - across;
            if (self->heights[i] >= self->height) SwooshStreak__Stop(self->swooshes[i], 0);
            // heightOffsets holds the time that is left to a swoosh, 0 for one that ends at the top.
            if (self->heightOffsets[i] != 0.0f) {
                self->heightOffsets[i] -= dt;
                if (self->heightOffsets[i] <= 0.0f) SwooshStreak__Stop(self->swooshes[i], 0);
            }
        }
    }
    return 1;
}

static inline void SetOffset(Vec3f& v, const Vec3f& p, float x, float y, float z) { v.Set(p.x + x, p.y + y, p.z + z); }

// Three pairs of points circle the center, at the distances 2 and 3, one pair in each coordinate plane.
extern "C" int SwooshGenerator__AdvanceRings(SwooshGenerator* self, float dt)
{
    self->time += dt;
    float angle = WrapPi(self->time * 3.0f);
    float c = cosf(angle);
    float s = sinf(angle);
    float z = self->center->z, x = self->center->x;
    self->from[0].Set(x + s * 3.0f, self->center->y, z + c * 3.0f);
    SetOffset(self->to[0], *self->center, s * 2.0f, 0.0f, c * 2.0f);
    SetOffset(self->from[1], *self->center, 0.0f, s * 3.0f, c * 3.0f);
    SetOffset(self->to[1], *self->center, 0.0f, s * 2.0f, c * 2.0f);
    SetOffset(self->from[2], *self->center, s * 3.0f, c * 3.0f, 0.0f);
    SetOffset(self->to[2], *self->center, s * 2.0f, c * 2.0f, 0.0f);
    for (int i = 0; i < self->count; i++) SwooshStreak__Start(self->swooshes[i]);
    return 1;
}

extern "C" void SwooshGenerator__Activate(SwooshGenerator* self) { self->flags |= kGeneratorActive; }

extern "C" void SwooshGenerator__Deactivate(SwooshGenerator* self)
{
    self->flags &= ~kGeneratorActive;
    SwooshGenerator__Stop(self);
}

// Lets the swooshes fade out.
extern "C" void SwooshGenerator__Stop(SwooshGenerator* self)
{
    if (self->flags & kGeneratorStopped) return;
    self->flags |= kGeneratorStopped;
    self->stopSerial = lbl_803D7078.nextStopSerial++;
    for (int i = 0; i < self->count; i++) {
        SwooshStreak* s = lbl_803D7078.Get(self->swooshes[i]);
        if (s->flags & kSwooshActive) SwooshStreak__Stop(s->id, 0);
    }
}

// Creates a swoosh, not started. `detail` is the number of points per frame at 30 frames per second; `count` sets
// their number directly. With a definition, color, alpha (0 to 1), life (seconds), additive and range are ignored.
extern "C" SwooshStreak* SwooshStreak__Create(SwooshDef* def, int library, float detail, int count, Color* color, float alpha, float life, int additive, float range)
{
    SwooshStreak* s = SwooshStreak__AllocateEntry();
    if (!s) return 0;
    s->library = library;
    s->flags = 0;
    s->def = def;
    if (color) *(U32*)s->color = color->Word();
    s->alpha = alpha * 255.0f;
    s->minBrightness = 0.0f;
    s->brightness = 0;
    s->opacity = 0;
    if (def) s->life = (float)(unsigned)def->life * (10.0f / 255.0f);
    else s->life = life;
    float frames = s->life * 30.0f;
    int n = (int)(detail * frames);
    if (count) n = count;
    if (detail == 1.0f) s->flags |= kSwooshStraight;
    if (def) s->range = (float)(unsigned)def->range * (50.0f / 255.0f);
    else s->range = range;
    if (def) additive = (def->flags >> 2) & 1;
    s->points = (SwooshPoint*)MemAlloc(n * sizeof(SwooshPoint), 8);
    s->pointCount = n;
    s->current = 0;
    int i;
    for (i = 0; i < n; i++) s->points[i].alpha = 1.0f;
    s->vertices = (VertexBufferRef*)VertexBufferRef__ctor(operator new(sizeof(VertexBufferRef)));
    s->model = new ProcModel;
    U32 texCoordSizes[8];
    U32* sizes = texCoordSizes;
    memset_varargs(sizes, 0, sizeof(texCoordSizes));
    texCoordSizes[0] = 2;
    int vertexCount = n * 2;
    VertexBufferRef__Create(s->vertices, vertexCount, 1, sizes);
    VertexBufferRef__BeginWrite(s->vertices);
    for (i = 0; i < vertexCount; i += 2) {
        if (!lbl_80406048) { lbl_80406040.Set(0.0f, 0.0f); lbl_80406048 = 1; }
        if (!lbl_80406054) { lbl_8040604C.Set(1.0f, 0.0f); lbl_80406054 = 1; }
        s->vertices->TexCoord(i) = lbl_80406040;
        s->vertices->TexCoord(i + 1) = lbl_8040604C;
    }
    VertexBufferRef__Flush(s->vertices);
    int texture;
    if (def) texture = def->texture;
    else texture = TextureMgr__GetDefaultTexture();
    s->colorScale = 1.0f;
    s->alphaScale = 1.0f;
    if (def) {
        s->colorScale = (float)(unsigned)def->colorScale * (1.0f / 255.0f);
        s->alphaScale = (float)(unsigned)def->alphaScale * (1.0f / 255.0f);
    }
    ProcModel__AllocateGeometry(s->model, 0);
    SetTexture(s->model, 0, texture, 3, 1, 1, 1, additive ? kBlend_Add : kBlend_Alpha);
    ProcModel__SetVertices(s->model, s->vertices);
    U16* indices = (U16*)MemAlloc(vertexCount * sizeof(U16), 8);
    for (i = 0; i < vertexCount; i++) indices[i] = i;
    AddStrip(s->model, indices, vertexCount);
    MemFree(indices);
    SwooshStreak__Stop(s->id, 0);
    return s;
}

static inline float ToFloat(U8 v) { return (float)(unsigned)v; }
static inline void Scale(Color& c, float k)
{
    c.r = (int)(k * ToFloat(c.r));
    c.g = (int)(k * ToFloat(c.g));
    c.b = (int)(k * ToFloat(c.b));
}
static inline float Channel(SwooshDef* def, int curve, float t) { float v = SwooshDef__EvalCurve(def, curve, t) * 255.0f; return v; }

// Ages the points, adds the new ones and writes both edges to the vertex buffer.
extern "C" void SwooshStreak__Advance(SwooshStreak* self, float dt)
{
    if (!(self->flags & kSwooshActive)) return;
    // Distance to the nearest camera, from the box of the last frame or from the start.
    if (self->flags & kSwooshHasBounds) {
        Vec3f center;
        center = AABB__GetCenter(&self->box);
        float nearest = 3.39e38f;
        for (Scene* scene = (Scene*)SceneMgr__FindSceneByType(kSceneScreen); scene; scene = (Scene*)SceneMgr__FindSceneInListByType(scene, kSceneScreen)) {
            float distSq = LenSq(scene->pos - center);
            if (distSq < nearest) nearest = distSq;
        }
        self->distance = sqrtf(nearest);
        self->box.hi.x = Clamp(self->box.hi.x, -100000.0f, 100000.0f);
        SetY(self->box.hi, Clamp(Y(self->box.hi), -100000.0f, 100000.0f));
        SetZ(self->box.hi, Clamp(Z(self->box.hi), -100000.0f, 100000.0f));
        self->box.lo.x = Clamp(self->box.lo.x, -100000.0f, 100000.0f);
        SetY(self->box.lo, Clamp(Y(self->box.lo), -100000.0f, 100000.0f));
        SetZ(self->box.lo, Clamp(Z(self->box.lo), -100000.0f, 100000.0f));
        if (Abs(self->box.hi.x) < 0.0000001f || Abs(Y(self->box.hi)) < 0.0000001f || Abs(Z(self->box.hi)) < 0.0000001f) self->box.hi.Set(0.1f, 0.1f, 0.1f);
        if (Abs(self->box.lo.x) < 0.0000001f || Abs(Y(self->box.lo)) < 0.0000001f || Abs(Z(self->box.lo)) < 0.0000001f) self->box.lo.Set(-0.1f, -0.1f, -0.1f);
        self->distance -= (self->box.hi - self->box.lo).Length() * 0.5f;
        if (self->distance < 0.0f) self->distance = 0.0f;
        self->flags &= ~kSwooshHasBounds;
    } else if (self->flags & kSwooshGrowing) {
        Vec3f start;
        switch (self->flags & kSwooshSourceMask) {
        case kSwooshBone: start = self->actor->CActor::pos; break;
        case kSwooshPoints: start = *self->from; break;
        case kSwooshArc: start = self->arc->start; break;
        case kSwooshManual: start = self->points->pos; break;
        }
        float nearest = 3.39e38f;
        for (Scene* scene = (Scene*)SceneMgr__FindSceneByType(kSceneScreen); scene; scene = (Scene*)SceneMgr__FindSceneInListByType(scene, kSceneScreen)) {
            float distSq = LenSq(scene->pos - start);
            if (distSq < nearest) nearest = distSq;
        }
        self->distance = sqrtf(nearest);
    } else {
        self->distance = 3.39e38f;
    }
    if (self->distance >= self->range) {
        if (self->flags & kSwooshGrowing) {
            self->flags |= kSwooshTooFar;
            self->flags &= ~kSwooshVisible;
        } else {
            SwooshStreak__Stop(self->id, 1);
        }
        return;
    }
    if ((self->flags & (kSwooshGrowing | kSwooshTooFar)) == (kSwooshGrowing | kSwooshTooFar)) SwooshStreak__Start(self->id);
    int grow = (self->flags >> 4) & 1;
    if (!(self->flags & kSwooshSourceMask) && !CActor__IsBoneRenderable(self->actor, (U8)self->bone)) grow = 0;
    if (grow) {
        switch (self->flags & kSwooshSourceMask) {
        case kSwooshBone:
        case kSwooshPoints: SwooshStreak__AddFramePoint(self, dt); break;
        case kSwooshArc: SwooshStreak__BuildFromArc(self, dt); break;
        case kSwooshManual: break;
        }
    }
    for (int j = 0; j < self->pointCount; j++) self->points[j].time -= dt;
    float brightness = 1.0f;
    if (self->brightness) brightness = Max(*self->brightness, self->minBrightness);
    Color color;
    if (!self->def) {
        color = *(Color*)self->color;
        color.r = (int)(ToFloat(color.r) * brightness);
        color.g = (int)(ToFloat(color.g) * brightness);
        color.b = (int)(ToFloat(color.b) * brightness);
    }
    // It fades out between 5 and its range.
    float opacity = 1.0f;
    if (self->distance > 5.0f) opacity -= (self->distance - 5.0f) / (self->range - 5.0f);
    if (self->opacity) opacity *= *self->opacity;
    int n = 0;
    AABB__SetEmpty(&self->box);
    self->flags |= kSwooshHasBounds;
    VertexBufferRef__BeginWrite(self->vertices);
    int i = self->current;
    SwooshPoint* point = &self->points[i];
    while (point->time > 0.0f) {
        float left = point->time / self->life;
        float t = 1.0f - left;
        float width = point->width;
        if (self->def) width *= SwooshDef__EvalCurve(self->def, kCurveWidth, t);
        else width *= left;
        if (self->def) {
            if ((int)self->def->flags < 0) {
                color.r = (int)(brightness * Channel(self->def, kCurveRed, t));
                color.g = (int)(brightness * Channel(self->def, kCurveGreen, t));
                color.b = (int)(brightness * Channel(self->def, kCurveBlue, t));
            } else {
                SwooshDef__MixColor(self->def, &color.r, SwooshDef__EvalCurve(self->def, kCurveRed, t));
                Scale(color, brightness);
            }
            color.a = (int)(opacity * Channel(self->def, kCurveAlpha, t) * self->points[i].alpha);
        } else {
            color.a = (int)(opacity * self->alpha * left * self->points[i].alpha);
        }
        Vec3f p = point->pos + point->dir * width;
        AABB__AddPoint(&self->box, &p);
        self->vertices->Pos(n) = p;
        self->vertices->Color(n) = color.Word();
        n++;
        color.r = (int)(ToFloat(color.r) * self->colorScale);
        color.g = (int)(ToFloat(color.g) * self->colorScale);
        color.b = (int)(ToFloat(color.b) * self->colorScale);
        color.a = (int)(ToFloat(color.a) * self->alphaScale);
        p = point->pos - point->dir * width;
        AABB__AddPoint(&self->box, &p);
        self->vertices->Pos(n) = p;
        self->vertices->Color(n) = color.Word();
        n++;
        i--;
        if (i < 0) i = self->pointCount - 1;
        point = &self->points[i];
        if (i == self->current) break;
    }
    if (n <= 2) {
        self->flags &= ~kSwooshVisible;
        if (!(self->flags & kSwooshGrowing)) self->flags &= ~kSwooshActive;
    } else {
        self->flags |= kSwooshVisible;
        // The strip always has all vertices: the rest are transparent copies of the last one.
        if (!(self->flags & kSwooshKeepEnd)) n--;
        if (n < self->pointCount * 2) {
            Vec3f p = self->vertices->Pos(n - 1);
            for (; n < self->pointCount * 2; n++) {
                self->vertices->Pos(n) = p;
                self->vertices->Color(n) = 0;
            }
        }
    }
    VertexBufferRef__Flush(self->vertices);
}

static inline void SubY(Vec3f& v, float d) { v.y -= d; }

// Adds the points of this frame, from the bone or from the two points.
extern "C" void SwooshStreak__AddFramePoint(SwooshStreak* self, float dt)
{
    Vec3f ends[2];
    switch (self->flags & kSwooshSourceMask) {
    case kSwooshBone:
        if (self->flags & kSwooshReversed) {
            ends[0] = CActor__GetBonePos(self->actor, (U8)self->bone);
            ends[1] = GetBoneStart(self->actor, (U8)self->bone);
        } else {
            ends[0] = GetBoneStart(self->actor, (U8)self->bone);
            ends[1] = CActor__GetBonePos(self->actor, (U8)self->bone);
        }
        if (self->flags & kSwooshInset) {
            Vec3f bone[2];
            bone[0] = ends[0];
            bone[1] = ends[1];
            if (self->insetStart != 0.0f) ends[0] = bone[0] + (bone[1] - bone[0]) * self->insetStart;
            if (self->insetEnd != 0.0f) ends[1] = bone[0] + (bone[1] - bone[0]) * self->insetEnd;
        }
        if (self->flags & kSwooshVertical) {
            Vec3f mid = (ends[0] + ends[1]) * 0.5f;
            float half = (ends[0] - ends[1]).Length() * 0.5f;
            ends[0] = mid;
            SubY(ends[0], half);
            ends[1] = mid;
            AddY(ends[1], half);
        }
        break;
    case kSwooshPoints:
        ends[0] = *self->from;
        ends[1] = *self->to;
        break;
    case kSwooshArc:
        break;
    }
    SwooshStreak__AddPoint(self, dt, ends);
}

// Adds a point between the two ends, and those on the curve from the last one to it.
extern "C" void SwooshStreak__AddPoint(SwooshStreak* self, float dt, Vec3f* ends)
{
    SwooshPoint* last = &self->points[self->current];
    self->current++;
    if (self->current >= self->pointCount) self->current = 0;
    SwooshPoint* point = &self->points[self->current];
    point->pos = (ends[0] + ends[1]) * 0.5f;
    point->dir = ends[0] - point->pos;
    point->width = point->dir.Length();
    if (point->width != 0.0f) point->dir *= 1.0f / point->width;
    point->time = self->life + dt;
    point->normal.x = 3.39e38f;
    SwooshStreak__AddCurvePoints(self, last, point);
}

// Fills the space between two points with a cubic curve. The steps are 0.1 long, up to 5.1 at the end of the range.
// b, the current point, is written again behind the new ones.
extern "C" void SwooshStreak__AddCurvePoints(SwooshStreak* self, SwooshPoint* a, SwooshPoint* b)
{
    if (self->flags & kSwooshStraight) return;
    if (a->time <= 0.0f) return;
    float spacing = 0.1f;
    if (self->distance > 5.0f) spacing += (self->distance - 5.0f) / (self->range - 5.0f) * 5.0f;
    float distSq = LenSq((b->pos - a->pos).Ref());
    if (distSq <= spacing * spacing) return;
    Vec3f tangentA = SwooshPoint__GetTangent(a, &b->pos);
    Vec3f tangentB = SwooshPoint__GetTangent(b, &a->pos);
    float length = sqrtf(distSq);
    int n = (int)(length / spacing);
    float k = length * 0.25f;
    tangentA *= k;
    tangentB *= k;
    Vec3f p1 = a->pos + tangentA;
    Vec3f p2 = b->pos + tangentB;
    if (n > self->pointCount - 2) n = self->pointCount - 2;
    float step = 1.0f / (float)(n + 1);
    Vec3f dirStep = (b->dir - a->dir) * step;
    float widthStep = (b->width - a->width) * step;
    float timeStep = (b->time - a->time) * step;
    SwooshPoint last = *b;
    float t = step;
    Vec3f dir = a->dir + dirStep;
    float width = a->width + widthStep;
    float time = a->time + timeStep;
    for (int i = 0; i < n; i++) {
        SwooshPoint* point = &self->points[self->current];
        point->dir = dir;
        float inv = 1.0f / point->dir.Length();
        point->dir *= inv;
        point->width = width;
        point->time = time;
        point->normal.x = 3.39e38f;
        float s = 1.0f - t;
        float b0 = s * s * s;
        float t3 = t * 3.0f;
        float b1 = s * s * t3;
        float tt3 = t * t * 3.0f;
        float b2 = s * tt3;
        float b3 = t * t * t;
        point->pos = a->pos * b0;
        point->pos += p1 * b1;
        point->pos += p2 * b2;
        point->pos += last.pos * b3;
        t += step;
        dir += dirStep;
        width += widthStep;
        time += timeStep;
        self->current++;
        if (self->current >= self->pointCount) self->current = 0;
    }
    self->points[self->current] = last;
}

// Takes all points from the path of a thrown object. The ribbon is horizontal.
extern "C" void SwooshStreak__BuildFromArc(SwooshStreak* self, float dt)
{
    self->current = 0;
    Vec3f vel = self->arc->vel;
    float angle = Yaw(vel);
    float s = sinf(angle);
    float c = cosf(angle);
    Vec3f side(c * self->arcWidth, 0.0f, s * -self->arcWidth);
    Vec3f ends[2];
    float t = 0.0f;
    while (self->current < self->pointCount - 1) {
        Vec3f p = *MathUtil__GetBallisticPathPosition(self->arc, t);
        ends[0] = p - side;
        ends[1] = p + side;
        SwooshStreak__AddPoint(self, dt, ends);
        t += self->arcStep;
    }
}

extern "C" void SwooshStreak__FreeEntry(SwooshStreak* self)
{
    delete self->model;
    VertexBufferRef* vertices = self->vertices;
    self->model = 0;
    if (vertices) SwooshStreak__DestroyResource(vertices, 3);
    self->vertices = 0;
    MemFree(self->points);
    self->points = 0;
    self->id = 0;
    SList__Remove(&lbl_803D7078.used, self);
    SList__PushFront(&lbl_803D7078.free, self);
}

// Unit tangent of the curve at a point, at a right angle to the ribbon's width. The first call for a point takes the
// direction to its neighbour and stores it; the call for the other side returns the opposite, so the curve has no kink.
extern "C" Vec3f SwooshPoint__GetTangent(SwooshPoint* point, Vec3f* neighbour)
{
    if (X(point->normal) != 3.39e38f) return -point->normal;
    Vec3f q = *neighbour - point->dir * Dot(*neighbour - point->pos, point->dir);
    point->normal = q - point->pos;
    if (!Normalize(point->normal)) {
        if (point->dir.x == 0.0f && Z(point->dir) == 0.0f) point->normal.Set(1.0f, 0.0f, 0.0f);
        else point->normal.Set(-Z(point->dir), 0.0f, -X(point->dir));
    }
    return point->normal;
}

// Starts a swoosh; its old points disappear.
extern "C" void SwooshStreak__Start(unsigned id)
{
    SwooshStreak* s = lbl_803D7078.Get(id);
    if (s->id != id) return;
    if ((s->flags & (kSwooshActive | kSwooshGrowing | kSwooshTooFar)) == (kSwooshActive | kSwooshGrowing)) return;
    s->flags = (s->flags | kSwooshActive | kSwooshGrowing) & ~kSwooshTooFar;
    for (int i = 0; i < s->pointCount; i++) s->points[i].time = 0.0f;
}

// Ends a swoosh now, or lets it fade out.
extern "C" void SwooshStreak__Stop(unsigned id, int now)
{
    SwooshStreak* s = lbl_803D7078.Get(id);
    if (s->id != id) return;
    if (now) s->flags &= ~kSwooshActive;
    else s->flags &= ~kSwooshGrowing;
}

extern "C" int SwooshStreak__IsActive(unsigned id)
{
    SwooshStreak* s = lbl_803D7078.Get(id);
    if (s->id != id) return 0;
    if (s->flags & kSwooshActive) return 1;
    return 0;
}

extern "C" int SwooshStreak__Free(unsigned id)
{
    SwooshStreak* s = lbl_803D7078.Get(id);
    if (s->id == id) SwooshStreak__FreeEntry(s);
}

// Multiplies the alpha by a value that the caller owns, read in each frame.
extern "C" void SwooshStreak__SetOpacityPtr(unsigned id, F32* opacity)
{
    SwooshStreak* s = lbl_803D7078.Get(id);
    if (s->id != id) return;
    s->opacity = opacity;
}

// Makes the ribbon upright: only the middle and the length of the bone are used.
extern "C" void SwooshStreak__SetVertical(unsigned id, int on)
{
    SwooshStreak* s = lbl_803D7078.Get(id);
    if (s->id != id) return;
    if (on) s->flags |= kSwooshVertical;
    else s->flags &= ~kSwooshVertical;
}

// Sets the two edges at one point of a swoosh from SwooshStreak__CreateManual.
extern "C" void SwooshStreak__SetPoint(unsigned id, int index, Vec3f* from, Vec3f* to)
{
    SwooshStreak* s = lbl_803D7078.Get(id);
    if (s->id != id) return;
    if (index >= s->pointCount) return;
    s->current = index - 1;
    Vec3f ends[2];
    ends[0] = *from;
    ends[1] = *to;
    SwooshStreak__AddPoint(s, 0.0f, ends);
    s->current = 0;
}

// Value of a curve at t, 0 to 1.
extern "C" float SwooshDef__EvalCurve(SwooshDef* def, int curve, float t)
{
    ParticleCurve& c = def->curves[curve];
    float v;
    switch (c.type) {
    case ParticleCurve::kCubic: {
        float s = 1.0f - t;
        v = s * s * s * c.start + 3.0f * s * s * t * c.mid[0].value + 3.0f * s * t * t * c.mid[1].value + t * t * t * c.end;
        break;
    }
    case ParticleCurve::kPieces: {
        ParticleCurve::Knot* a = c.mid;
        if (t < a->time) {
            v = c.start + (a->value - c.start) * t / a->time;
        } else {
            ParticleCurve::Knot* b = &c.mid[1];
            if (t < b->time) v = a->value + (b->value - a->value) * (t - a->time) / (b->time - a->time);
            else v = b->value + (c.end - b->value) * (t - b->time) / (1.0f - b->time);
        }
        break;
    }
    case ParticleCurve::kLine:
        v = c.start + (c.end - c.start) * t;
        break;
    case ParticleCurve::kConstant:
        return c.start;
    default:
        return 1.0f;
    }
    if (v > c.max) return c.max;
    if (v < c.min) return c.min;
    return v;
}

// Mixes the two colours of the definition.
extern "C" void SwooshDef__MixColor(SwooshDef* def, U8* color, float t)
{
    U8* end = def->colorEnd;
    U8* start = def->colorStart;
    color[0] = start[0] + (int)(t * (float)(end[0] - start[0]));
    color[1] = start[1] + (int)(t * (float)(end[1] - start[1]));
    color[2] = start[2] + (int)(t * (float)(end[2] - start[2]));
}

// Changes a value at random by up to `variance` percent; the sign stays. 255 gives anything between -value and value.
extern "C" float Swoosh__RandomVary(float value, int variance)
{
    if (variance) {
        float r = RandRange(&lbl_8040605C, -1.0f, 1.0f);
        if (variance == 0xff) {
            value = value * r;
        } else if (value >= 0.0f) {
            float percent = value * 0.01f;
            value = percent * (float)variance * r + value;
            if (value <= 0.0f) value = 0.001f;
        } else {
            float percent = value * 0.01f;
            value = percent * (float)variance * r + value;
            if (value >= 0.0f) value = -0.001f;
        }
    }
    return value;
}
