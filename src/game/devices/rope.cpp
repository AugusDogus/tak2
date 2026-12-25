// CRope: a rope to climb and swing on. Its attach node can be tied to a second point; the rope then hangs as a catenary.
#define OWNS_801FD57C
#include "game/functions.h"
#include "game/camera.h"
#include "game/chain.h"
#include "game/devices.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/files.h"
#include "game/path.h"
#include "game/script.h"
#include "game/world.h"

// Function of one variable for MathUtil__FindRootSecant, which looks for its root (descriptive name).
struct RootFunction {
    virtual int RootFunction_v00() asm("fn_801B7684");
    virtual int Eval(float x, F32* y) = 0;          // 0 if there is no value at x
};

// Length of a catenary with the parameter x, less the length of the rope (name from the matched function). The parameter is the
// radius of the curve at its lowest point.
struct RopeCatenaryFunction : RootFunction {
    F32 length;                     // 0x04 of the rope
    F32 halfSpan;                   // 0x08 half the horizontal distance of the ends
    F32 shift;                      // 0x0C atanh(height / length)

    RopeCatenaryFunction();
    virtual int Eval(float x, F32* y);
};
SIZE_CHECK(RopeCatenaryFunction, 0x10);

extern "C" {
extern char gAttrReader[];              // reader of the level settings
extern const S32 lbl_8040706C;          // CProtagonist::pushHint: 1
extern const S32 lbl_8040705C;          // kChainGravity
extern const S32 lbl_80407060;          // kChainWind
extern S32 lbl_803D6A94[];              // number of the frame that is drawn, compare InstanceInfo::drawnFrame
extern Vec3f lbl_803D613C;              // zero

int BindNumberedBones(BoneChain* chain, Instance* model, const char* name, const Mtx44* world) asm("BoneChain__BindNumberedBones");
void AdvanceScript(ts_Actor* ts, int thread, U16 ticks) asm("ts_Advance");
float FindNearestPoint(BoneChain* chain, const Vec3f* point, Vec3f* nearest, S32* link, F32* fraction) asm("BoneChain__FindNearestPoint");
int BendChainTo(DynamicBoneChain* chain, const Vec3f* point, int startLink, int steps) asm("DynamicBoneChain__BendToPoint");

void CRope__UpdateBox(CRope* self);
void CRope__LayOutAttached(CRope* self, const Vec3f* point);
void CRope__ResetAttach(CRope* self);
int RopeCatenaryFunction__Setup(RopeCatenaryFunction* self, float length, float span, float height);
}

// Value of a setting that is missing.
#define kNotSet 3.39e38f
#define kIntNotSet 0x7fffffff

CRope::CRope() : CSimple(*kClass_Rope)
{
    Colliders& shapes = hits;
    shapes.capacity = 20;
    shapes.items = hitItems;
    shapes.count = 0;
    attachPositions = 0;
    unk_63C = 0;
    unk_640 = 0;
    unk_644 = 0;
    unk_638 = 0;
}

CRope::~CRope()
{
    if (attachPositions) delete[] attachPositions;
    delete (Path*)unk_638;
}

static inline char* Setting(const char* name) { return Attr__ReadString(gAttrReader, name, name); }

// Reads the settings of the section rope_info: options, the point or instance that the attach node is tied to and the one that
// the rope swings to. Then sets up the chain "Rope".
int CRope::Simple_v45()
{
    if (!CSimple::Simple_v45()) return 0;
    pushHint = lbl_8040706C;
    attachState = kRopeReleased;
    attachFlags = 0;
    slippery = 0;
    pump = 1;
    autoSwinger = 0;
    swingStart = 0;
    unk_610 = 1;
    swingSide = 1.0f;
    swingTime = 0.0f;
    hasSwingTarget = 0;
    Vec3f attachPoint;
    Vec3f target;
    if (hasAttributes) {
        fn_801E1DFC(gAttrReader);
        AttribReader_BeginSection(gAttrReader, "rope_info");
        { int on = 0; char* s = Setting("rope_slippery"); if (s && strcasecmp(s, "False")) on = 1; slippery = on; }
        { char* s = Setting("rope_pump"); int on = 0; if (!s || !strcasecmp(s, "True")) on = 1; pump = on; }
        {
            char* attach = Setting("rope_attach");
            if (attach && !strcasecmp(attach, "True")) {
                char* type = Setting("attach_type");
                char* name = Setting("attach_name");
                if (type && *type && name && *name) {
                    if (!strcasecmp(type, "point")) {
                        Vec3f* point = NamedPoint__FindByName((char*)&gDataPath, name, 0);
                        if (point) { attachPoint = *point; attachFlags = kRopeAttached; }
                    } else if (!strcasecmp(type, "instance")) {
                        Instance* instance = (Instance*)LoadContext__FindInstanceByName((char*)&gDataPath, name, 0, 1);
                        if (instance) { attachPoint = instance->mtx.Pos(); attachFlags = kRopeAttached; }
                    }
                }
                attachNode = Attr__ReadInt(gAttrReader, "attach_node", "attach_node");
                if (attachNode == kIntNotSet) attachNode = 0;
                {
                    char* s = Setting("attach_event");
                    if (s && *s) {
                        attachFlags |= kRopeSendEvent;
                        attachEvent = EventNameRegistry__ResolveId((char*)&lbl_803D5328, s);
                    }
                }
                { char* s = Setting("rope_leave_scene_reset"); if (!s || !strcasecmp(s, "True")) attachFlags |= kRopeLeaveSceneReset; }
                {
                    char* s = Setting("rope_timed_reset");
                    if (s && !strcasecmp(s, "True")) {
                        attachFlags |= kRopeTimedReset;
                        resetTime = Attr__ReadFloat(gAttrReader, "rope_reset_time", "rope_reset_time");
                        if (resetTime == kNotSet) resetTime = 0.0f;
                    }
                }
                { char* s = Setting("rope_allow_release"); if (!s || !strcasecmp(s, "True")) attachFlags |= kRopeAllowRelease; }
            }
        }
        {
            char* s = Setting("rope_target");
            if (s && !strcasecmp(s, "True")) {
                char* type = Setting("rope_target_type");
                char* name = Setting("rope_target_name");
                if (type && *type && name && *name) {
                    if (!strcasecmp(type, "point")) {
                        Vec3f* point = NamedPoint__FindByName((char*)&gDataPath, name, 0);
                        if (point) { target = *point; hasSwingTarget = 1; }
                    } else if (!strcasecmp(type, "instance")) {
                        Instance* instance = (Instance*)LoadContext__FindInstanceByName((char*)&gDataPath, name, 0, 0);
                        if (instance) { target = instance->mtx.Pos(); hasSwingTarget = 1; }
                    }
                }
            }
        }
        { int on = 0; char* s = Setting("rope_autoSwinger"); if (s && strcasecmp(s, "False")) on = 1; autoSwinger = on; }
        if (autoSwinger) {
            float strength = Attr__ReadFloat(gAttrReader, "rope_autoSwingStrength", "rope_autoSwingStrength");
            if (strength != kNotSet) autoSwingStrength = strength;
        }
    }
    category |= kLayer02000000;
    category |= kLayer00200000;
    includeMask = kLayer40000000.Plus(kLayer10000000);
    ZeroVec(vel);
    ZeroVec(angVel);
    int first = 0;                      // a variable: with a literal the code comes out in another order
    BindNumberedBones(&chain, ts, "Rope", (const Mtx44*)first);
    chain.SetIterationRate(450.0f);
    chain.SetGlobalDamping(1.0f);
    chain.gravity.Set(0.0f, -9.81f, 0.0f);
    chain.SetControlMask(first, lbl_80407054);
    chain.SetMass(0, 1.0f);
    for (int i = 1; i < chain.Count(); i++) {
        chain.SetControlMask(i, lbl_8040705C | lbl_80407060);
        chain.SetMass(i, 1.0f);
        chain.SetDragCoefficient(i, 0.1f);
    }
    if (attachFlags & kRopeAttached) {
        if (attachNode <= 0 || attachNode >= chain.Count()) attachFlags = 0;
        else CRope__LayOutAttached(this, &attachPoint);
    }
    if (hasSwingTarget) {
        target -= chain.Pos(0);
        targetHeading = Atan2N(target.x, target.z);
    }
    CRope__UpdateBox(this);
    CSimple__SetSurfaceTypeByName(this, "rope", 0);
    motion = kRopeMoving;
    return 1;
}

static inline const Vec3f& Lo(const BoneChain& chain) { return chain.lo; }
static inline const Vec3f& Hi(const BoneChain& chain) { return chain.hi; }

extern "C" {
// Puts the box of the actor around the chain, with a margin of 0.5.
void CRope__UpdateBox(CRope* self)
{
    self->obbCenter = (Lo(self->chain) + Hi(self->chain)) * 0.5f;
    ObbShape& shape = self->box;
    shape.box.hi.Set(0.5f, 0.5f, 0.5f);
    shape.box.hi += self->chain.hi - self->obbCenter;
    shape.box.lo = -shape.box.hi;
    shape.radius = shape.box.hi.Length();
}

// Link of the rope that is nearest to a point, 0 if it is farther away than the radius. Also gives the nearest point and its
// place on the link.
int CRope__FindLinkNear(CRope* self, const Vec3f* point, Vec3f* nearest, F32* fraction, float radius)
{
    S32 link;
    float distSq = FindNearestPoint(&self->chain, point, nearest, &link, fraction);
    if (distSq > radius * radius) return 0;
    return link;
}

// Bends the rope to a point, searching from a link on. Returns the link, or -1 if the point is out of reach.
int CRope__BendTo(CRope* self, const Vec3f* point, int startLink) { return BendChainTo(&self->chain, point, startLink, 1); }

// Unties the attach node if the settings allow it.
void CRope__ReleaseAttach(CRope* self)
{
    if ((self->attachFlags & (kRopeAttached | kRopeAllowRelease)) == (kRopeAttached | kRopeAllowRelease)) {
        self->chain.SetControlMask(self->attachNode, lbl_8040705C | lbl_80407060);
        self->attachState = kRopeReleased;
    }
    self->motion = kRopeMoving;
}

static inline EventHandler* Handler(EventHandler& handler) { return &handler; }

// The avatar let go of an attached rope: sends the attach event and starts the wait for the reset. The rope itself gets the
// event before and after the others, with 0 and 1 as data, if it has an AI script.
void CRope__OnReleased(CRope* self)
{
    if (self->attachFlags & kRopeAttached) {
        if (self->attachFlags & kRopeSendEvent) {
            if (self->ts->threads[TS_THREAD_AI])
                CEventDispatcher__Send((char*)&gEvents, self->attachEvent, 0, self, Handler(*self));
            CEventDispatcher__Send((char*)&gEvents, self->attachEvent, (int)self, self, 0);
            if (self->ts->threads[TS_THREAD_AI])
                CEventDispatcher__Send((char*)&gEvents, self->attachEvent, 1, self, Handler(*self));
        }
        if (self->attachFlags & kRopeLeaveSceneReset) {
            self->attachState = kRopeWaitLeaveScene;
        } else if (self->attachFlags & kRopeTimedReset) {
            self->attachState = kRopeWaitTime;
            self->resetTimeLeft = self->resetTime;
        }
    }
}

// Gives the attach node, its place when it is tied, and the state. Returns 0 for a rope without a second point.
int CRope__GetAttachment(CRope* self, S32* node, Vec3f* pos, S32* state)
{
    if (self->attachFlags & kRopeAttached) {
        *node = self->attachNode;
        *pos = self->attachPositions[self->attachNode];
        *state = self->attachState;
        return 1;
    }
    return 0;
}

// Ties the attach node to its place again.
void CRope__SetFixedAttach(CRope* self)
{
    if ((self->attachFlags & kRopeAttached) && self->attachState != kRopeFixed) {
        self->chain.SetControlPos(self->attachNode, self->attachPositions[self->attachNode]);
        self->chain.SetControlMask(self->attachNode, lbl_80407054);
        self->attachState = kRopeFixed;
        self->motion = kRopeMoving;
    }
}

// Ties the attach node to a new place.
void CRope__AttachTo(CRope* self, const Vec3f* point)
{
    if (self->attachFlags & kRopeAttached) {
        self->chain.SetControlPos(self->attachNode, self->attachPositions[self->attachNode]);
        self->chain.SetControlMask(self->attachNode, lbl_80407054);
        self->attachState = kRopeFixed;
        self->motion = kRopeMoving;
        CRope__LayOutAttached(self, point);
    }
}

// Lets the attach node follow a position, which has to stay valid.
void CRope__SetMovingAttach(CRope* self, Vec3f* position)
{
    if (self->attachFlags & kRopeAttached) {
        self->heldPosition = position;
        self->chain.SetControlMask(self->attachNode, lbl_80407054);
        self->attachState = kRopeHeld;
    }
}

static inline float Cosh(float x) { return (expf(x) + expf(-x)) * 0.5f; }
static inline float Sinh(float x) { return (expf(x) - expf(-x)) * 0.5f; }
static inline float Asinh(float x) { return logf(x + sqrtf(x * x + 1.0f)); }

// Works out where the nodes are when the attach node is tied to a point, and moves the rope there: a catenary from the first node
// to the point, the rest hanging straight down. If the rope is too short, only the attach node moves.
void CRope__LayOutAttached(CRope* self, const Vec3f* point)
{
    int i;
    float length = 0.0f;
    for (i = 1; i <= self->attachNode; i++) length += self->chain.RestLength(i);
    Vec3f d = *point - self->chain.Pos(0);
    RopeCatenaryFunction catenary;
    float span = LenXZ(d);
    F32 scale = 1.0f;
    if (!RopeCatenaryFunction__Setup(&catenary, length, span, Y(d)) || !MathUtil__FindRootSecant(&catenary, &scale, 0.01f, 0.005f, 100)) {
        if (!self->attachPositions) self->attachPositions = new Vec3f[self->chain.Count()];
        for (i = 0; i < self->chain.Count(); i++) self->attachPositions[i] = self->chain.Pos(i);
        self->attachPositions[self->attachNode] = *point;
        CRope__ResetAttach(self);
        return;
    }
    // Horizontal direction.
    if (!IsZero(span, 1.0f)) {
        float inv = 1.0f / span;
        d.x *= inv;
        SetZ(d, Z(d) * inv);
    } else {
        d.x = 0.0f;
        SetZ(d, 0.0f);
    }
    float start = span * 0.5f / scale - catenary.shift;
    float startHeight = scale * Cosh(start);
    float startLength = scale * Sinh(start);
    if (!self->attachPositions) self->attachPositions = new Vec3f[self->chain.Count()];
    self->attachPositions[0] = self->chain.Pos(0);
    length = 0.0f;
    for (i = 1; i < self->attachNode; i++) {
        length += self->chain.RestLength(i);
        float u = Asinh((length - startLength) / scale);
        self->attachPositions[i].y = Y(self->attachPositions[0]) + scale * Cosh(u) - startHeight;
        float along = scale * (u + start);
        self->attachPositions[i].x = X(self->attachPositions[0]) + along * d.x;
        self->attachPositions[i].z = Z(self->attachPositions[0]) + along * Z(d);
    }
    self->attachPositions[self->attachNode] = *point;
    length = 0.0f;
    for (i = self->attachNode + 1; i < self->chain.Count(); i++) {
        length += self->chain.RestLength(i);
        self->attachPositions[i].Set(point->x, point->y - length, point->z);
    }
    CRope__ResetAttach(self);
}

// Ties the attach node to its place again and moves all nodes at once.
void CRope__ResetAttach(CRope* self)
{
    if (self->attachFlags & kRopeAttached) {
        self->chain.SetControlPos(self->attachNode, self->attachPositions[self->attachNode]);
        self->chain.SetControlMask(self->attachNode, lbl_80407054);
        DynamicBoneChain__SetPositions(&self->chain, self->attachPositions, 10);
        self->attachState = kRopeFixed;
        self->motion = kRopeMoving;
    }
}
}

static inline void StopForces(RopeChain& chain)
{
    for (int i = 0; i < chain.count; i++) chain.nodes[i].force.Set(0.0f, 0.0f, 0.0f);
    if (chain.nextChain) DynamicBoneChain__ClearForces(chain.nextChain);
}

// Finds out whether the rope still moves, pushes one that swings by itself, and ties the attach node again when the time has
// come.
void CRope::Actor_v14()
{
    if (ts->threads[TS_THREAD_AI]) AdvanceScript(ts, TS_THREAD_AI, (int)(gTime.dt * (float)kScriptTicksPerSecond + 0.5f));
    if (!CProtagonist__IsUnattached(this) || attachState == kRopeHeld) {
        motion = kRopeMoving;
    } else if (motion != kRopeResting && motion != kRopeSwinging) {
        if (autoSwinger) {
            motion = kRopeSwinging;
            swingStart = 1;
        } else {
            int i;
            for (i = 1; i < chain.Count(); i++) {
                Vec3f v = chain.Vel(i);
                if (LenSqXZ(v) > 0.01f) {
                    motion = kRopeMoving;
                    break;
                }
            }
            if (i >= chain.Count()) {
                if (motion == kRopeMoving) {
                    settleTime = gTime.prevTime;
                    motion = kRopeSettling;
                } else if (gTime.prevTime - settleTime > 1.0f) {
                    motion = kRopeResting;
                }
            }
        }
    }
    if (autoSwinger && motion == kRopeResting) {
        if (gWorldObj3818->ComputeLevel(chain.links[0].pos) <= 2) motion = kRopeSwinging;
    }
    if (motion == kRopeSwinging) {
        // The push changes its side when the end of the rope has nearly stopped.
        swingTime += gTime.dt;
        if (swingStart || swingTime > 1.0f) {
            Vec3f v = chain.Vel(chain.Count() - 1);
            float speedSq = LenSqXZ(v);
            if (swingStart || speedSq < 0.05f) {
                swingSide = -swingSide;
                swingTime = 0.0f;
                StopForces(chain);
                for (int i = 0; i < chain.Count(); i++) chain.SetVel(i, lbl_803D613C);
                swingStart = 0;
            }
        }
        float yaw = targetHeading;
        Vec3f push, force;
        push.Set(0.0f, 0.0f, autoSwingStrength * swingSide);
        Mtx33 turn;
        turn.SetRotY(yaw);
        force = push * turn;
        for (int i = chain.Count() / 2; i < chain.Count(); i++) chain.SetForce(i, force);
    }
    if (attachFlags & kRopeLeaveSceneReset) {
        if (attachState == kRopeWaitLeaveScene && ts->info->drawnFrame != lbl_803D6A94[0]) {
            if (attachFlags & kRopeTimedReset) {
                attachState = kRopeWaitTime;
                resetTimeLeft = resetTime;
            } else {
                CRope__ResetAttach(this);
            }
        } else if (attachState == kRopeWaitTime && ts->info->drawnFrame == lbl_803D6A94[0]) {
            attachState = kRopeWaitLeaveScene;
        }
    }
    if (forceFirstFrame || motion != kRopeResting || gWorldObj3818->ComputeLevel(chain.links[0].pos) <= 2)
        includeMask = kLayer40000000.Plus(kLayer1FBFFFFF);
    else
        includeMask = kLayerNone;
}

void CRope::Protagonist_v25(F32 dt)
{
    if (motion != kRopeResting) DynamicBoneChain__BeginStep(&chain);
}

void CRope::Protagonist_v26(F32 dt)
{
    hits.count = 0;
    if (motion != kRopeResting) {
        if (attachState == kRopeHeld) chain.SetControlPos(attachNode, *heldPosition);
        DynamicBoneChain__Integrate(&chain, dt, 0);
        CRope__UpdateBox(this);
    }
}

void CRope::Protagonist_v27(F32 dt)
{
    if (attachState == kRopeWaitTime) {
        float end = 0.0f;
        float left = resetTimeLeft - dt;
        resetTimeLeft = left;
        if (!(left > end)) CRope__ResetAttach(this);
    }
    if (motion != kRopeResting) {
        RopeChain& rope = chain;
        Colliders& shapes = hits;
        DynamicBoneChain__SatisfyConstraints(&rope, &shapes, 0);
        if (rope.nextChain) DynamicBoneChain__CollideAllWithBoxes(rope.nextChain, &shapes);
        DynamicBoneChain__ApplyResults(&rope);
    }
}

void CRope::Actor_v16()
{
    if (motion != kRopeResting) {
        CSimple::Actor_v16();
        Bone__UpdateTransform(ts->skeleton);
    }
}

void CRope::Actor_v12()
{
    if (unk_63C) DebugDraw__Box(&chain.hi, &chain.lo, 0, 0, 2);
    if (motion != kRopeResting) {
        CActor::Actor_v12();
        ts->center = obbCenter;
        ts->box.lo = chain.lo;
        ts->box.hi = chain.hi;
    }
}

// Keeps the shapes that touch the rope; the chain collides with them at the end of the step. An avatar on the rope is left out.
void CRope::Protagonist_v33(CActor* other, Contact* contact)
{
    if (!IsType(other, kClass_Protagonist)) {
        if (motion == kRopeResting) return;
    } else {
        if (((CProtagonist*)other)->Protagonist_v29(this) & lbl_8040706C) return;
    }
    motion = kRopeMoving;
    Colliders& shapes = hits;
    if (!contact) return;
    if (this == contact->a) {
        Touch* touch = contact->touches;
        if (touch) do {
            int n = shapes.count;
            if (n >= shapes.capacity) break;
            shapes.items[n] = touch->b;
            shapes.count = n + 1;
            touch = touch->next;
        } while (touch);
    } else if (this == contact->b) {
        Touch* touch = contact->touches;
        if (touch) do {
            int n = shapes.count;
            if (n >= shapes.capacity) break;
            shapes.items[n] = touch->a;
            shapes.count = n + 1;
            touch = touch->next;
        } while (touch);
    }
}

RopeCatenaryFunction::RopeCatenaryFunction()
{
    length = 0.0f;
    halfSpan = 0.0f;
    shift = 0.0f;
}

static inline float ATanh(float x)
{
    float rest = 1.0f - x * x;
    if (rest <= 0.0f) return kFloatMax;
    float root = sqrtf(rest);
    float sum = x + 1.0f;
    if (IsZero(root, sum)) return kFloatMax;
    return logf(sum / root);
}

extern "C" {
// A rope of a length between two ends with a horizontal distance and a difference in height. Returns 0 if the rope is too short
// for the height.
int RopeCatenaryFunction__Setup(RopeCatenaryFunction* self, float length, float span, float height)
{
    if (length <= Abs(height) || span < 0.0f) return 0;
    self->length = length;
    self->halfSpan = span * 0.5f;
    self->shift = ATanh(height / length);
    return 1;
}
}

int RopeCatenaryFunction::Eval(float x, F32* y)
{
    if (IsZero(x, halfSpan)) return 0;
    float half = halfSpan / x;
    float end = half + shift;
    float endLength = Sinh(end);
    float start = half - shift;
    float startLength = expf(start) - expf(-start);
    *y = x * (startLength * 0.5f + endLength) - length;
    return 1;
}

const char* CRope::GetTypeName() { return "Rope"; }

void CRope::StageEntity_v05(char* text) {}
