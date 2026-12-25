// Script natives of the flea, the frog and its tongue, the squirrel, and the bees.
#define OWNS_8000B974
#include "game/functions.h"
#include "game/actor_mgr.h"
#include "game/camera.h"
#include "game/devices.h"
#include "game/engine.h"
#include "game/floater.h"
#include "game/path.h"
#include "game/pickups.h"
#include "game/query.h"
#include "game/script.h"

// What a flea ran into when it was no actor.
struct SurfaceHit {
    S32 unk_0;
    GP(Vec3f) normal;
};

// Script variable nCodeState of Frog__WatchFlea and Frog__Grindline.
enum TongueState {
    kTongueStart = 0,
    kTongueWait = 1,        // Grindline: hangs on the target
    kTongueOut = 2,
    kTongueBack = 3,
    kTongueDone = 4
};

extern "C" {
extern F32 lbl_80406F70;        // pi / 2

void Frog__NewTongueSwoosh(S32* swoosh);
float Frog__MoveTongueEnd(const Vec3f* start, Vec3f* end, const Vec3f* target, float speed, float limit);
void Frog__SetTongueSwoosh(int swoosh, Vec3f* from, Vec3f* to);
Vec3f GetBonePos(CActor* actor, int bone) asm("CActor__GetBoneStartPos");
extern char CStageEntity__vtable[];
extern char CQuery__vtable[];
extern char lbl_80384B20[];         // vtable of CQueryXZ
int GetRopeAttachment(CRope* rope, S32* node, Vec3f* pos, S32* state) asm("CRope__GetAttachment");
}

// CQueryXZ written out for Frog__ReactToHit, which only matches when the class id is copied member by member (Id16).
struct GroundEntity {
    Id16 type;
    Flags category, includeMask, includeLacking, excludeMask, excludeLacking;
    S32 selectShape;
    GP(CActor) ignoreActor;
    GP(void) shape;
    GP(char) vtable;

    GroundEntity()
    {
        vtable = CStageEntity__vtable;
        type = *(const Id16*)kClass_68000000;
        category = kLayerNone;
        includeMask = kLayerAll;
        includeLacking = kLayerNone;
        excludeMask = kLayerNone;
        excludeLacking = kLayerNone;
        selectShape = 1;
        ignoreActor = 0;
        shape = 0;
        vtable = CQuery__vtable;
    }
};
struct GroundQueryBase : GroundEntity {
    S32 ownShape;
    SingleShapeInterface single;
    GP(IgnoreList) ignored;
    S32 ownsIgnored;
    PoolMark mark;

    void SetShape(void* s)
    {
        ownShape = 1;
        shape = s;
        single.SetShape(s);
        ((CQuery*)(void*)this)->ApplyIgnored();
    }
    GroundQueryBase()
    {
        category |= kLayer20000000;
        ignored = 0;
        ownsIgnored = 0;
        selectShape = 1;
        ignoreActor = 0;
        ownShape = 0;
        vtable = lbl_80384B20;
    }
};
struct GroundQuery : GroundQueryBase {
    RayShape ray;
    Vec3f end;

    void SetTop(float y) { ray.Start().y = y; ray.Dir().Set(0.0f, -1.0f, 0.0f); }
    void SetXZ(float x, float z) { ray.Start().x = x; ray.Start().z = z; }
    void Set(float x, float y, float z) { SetTop(y); SetXZ(x, z); }
    void Above(const Vec3f& p, float h) { Set(p.x, p.y + h, p.z); }

    GroundQuery()
    {
        selectShape = 0;
        SetShape(&ray);
        ray.Init(kRayNearest, 0.0f, lbl_80405908);
        SetTop(lbl_80405900);
        SetXZ(0.0f, 0.0f);
    }
    void Destroy(int flags) asm("CQuery__dtor");
};
SIZE_CHECK(GroundQuery, 0x9C);

static inline int HasType(const CSimple* actor, int type) { return actor->actorType == type; }
// Returns the new value like the compound operators; Negate of math/geom.h does not.
static inline Vec3f Reverse(Vec3f& v) { v = -v; return v; }
static inline const Vec3f& Angles(const CSimple* actor) { return actor->angles; }
static inline Vec3f& Pos(CActor* actor) { return actor->pos; }
static inline void SetVel(CActor* actor, const Vec3f& vel) { actor->vel = vel; }

extern "C" {
// Arguments: the actor that was hit or 0, and the hit. Pushes whether it is one of the animals below, and the pitch and yaw to
// face the surface if no actor was hit. The yaw stays on ground that is less than 30 degrees steep.
void Flea__Collided(ts_Actor* ts, int thread)
{
    CSimple* other = (CSimple*)ts_PopInt(ts, thread);
    int isAnimal = 0;
    SurfaceHit* hit = (SurfaceHit*)ts_PopInt(ts, thread);
    CSimple* self = (CSimple*)(CActor*)ts->actorInfo.actor;
    if (other && IsType(other, kClass_Simple)) {
        switch (other->actorType) {
        case ACTOR_BEAR:
        case ACTOR_BEAVER:
        case ACTOR_BOAR:
        case ACTOR_CHICKEN:
        case ACTOR_SHEEP:
        case ACTOR_SKUNK:
        case ACTOR_SQUIRREL:
            isAnimal = 1;
        }
    }
    float pitch = Angles(self).x;
    float yaw = Angles(self).y;
    if (!other) {
        Vec3f dir = *hit->normal;
        Reverse(dir);
        pitch = Atan2(-Y(dir), LenXZ(dir));
        yaw = Atan2(X(dir), Z(dir));
        if (Y(dir) < sinf(Rad(-60.0f))) yaw = Angles(self).y;
    }
    ts_PushInt(ts, thread, isAnimal);
    ts_PushFloat(ts, thread, pitch);
    ts_PushFloat(ts, thread, yaw);
}

// Pushes the PickupKind of the actor, 0 if it is no pickup.
void Flea__GetCollisionPickupType(ts_Actor* ts, int thread)
{
    CPickup* pickup = (CPickup*)ts_PopInt(ts, thread);
    int kind = PICKUP_NONE;
    if (pickup && IsType(pickup, kClass_Pickup)) kind = pickup->kind;
    ts_PushInt(ts, thread, kind);
}

// Creates the swoosh that is drawn as the tongue of the frog, its id goes into a variable of the AI script.
void Frog__CreateTongue(CActor* frog)
{
    S32 swoosh = ts_GetVarInt(frog->ts, TS_THREAD_AI, "TongueSwooshHandle");
    Frog__NewTongueSwoosh(&swoosh);
    ts_SetVarInt(frog->ts, TS_THREAD_AI, "TongueSwooshHandle", swoosh);
}

// A dark red ribbon with two points. It lasts 5 seconds and is seen up to 100 units away.
void Frog__NewTongueSwoosh(S32* swoosh)
{
    Color color = { 0x80, 0x20, 0x20, 0xFF };
    *swoosh = SwooshStreak__CreateManual(2, &color, 0, 1.0f, 5.0f, 100.0f);
}

// Moves the end of the tongue on the line from start to target; its length grows by speed units per second. limit is the
// greatest length, or the smallest one when the speed is negative. Returns the length.
float Frog__MoveTongueEnd(const Vec3f* start, Vec3f* end, const Vec3f* target, float speed, float limit)
{
    float length;
    {
        Vec3f d = *end - *start;
        length = speed * gTime.dt + d.Length();
    }
    if (speed >= 0.0f) length = Min(length, limit);
    else length = Max(length, limit);
    Vec3f d = *target - *start;
    d.Normalize();
    d *= length;
    *end = *start + d;
    return length;
}

void Frog__DrawTongue(CActor* frog, Vec3f* from, Vec3f* to)
{
    Frog__SetTongueSwoosh(ts_GetVarInt(frog->ts, TS_THREAD_AI, "TongueSwooshHandle"), from, to);
}

// Draws the swoosh as a ribbon between two points, 0.04 wide and turned to the camera.
void Frog__SetTongueSwoosh(int swoosh, Vec3f* from, Vec3f* to)
{
    if (!swoosh) return;
    SwooshStreak__Start(swoosh);
    Vec3f along = *from - *to;
    Vec3f toCamera = ((Scene*)SceneMgr__FindSceneByType(kSceneScreen))->pos - *from;
    Vec3f side = Cross(along, toCamera);
    side.Normalize();
    side *= 0.02f;
    Vec3f a, b;
    a = *from + side;
    b = *from - side;
    SwooshStreak__SetPoint(swoosh, 0, &a, &b);
    a = *to + side;
    b = *to - side;
    SwooshStreak__SetPoint(swoosh, 1, &a, &b);
}

// One frame of a frog that catches something with its tongue. The tongue shoots out at 50 units per second when the target is not
// more than 4 units away, and comes back at 25. The state is in nCodeState, the end of the tongue in fTargetX, Y and Z.
// Argument: the target, or 0. Pushes a number that grows from 0 to 2 with the distance, from 15 to 50 units, and whether the
// target is closer than 15 units while the script flag 0x800000 is off.
void Frog__WatchFlea(ts_Actor* ts, int thread)
{
    CSimple* target = (CSimple*)ts_PopInt(ts, thread);
    CActor* self = ts->actorInfo.actor;
    const Vec3f* targetPos = 0;       // never read
    if (target) targetPos = &target->Pos();
    int state = ts_GetVarInt(ts, thread, "nCodeState");
    int oldState = state;
    float distance = 3.39e38f;
    U8 tongue = 0xFF;
    if (target) {
        CActor__GetBoneMatrix(self, "tongue", &tongue);
        Vec3f d = target->Pos() - GetBonePos(self, tongue);
        distance = d.Length();
    }
    Vec3f end;
    Vec3f start;
    float approach = 0.0f;
    int inReach = 0;
    int save = 0;
    int draw = 0;
    if (state == kTongueOut || state == kTongueBack) {
        end.x = ScriptGetVariableFloat((char*)ts, thread, "fTargetX");
        end.y = ScriptGetVariableFloat((char*)ts, thread, "fTargetY");
        end.z = ScriptGetVariableFloat((char*)ts, thread, "fTargetZ");
        if (tongue == 0xFF) CActor__GetBoneMatrix(self, "tongue", &tongue);
        start = GetBonePos(self, tongue);
    }
    switch (state) {
    case kTongueStart:
        state = kTongueWait;
    case kTongueWait:
        // Bees and stink are always near enough.
        if (target && (HasType(target, ACTOR_BEES) || HasType(target, ACTOR_BEEHIVE) || HasType(target, ACTOR_STINK)))
            distance = Min(distance, 4.0f);
        if (distance < 50.0) {
            if (distance <= 4.0f) {
                self->sounds->PlaySoundNoOffset("tongue_whip");
                state = kTongueOut;
                if (target->actorType == ACTOR_FLEA) CEventDispatcher__Send((char*)&gEvents, 0x80155, 0, self, 0);
                start = GetBonePos(self, tongue);
                Vec3f d = target->Pos() - end;    // end is not set yet, the direction is arbitrary
                d.Normalize();
                d *= 0.1f;
                end = start + d;
                save = 1;
                Frog__CreateTongue(self);
                if (!(self->ts->scriptFlags & 0x800000)) inReach = 1;
            } else if (distance < 15.0f) {
                if (!(self->ts->scriptFlags & 0x800000)) inReach = 1;
            } else {
                approach = (distance - 15.0f) * 2.0f / 35.0f;
                approach = Max(approach, 0.0f);
            }
        } else {
            state = kTongueDone;
        }
        break;
    case kTongueOut: {
        Vec3f* from = &start;
        Vec3f* tip = &end;
        const Vec3f* to = target ? &target->Pos() : tip;
        float length = Frog__MoveTongueEnd(from, tip, to, 50.0f, Min(distance, 4.0f));
        save = 1;
        draw = 1;
        if (length >= distance) {
            if (target->actorType == ACTOR_FLEA) CEventDispatcher__Send((char*)&gEvents, 0x100BD, 0, self, 0);
            else CEventDispatcher__Send((char*)&gEvents, EVENT_TO_ACTORS | EVENT_STOP, 0, self, (EventHandler*)target);
            state = kTongueBack;
        } else if (length >= 4.0) {
            state = kTongueBack;
        }
        break;
    }
    case kTongueBack:
        save = 1;
        {
            float length = Frog__MoveTongueEnd(&start, &end, &end, -25.0f, 0.1f);
            draw = 1;
            if (length <= 0.1f) {
                self->sounds->PlaySoundNoOffset("frog_gulp");
                state = kTongueDone;
            }
        }
        break;
    default:
        state = kTongueDone;
    }
    if (draw) Frog__DrawTongue(self, &start, &end);
    if (state != oldState) ts_SetVarInt(ts, thread, "nCodeState", state);
    if (save) {
        ts_SetVarFloat(ts, thread, "fTargetX", end.x);
        ts_SetVarFloat(ts, thread, "fTargetY", end.y);
        ts_SetVarFloat(ts, thread, "fTargetZ", end.z);
    }
    if (state == kTongueDone) inReach = 0;
    ts_PushFloat(ts, thread, approach);
    ts_PushInt(ts, thread, inReach);
}

// One frame of a frog that holds on to targetPos with its tongue, until the actor of the argument is more than 5 units away.
// The script variables are those of Frog__WatchFlea. Pushes 0.1 while the actor is near, else 0.
void Frog__Grindline(ts_Actor* ts, int thread)
{
    CActor* other = (CActor*)ts_PopInt(ts, thread);
    int save = 0;
    CSimple* self = (CSimple*)(CActor*)ts->actorInfo.actor;
    int state = ts_GetVarInt(ts, thread, "nCodeState");
    int draw = 0;
    U8 tongue = 0xFF;
    int oldState = state;
    float result = 0.0f;
    Vec3f end;
    Vec3f start;
    if (self->hasTarget) {
        Vec3f* tip = &end;
        end.x = ScriptGetVariableFloat((char*)ts, thread, "fTargetX");
        tip->y = ScriptGetVariableFloat((char*)ts, thread, "fTargetY");
        tip->z = ScriptGetVariableFloat((char*)ts, thread, "fTargetZ");
        CActor__GetBoneMatrix(self, "tongue", &tongue);
        start = GetBonePos(self, tongue);
        Vec3f d = end - start;
        d.Length();         // not used
    }
    switch (state) {
    case kTongueStart:
        if (!self->hasTarget) {
            state = kTongueWait;
        } else {
            self->sounds->PlaySoundNoOffset("tongue_whip");
            state = kTongueOut;
            Frog__CreateTongue(self);
        }
        break;
    case kTongueWait: {
        Vec3f d = self->pos - other->pos;
        if (LenSq(d) > 25.0f) {
            if (self->hasTarget) state = kTongueBack;
            else state = kTongueDone;
        } else {
            result = 0.1f;
        }
        if (self->hasTarget) draw = 1;
        break;
    }
    case kTongueOut: {
        Vec3f* target = &self->targetPos;
        save = 1;
        draw = 1;
        Vec3f d = *target - start;
        float distance = d.Length();
        if (Frog__MoveTongueEnd(&start, &end, target, 50.0f, distance) >= distance) state = kTongueWait;
        break;
    }
    case kTongueBack:
        save = 1;
        {
            float length = Frog__MoveTongueEnd(&start, &end, &end, -50.0f, 0.1f);
            draw = 1;
            if (length <= 0.1f) state = kTongueDone;
        }
        break;
    default:
        state = kTongueDone;
    }
    if (draw) Frog__DrawTongue(self, &start, &end);
    if (state != oldState) ts_SetVarInt(ts, thread, "nCodeState", state);
    if (save) {
        Vec3f* tip = &end;
        ts_SetVarFloat(ts, thread, "fTargetX", end.x);
        ts_SetVarFloat(ts, thread, "fTargetY", tip->y);
        ts_SetVarFloat(ts, thread, "fTargetZ", tip->z);
    }
    ts_PushFloat(ts, thread, result);
}

// Hops away from the actor that hit it. Arguments: that actor, x and z of the middle of the frog's circle, the square of the
// radius. The hop is shortened so that it ends inside the circle. A frog with a target turns to it in the air.
void Frog__ReactToHit(ts_Actor* ts, int thread)
{
    CActor* other = (CActor*)ts_PopInt(ts, thread);
    Vec3f middle;
    middle.x = ts_PopFloat(ts, thread);
    Vec3f& m = middle;
    m.y = 3.39e38f;
    m.z = ts_PopFloat(ts, thread);
    float radius = sqrtf(ts_PopFloat(ts, thread));
    CMover* self = (CMover*)(CActor*)ts->actorInfo.actor;
    Vec3f vel = self->Pos() - other->Pos();
    SetY(vel, 0.0f);
    vel.Normalize();
    vel *= 0.5f;
    SetY(vel, 5.0f);

    gCollision->pool.Rewind();
    GroundQuery ground;
    ground.includeMask = kLayerC0000000.Plus(kLayer10000000);
    ground.Above(self->Pos(), 0.25f);
    float t;
    if (!gCollision->Find((CStageEntity*)(void*)&ground) || (t = MathUtil__BallisticTimeToHeight(Y(self->Pos()), ground.end.y, vel.y, self->gravity)) == 0.0f) {
        ground.Destroy(2);
        return;
    }
    Vec3f landing = self->Pos() + vel * t;
    float distance = LenXZ(landing - middle);
    if (distance > radius) {
        float oldDistance = LenXZ(self->Pos() - middle);
        float part = 0.0f;
        if (distance - oldDistance != 0.0f) {
            part = (radius - oldDistance) / (distance - oldDistance);
            part = Max(part, 0.0f);
        }
        landing = self->Pos() + (landing - self->Pos()) * part;
        vel.x = (landing.x - self->Pos().x) / t;
        vel.z = (landing.z - self->Pos().z) / t;
    }
    SetVel(self, vel);
    if (self->hasTarget)
        CSimple__RotateToYAngle(self, Atan2(self->targetPos.x - self->Pos().x, self->targetPos.z - self->Pos().z), t, 0.0f);
    ground.Destroy(2);
}

// One frame of a run on a circle, 3.2 units per second, away from an actor. Arguments: the actor, x and z of the middle, the
// square of the radius. Pushes whether it is more than 150 degrees away from the actor.
void Frog__RunAlongCircle(ts_Actor* ts, int thread)
{
    CActor* other = (CActor*)ts_PopInt(ts, thread);
    Vec3f middle;
    middle.x = ts_PopFloat(ts, thread);
    Vec3f& m = middle;
    m.y = 3.39e38f;
    m.z = ts_PopFloat(ts, thread);
    float radius = sqrtf(ts_PopFloat(ts, thread));
    CActor* self = ts->actorInfo.actor;
    Vec3f d = Pos(self) - middle;
    float r = LenXZ(d);
    // Back onto the circle, by 1 unit per second.
    if (r < radius) {
        r += gTime.dt;
        r = Min(r, radius);
    } else {
        r -= gTime.dt;
        r = Max(r, radius);
    }
    float step = gTime.dt * lbl_80406F6C * (3.2f / (lbl_80406F68 * 2.0f * radius));
    float otherAngle = Atan2(Pos(other).x - middle.x, Pos(other).z - Z(middle));
    float angle = Atan2(Pos(self).x - middle.x, Pos(self).z - Z(middle));
    float yaw;
    if (WrapPi(angle - otherAngle) < 0.0f) {
        angle = WrapPi(angle - step);
        yaw = angle - lbl_80406F70;
    } else {
        angle = WrapPi(angle + step);
        yaw = angle + lbl_80406F70;
    }
    Pos(self).x = X(middle) + r * sinf(angle);
    Pos(self).z = Z(middle) + r * cosf(angle);
    CSimple__SetAngleY(self, yaw);
    int far = 0;
    if (Abs(WrapPi(angle - otherAngle)) > Rad(150.0f)) far = 1;
    ts_PushInt(ts, thread, far);
}

// In mode 1, sends the squirrel to the ground below the point of its path that is 10 units past pCurrentNode, sinking 3
// units per second. Without a path it goes along +x. Pushes 0, 0.
void Squirrel__CalculateTarget(ts_Actor* ts, int thread)
{
    int mode = ts_PopInt(ts, thread);
    CFloater* self = (CFloater*)(CActor*)ts->actorInfo.actor;
    float x = 0.0f;
    float z = 0.0f;
    if (mode == 1) {
        CActor* node = (CActor*)ts_GetVarInt(ts, thread, "pCurrentNode");
        Path* path = self->path;
        if (!path) {
            Vec3f vel(4.0f, -3.0f, 0.0f);
            self->vel = vel;
            CSimple__SetAngleY(self, Yaw(vel));
        } else {
            float distance = path->GetNearestDistance(node->pos);
            if (self->ts->scriptFlags & 0x20) distance -= 10.0f;    // goes back along the path
            else distance += 10.0f;
            Vec3f target = path->EvaluateAtDistance(distance);
            gCollision->pool.Rewind();
            CQueryXZ ground;
            ground.includeMask = kLayerC0000000;
            ground.Above(target, 0.25f);
            if (gCollision->Find(&ground)) SetY(target, ground.end.y);
            Vec3f vel = target - self->CActor::pos;
            vel.Normalize();
            if (vel.y >= 0.0f) vel.y = -3.0f;
            else vel *= -3.0f / vel.y;
            SetVel(self, vel);
            CSimple__SetAngleY(self, Yaw(vel));
        }
    }
    ts_PushFloat(ts, thread, x);
    ts_PushFloat(ts, thread, z);
}

// Pushes the rope that is attached within 0.1 units of the actor, or of the script's own actor if the argument is 0; 0 if
// there is none. With an argument the end of the rope is then moved to the script's own actor.
void VineAttach__CheckForAttachedRope(ts_Actor* ts, int thread)
{
    CActor* other = (CActor*)ts_PopInt(ts, thread);
    CActor* self = ts->actorInfo.actor;
    Vec3f pos = self->pos;
    if (other) pos = other->pos;
    CRope* found = 0;
    for (ActorListNode* n = gActorMgr->all.head; n; n = gActorMgr->all.Next(n)) {
        CRope* rope = (CRope*)(CActor*)n->actor;
        if (IsType(rope, kClass_Rope)) {
            S32 node, state;
            Vec3f end;
            if (GetRopeAttachment(rope, &node, &end, &state)) {
                Vec3f d = end - pos;
                if (LenSq(d) < 0.1f * 0.1f) {
                    if (other) CRope__AttachTo(rope, &self->pos);
                    found = rope;
                    break;
                }
            }
        }
    }
    ts_PushInt(ts, thread, (int)found);
}

// Finds the nearest object that breaks when an acorn hits it, up to 30 units away and at most 10 degrees beside the direction
// of the squirrel. Pushes 1 and its position, or four zeros.
void Squirrel__SpecialAcornSprayTarget(ts_Actor* ts, int thread)
{
    CSimple* self = (CSimple*)(CActor*)ts->actorInfo.actor;
    float nearest = 3.39e38f;
    CExploder* found = 0;
    ActorListNode* n = gActorMgr->protagonists.head;
    while (n) {
        CExploder* object = (CExploder*)(CActor*)n->actor;
        n = gActorMgr->protagonists.Next(n);
        if (!IsType(object, kClass_Exploder)) continue;
        if (!object->acornBreaks) continue;
        Vec3f d = self->Pos() - object->Pos();
        float distSq = LenSq(d);
        if (distSq > 900.0f || distSq > nearest) continue;
        float yaw = Atan2(object->Pos().x - self->Pos().x, object->Pos().z - self->Pos().z);
        float beside = WrapPi(Angles(self).y - yaw);
        if (Abs(beside) < Rad(10.0f)) {
            found = object;
            nearest = distSq;
        }
    }
    if (found) {
        ts_PushInt(ts, thread, 1);
        Vec3f* pos = &found->CActor::pos;
        ts_PushFloat(ts, thread, pos->x);
        ts_PushFloat(ts, thread, pos->y);
        ts_PushFloat(ts, thread, pos->z);
    } else {
        ts_PushInt(ts, thread, 0);
        ts_PushFloat(ts, thread, 0.0f);
        ts_PushFloat(ts, thread, 0.0f);
        ts_PushFloat(ts, thread, 0.0f);
    }
}

// Makes the bees fly to the head of the actor they follow. Pushes that point.
void Bees__AdjustNavigateTarget(ts_Actor* ts, int thread)
{
    CSimple* target = (CSimple*)ts_PopInt(ts, thread);
    CMover* self = (CMover*)(CActor*)ts->actorInfo.actor;
    Vec3f offset(0.0f, 0.0f, 0.0f);
    if (IsType(target, kClass_Avatar)) {
        offset.Set(0.0f, 1.2f, 0.0f);
    } else if (IsType(target, kClass_Simple)) {
        switch (target->actorType) {
        case ACTOR_FROG: offset.Set(0.0f, 2.0f, 1.0f); break;
        case ACTOR_GATOR: offset.Set(0.0f, 1.5f, 0.0f); break;
        case ACTOR_BOAR: offset.Set(0.0f, 1.0f, 0.0f); break;
        case ACTOR_BEAR: offset.Set(0.0f, 1.5f, 1.0f); break;
        case ACTOR_BEAVER: offset.Set(0.0f, 1.0f, 0.0f); break;
        case ACTOR_SQUIRREL: offset.Set(0.0f, 0.5f, 0.0f); break;
        case ACTOR_SKUNK: offset.Set(0.0f, 0.5f, 1.0f); break;
        case ACTOR_TIKIMENGRUNT: offset.Set(-0.4f, 0.75f, -0.4f); break;
        case ACTOR_TIKIMENWARRIOR: offset.Set(-0.4f, 2.0f, -0.4f); break;
        case ACTOR_TIKIMENSHAMAN: offset.Set(-0.4f, 1.3f, -0.4f); break;
        case ACTOR_NIGHTMARESTALKER: offset.Set(-0.4f, 2.0f, -0.4f); break;
        case ACTOR_NIGHTMAREANGLER: offset.Set(-0.4f, 1.6f, -0.4f); break;
        case ACTOR_NIGHTMAREIMP: offset.Set(-0.4f, 0.75f, -0.4f); break;
        case ACTOR_NIGHTMAREPUFFER: offset.Set(-0.4f, 0.2f, -0.4f); break;
        case ACTOR_NIGHTMARESPAWNER: offset.Set(-0.4f, 0.8f, -0.4f); break;
        case ACTOR_NIGHTMAREOCTOPUS: offset.Set(-0.4f, 0.8f, -0.4f); break;
        case ACTOR_NIGHTMARESPIDER: offset.Set(-0.4f, 1.6f, -0.4f); break;
        case ACTOR_NIGHTMARESPIDERANG: offset.Set(-0.4f, 1.6f, -0.4f); break;
        }
    }
    self->navigator->targetAdjust = offset;
    Vec3f point = target->pos + offset * target->rot;
    ts_PushFloat(ts, thread, point.x);
    ts_PushFloat(ts, thread, point.y);
    ts_PushFloat(ts, thread, point.z);
}
}
