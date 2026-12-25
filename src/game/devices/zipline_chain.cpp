// ZiplineChain: how the rope of a zip line hangs, swings under a load and is pushed by the player.
#define OWNS_800AC0BC
#include "game/functions.h"
#include "game/chain.h"
#include "game/offset.h"

extern "C" {
extern char lbl_803686E0[];             // vtable of ZiplineChain
extern F32 lbl_80406F8C;                // 180 / pi
extern F32 lbl_804050A8;                // 90, a push works up to this angle on the opposite side, degrees
extern F32 lbl_804050AC;                // 60, and on the side that it pushes to
extern F32 lbl_804050B0;                // 100, acceleration of a push
extern F32 lbl_804050B4;                // 10, length that the swing is scaled to for a step
extern F32 lbl_804050B8;                // -1, spring along the swing
extern F32 lbl_804050BC;                // -20, the same near the limit of the sag
extern F32 lbl_804050C0;                // -0.5, damping across the swing

// Results of the functions that return a point, and the guards of these local statics.
extern Vec3f lbl_803BF758, lbl_803BF764, lbl_803BF770;
extern S32 lbl_80405B98, lbl_80405B9C, lbl_80405BA0;

int SetChainName(BoneChain* self, const char* name) asm("BoneChain__SetName");
int FindBoneByName(Skeleton* skeleton, GP(Bone)* bone, const char* name) asm("Skeleton__FindBoneByName");
U32 CreateEmitter(const char* name, Vec3f* pos, int, int, int, int, int, int, int) asm("ParticleEmitter__Create");
int KillEmitter(U32 emitter) asm("ParticleEmitter__Kill");
// Ordinary calls: the compiler reorders those to the functions it knows.
float CallCos(float) asm("cosf");
float CallSin(float) asm("sinf");

void fn_800AEC44(ZiplineChain* self);
void fn_800AEC48();
Vec3f* ZiplineChain__GetPoint(ZiplineChain* self, float t);
}

static inline float Fabs(float x) { return __builtin_fabs(x); }
static inline void SubY(Vec3f& v, float d) { v.y -= d; }
static inline float Heading(const Vec3f& from, const Vec3f& to) { return Atan2(to.x - from.x, to.z - from.z); }
static inline ChainLink* Link(ZiplineChain* self, int i) { return &self->links[i]; }
static inline void Grow(Aabb& box, const Vec3f& p)
{
    box.lo = Min(p, box.lo);
    box.hi = Max(p, box.hi);
}
// Box around the links.
static inline void BoundLinks(ZiplineChain* self)
{
    self->lo = self->links[0].pos;
    self->hi = self->links[0].pos;
    for (int i = 1; i < self->count; i++) Grow(*(Aabb*)&self->lo, self->links[i].pos);
}
// The point of the straight line through a and b that is nearest to p.
static inline Vec3f ClosestOnLine(const Vec3f& a, const Vec3f& b, const Vec3f& p)
{
    Vec3f d = b - a;
    Vec3f r = a + d.Ref() * (Dot(p - a, d.Ref()) / Dot(d.Ref(), d.Ref()));
    return r;
}
// The part of d along an axis.
static inline Vec3f Project(const Vec3f& axis, const Vec3f& d) { return (axis * Dot(axis, d)).Ref() * (1.0f / LenSq(axis)); }
static inline Vec2f Project(const Vec2f& d, const Vec2f& axis) { return axis * axis.Dot(d) * (1.0f / axis.LenSq()); }
// Angle of a swing, 0 straight down.
static inline float SwingAngle(const Vec2f& v) { return Atan2(v.x, -v.y); }

extern "C" {
// Constructor.
ZiplineChain* ZiplineChain__ctor(ZiplineChain* self)
{
    BoneChain* base = (BoneChain*)BoneChain__ctor_8023E714(self);
    self->rest = 0;
    OFF(void*, self, 0x34) = lbl_803686E0;
    fn_800AEC44((ZiplineChain*)base);
    return self;
}
}

ZiplineChain::~ZiplineChain()
{
    if (rest) delete[] (Vec3f*)rest;
    if (indicator) KillEmitter(indicator);
    fn_800AEC48();
}

extern "C" {
void fn_800AEC44(ZiplineChain*) {}

void fn_800AEC48() {}
}

int ZiplineChain::ClearBones()
{
    if (rest) delete[] (Vec3f*)rest;
    rest = 0;
    return BoneChain::ClearBones();
}

extern "C" {
// Builds the chain from the bones "<name>1", "<name>2", ... of a model and sets the defaults of the settings. world is
// the matrix of the model if it is 0. Returns 0 after an error.
int ZiplineChain__Init(ZiplineChain* self, Instance* model, const char* name, const Mtx44* world)
{
    char boneName[0x18];
    PORT_TEMP0(GP(Bone), bone);
    if (!SetChainName(self, name)) return self->ClearBones();
    // The number has to fit into the 16 characters of a bone name.
    S32 limit = 1;
    S32 digits = 16 - strlen(name);
    if (digits > 0) {
        for (;;) {
            limit *= 10;
            if (--digits <= 0) break;
            if (limit > 0x7FFFFFFF / 10) {
                limit = 0x7FFFFFFF;
                break;
            }
        }
    }
    Skeleton* skeleton = model->skeleton;
    S32 n = 1;
    while (n < limit) {
        sprintf(boneName, "%s%d", name, n);
        if (!FindBoneByName(skeleton, &bone, boneName)) break;
        n++;
    }
    if (!self->AllocateBones(n)) return self->ClearBones();
    for (S32 i = 1; i < n; i++) {
        sprintf(boneName, "%s%d", name, i);
        FindBoneByName(skeleton, &bone, boneName);
        if (!self->SetBone(i, bone)) return self->ClearBones();
    }
    if (!world) world = &model->mtx;
    if (!self->Attach(model, world)) return self->ClearBones();
    self->SetMaxSag(3.0f);
    self->maxSagStart = 0.25f;
    self->maxSagEnd = 0.6f;
    self->tautness = 300.0f;
    self->damping = 0.94f;
    self->obbWidth = 0.1f;
    self->transferPoint = 0.0f;
    self->indicator = 0;
    self->swing.pos.Zero();
    self->swing.vel.Zero();
    self->push.Zero();
    self->sag = 0.0f;
    self->swingAngle = 0.0f;
    self->sagLimit = 0.0f;
    self->loadMass = 0.0f;
    self->SetLoaded(0);
    self->SetPushStalled(0);
    self->SetNearLimit(0);
    return 1;
}

// Hangs the rope between two points (without the second one: 10 along x and 3 down). The links are spread evenly, the
// last bone keeps its length. Then makes the effect at the transfer point.
void ZiplineChain__Hang(ZiplineChain* self, const Vec3f* from, const Vec3f* to)
{
    self->start = *from;
    self->end = *to;
    if (self->end.x == 3.39e38f) {
        self->end = self->start;
        self->end.x += 10.0f;
        SubY(self->end, 3.0f);
    }
    int i;
    int last = self->count - 1;
    float lastLength = self->links[last].bone->def->length;
    Vec3f step = self->end - self->start;
    Vec3f lastBone = step;
    lastBone.Normalize();
    lastBone *= lastLength;
    step -= lastBone;
    step *= 1.0f / (float)(self->count - 2);
    Vec3f p = self->start;
    for (i = 0; i < self->count - 1; i++) {
        Link(self, i)->pos = p;
        p += step;
    }
    Link(self, self->count - 1)->pos = self->end;
    BoundLinks(self);
    self->rest = new Vec3f[self->count];
    for (i = 0; i < self->count; i++) self->rest[i] = Link(self, i)->pos;
    self->length = (self->end - self->start).Ref().Length();
    self->yaw = Heading(self->start, self->end);
    if (self->transferPoint < 0.0f || self->transferPoint > 1.0f) self->transferPoint = 0.0f;
    if (self->transferPoint != 0.0f) {
        self->transferPos = self->start + (self->end - self->start) * self->transferPoint;
        self->indicator = CreateEmitter("ZipLineIndicator", &self->transferPos, 0, 0, 0, 0, 0, 0, -1);
    }
}

// Hangs a load on the rope, at the place nearest to a point.
void ZiplineChain__AttachLoad(ZiplineChain* self, const Vec3f* point, float mass)
{
    Vec3f nearest = ClosestOnLine(self->start, self->end, *point);
    self->loadPos = (nearest - self->start).Length() / self->length;
    self->loadPos = Max(self->loadPos, 0.0f);
    self->loadPos = Min(self->loadPos, 1.0f);
    self->loaded = 1;
    self->loadMass = mass;
    self->springRate = mass * 9.8f / (self->maxSag * 0.8333333f);
}

// Moves the load along the rope.
void ZiplineChain__MoveLoad(ZiplineChain* self, float distance)
{
    self->loadPos += distance / self->length;
    self->loadPos = Max(self->loadPos, 0.0f);
    self->loadPos = Min(self->loadPos, 1.0f);
}

// Pulls a rope without a load out as far as it goes, in the direction from a point to the start of the rope.
void ZiplineChain__Pull(ZiplineChain* self, const Vec3f* from)
{
    if (self->loadMass != 0.0f) return;
    Vec3f d = self->start - *from;
    Vec3f side(1.0f, 0.0f, 0.0f);
    Mtx33 turn;
    turn.SetRotY(self->yaw);
    side = side * turn;
    Vec3f up(0.0f, 1.0f, 0.0f);
    side = Project(side, d);
    up = Project(up, d);
    Vec2f& pull = self->swing.pos;
    pull.Set(side.Length(), up.Length());
    float l = pull.x * pull.x + pull.y * pull.y;
    if (l == 0.0f) {
        pull.x = 0.0f;
        pull.y = self->maxSag;
        return;
    }
    l = 1.0f / sqrtf(l);
    pull.x *= l;
    pull.y *= l;
    pull.Scale(self->maxSag);
}

// Takes the load off, the rope goes on swinging around its middle.
void ZiplineChain__ReleaseLoad(ZiplineChain* self)
{
    float value = 0.5f;     // one variable for both numbers: one register in the original
    self->loadPos = value;
    value = 0.0f;
    self->loadMass = self->swing.vel.x = self->swing.vel.y = value;
    self->SetLoaded(1);
    self->SetPushStalled(0);
    self->SetNearLimit(0);
}

// Has the load reached one of the ends?
int ZiplineChain__LoadAtEnd(ZiplineChain* self)
{
    float t = self->loadPos;
    if (t == 0.0f) return 1;
    S32 count = self->count;
    return (S32)((float)count * t) >= count - 1;
}

// A tenth of the velocity of the swing, in the world: what the load keeps when it lets go.
Vec3f* ZiplineChain__GetSwingVelocity(ZiplineChain* self)
{
    if (!lbl_80405B98) lbl_80405B98 = 1;
    const Vec2f& vel = self->swing.vel;
    float x = vel.x;
    x *= cosf(self->yaw);
    float y = vel.y;
    float z = vel.x;
    z *= -sinf(self->yaw);
    lbl_803BF758.Set(x, y, z);
    lbl_803BF758 *= 0.1f;
    return &lbl_803BF758;
}

// Place of the load.
Vec3f* ZiplineChain__GetLoadPoint(ZiplineChain* self) { return ZiplineChain__GetPoint(self, self->loadPos); }

// The point nearest to another one on the straight line through the ends of the rope.
Vec3f* ZiplineChain__ClosestPoint(ZiplineChain* self, const Vec3f* point)
{
    if (!lbl_80405B9C) lbl_80405B9C = 1;
    lbl_803BF764 = ClosestOnLine(self->start, self->end, *point);
    return &lbl_803BF764;
}

// Point of the hanging rope at t, 0 to 1.
Vec3f* ZiplineChain__GetPoint(ZiplineChain* self, float t)
{
    int i = (int)((float)self->count * t);
    if (i < 0) {
        i = 0;
        t = 0.0f;
    } else if (i > self->count - 1) {
        i = self->count - 1;
    }
    if (i == self->count - 1) {
        t = 0.0f;
    } else {
        t -= (float)i / (float)self->count;
        t *= (float)self->count;
    }
    if (!lbl_80405BA0) lbl_80405BA0 = 1;
    if (t == 0.0f) lbl_803BF770 = self->Pos(i);
    else lbl_803BF770 = self->Pos(i) + (self->Pos(i + 1) - self->Pos(i)) * t;
    return &lbl_803BF770;
}

// The player pushes to swing, x is the stick. A push that works against a fast swing far out stalls until the stick is
// back in the middle.
void ZiplineChain__Push(ZiplineChain* self, float x)
{
    if (x > 0.8f) x = 0.8f;
    else if (x < -0.8f) x = -0.8f;
    x *= 1.25f;
    if (self->pushStalled) {
        if (Fabs(x) < 0.1f) self->pushStalled = 0;
        else x = 0.0f;
    }
    self->push.Zero();
    float degrees = self->swingAngle * lbl_80406F8C;
    float lo = -(x < 0.0f ? lbl_804050AC : lbl_804050A8);
    float hi = x < 0.0f ? lbl_804050A8 : lbl_804050AC;
    if (degrees < lo || degrees > hi) return;
    self->push.Set(x * lbl_804050B0 * CallCos(self->swingAngle), x * lbl_804050B0 * CallSin(self->swingAngle));
    float d = self->push.Dot(self->swing.vel);
    if (d < lbl_804050B0 * -0.5f) self->push.Zero();
    if (d < -100.0f && Fabs(self->swingAngle) > Rad(40.0f)) self->pushStalled = 1;
}

// Start of a step: how far the rope can sag at the place of the load, less near its ends. When the limit grows the swing
// grows with it.
void ZiplineChain__BeginStep(ZiplineChain* self)
{
    self->prevSwing.pos = self->swing.pos;
    self->prevSwing.vel = self->swing.vel;
    if (self->loadMass == 0.0f) return;
    float part = 1.0f;
    float oldLimit = self->sagLimit;
    if (self->loadPos < self->maxSagStart) part = self->loadPos / self->maxSagStart;
    else if (self->loadPos > self->maxSagEnd) part = 1.0f - (self->loadPos - self->maxSagEnd) / (1.0f - self->maxSagEnd);
    self->sagLimit = part * self->maxSag;
    float sagSq = self->prevSwing.pos.LenSq();
    if (oldLimit < self->sagLimit && oldLimit != 0.0f && sagSq != 0.0f) {
        float target = self->sagLimit * (sqrtf(sagSq) / oldLimit);
        self->prevSwing.pos.Normalize();
        self->prevSwing.pos.Scale(target);
        sagSq = self->prevSwing.pos.LenSq();
    }
    self->taperStartSq = self->sagLimit * self->sagLimit * 0.6944444179534912f;     // (5 / 6) squared
    if (sagSq > self->taperStartSq) self->nearLimit = 1;
}

// One step of the swing.
void ZiplineChain__Step(ZiplineChain* self, float dt)
{
    if (dt == 0.0f) return;
    if (self->loadMass == 0.0f) {
        // A free rope is a spring of 4 Hz.
        float w = lbl_80406F6C * 4.0f;
        float damping = -0.3f;
        float k = w * w * dt;
        float inv = 1.0f / ((w * (2.0f * damping) + k) * dt + 1.0f);
        self->swing.vel = (self->prevSwing.vel - self->prevSwing.pos * k) * inv;
        self->swing.pos = self->prevSwing.pos + self->swing.vel * dt;
        self->sag = self->swing.pos.Length();
        return;
    }
    Vec2f spring = self->prevSwing.pos * -self->springRate;
    Vec2f gravity(0.0f, self->loadMass * -9.8f);
    Vec2f along, across;
    float sagSq = self->prevSwing.pos.LenSq();
    if (sagSq != 0.0f && self->prevSwing.vel.LenSq() != 0.0f) {
        Vec2f outward = Project(self->prevSwing.vel, self->prevSwing.pos);
        along = outward * lbl_804050B8;
        Vec2f right;
        right.SetPerp(self->prevSwing.pos);
        across = Project(self->prevSwing.vel, right) * lbl_804050C0;
        if (sagSq > self->taperStartSq && outward.Dot(self->prevSwing.pos) > 0.0f) along = outward * lbl_804050BC;
    } else {
        along.Zero();
        across.Zero();
    }
    Vec2f force = spring + gravity + along + across + self->push;
    // Near the limit the step is made with a swing of fixed length.
    float length;
    if (sagSq == 0.0f || !self->nearLimit) {
        length = lbl_804050B4;
    } else {
        length = self->prevSwing.pos.Length();
        self->prevSwing.pos *= lbl_804050B4 / length;
    }
    float scale = length / lbl_804050B4;
    self->swing.vel = self->prevSwing.vel + force * dt;
    self->swing.pos = self->prevSwing.pos + self->swing.vel * dt;
    self->prevSwing.pos *= scale;
    self->swing.pos *= scale;
    self->sag = self->swing.pos.Length();
    self->swingAngle = SwingAngle(self->swing.pos);
    if (self->sag <= self->sagLimit) return;
    // At the limit: only the velocity across the swing is left.
    self->sag = self->sagLimit;
    Vec2f& pos = self->swing.pos;
    pos.x = sinf(self->swingAngle) * self->sag;
    pos.y = -cosf(self->swingAngle) * self->sag;
    if (self->sag == 0.0f) return;
    self->swing.vel -= Project(self->swing.vel, self->swing.pos);
}
}
