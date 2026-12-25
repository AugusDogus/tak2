// BanjoCamera: turns around its target, keeps out of walls and looks at a point ahead of the target.
#define OWNS_802101E8
#include "game/functions.h"
#include "game/actor.h"
#include "game/camera.h"
#include "game/engine.h"
#include "game/query.h"
#include "game/variables.h"

extern "C" {
extern F32 lbl_803A9390[];              // 1: how far in front of the eye the feelers start
extern Vec3f lbl_803D6148;              // y axis

// The query of BanjoCamera__IsLevelBetween is a static local there.
extern CQueryLine sBetweenQuery asm("lbl_803D5610");
extern S32 sBetweenQueryReady asm("lbl_80405FB0");

void BanjoCamera__InitFeelers(Vec3f* feelers);
Vec3f BanjoCamera__ComputeLook(BanjoCamera* self, const Vec3f* move);
Vec3f BanjoCamera__ComputeEye(BanjoCamera* self, const Vec3f* eye, const Vec3f* at);
void Mtx44__LookAt(const Vec3f* eye, const Vec3f* at, const Vec3f* worldUp, Mtx44* out);
}

inline void* operator new(unsigned, void* p) { return p; }

static inline int IsInfOrNan(float f) { return (*(unsigned*)&f & 0x7f800000) == 0x7f800000; }

// ---- Tests against the level ----

// Destroys the query of BanjoCamera__IsLevelBetween at exit.
extern "C" void BanjoCamera__DestroyBetweenQuery() { sBetweenQuery.~CQueryLine(); }

// 1 if the level has something between the two points.
extern "C" int BanjoCamera__IsLevelBetween(const Vec3f* a, const Vec3f* b)
{
    gCollision->pool.Rewind();
    if (!sBetweenQueryReady) {
        new (&sBetweenQuery) CQueryLine;
        sBetweenQueryReady = 1;
        atexit((void*)BanjoCamera__DestroyBetweenQuery);
    }
    CQueryLine& q = sBetweenQuery;
    q.includeMask = kLayerC0000000;
    q.ray.SetSegment(*a, *b);
    q.ray.SetMode(kRayAny);
    return gCollision->Find(&q) != 0;
}

// Sets the directions of the wall test. Only the first eight are used; the last four repeat some of them.
extern "C" void BanjoCamera__InitFeelers(Vec3f* feelers)
{
    feelers[0].Set(0.0f, 1.0f, 0.0f);
    feelers[1].Set(0.0f, -1.0f, 0.0f);
    feelers[2].Set(1.0f, 0.0f, 0.0f);
    feelers[3].Set(-1.0f, 0.0f, 0.0f);
    feelers[4].Set(1.0f, 1.0f, 1.0f);
    feelers[5].Set(-1.0f, 1.0f, 1.0f);
    feelers[6].Set(1.0f, -1.0f, 1.0f);
    feelers[7].Set(-1.0f, -1.0f, 1.0f);
    feelers[8].Set(0.0f, 1.0f, 0.0f);
    feelers[9].Set(-1.0f, 0.0f, 0.0f);
    feelers[10].Set(0.0f, -1.0f, 0.0f);
    feelers[11].Set(-1.0f, 0.0f, 0.0f);
    for (int i = 0; i < 12; i++) {
        NormFast(feelers[i]);
        feelers[i] *= 1.0f;
    }
}

// CQueryLine with the vtable pointers as plain members, and with a class id that is copied member by member. The two functions
// that move the eye need it: the classes of game/query.h give other registers there.
extern "C" {
extern char CStageEntity__vtable[], CQuery__vtable[], lbl_80384B70[], lbl_80344E68[], lbl_80344E50[];
}
struct LineQueryEntity {
    Id16 type;
    Flags category, includeMask, includeLacking, excludeMask, excludeLacking;
    S32 selectShape;
    GP(CActor) ignoreActor;
    GP(void) shape;
    GP(char) vtable;

    LineQueryEntity(const Id16& id)
    {
        vtable = CStageEntity__vtable;
        type = id;
        category = kLayerNone;
        includeMask = kLayerAll;
        includeLacking = kLayerNone;
        excludeMask = kLayerNone;
        excludeLacking = kLayerNone;
        selectShape = 1;
        ignoreActor = 0;
        shape = 0;
    }
};
struct LineQueryShape {
    GP(char) vtable;
    GP(RayShape) shape;

    LineQueryShape() { vtable = lbl_80344E68; shape = 0; }
    void SetShape(RayShape* s) { shape = s; }
};
struct LineQueryHead : LineQueryEntity {
    LineQueryHead(const Id16& id) : LineQueryEntity(id) { vtable = CQuery__vtable; }
};
struct LineQueryBase : LineQueryHead {
    S32 ownShape;
    LineQueryShape single;
    GP(IgnoreList) ignored;
    S32 ownsIgnored;
    PoolMark mark;

    LineQueryBase(const Id16& id) : LineQueryHead(id)
    {
        category |= kLayer20000000;
        ignored = 0;
        ownsIgnored = 0;
        selectShape = 1;
        ignoreActor = 0;
        ownShape = 0;
    }
    void ApplyIgnored()
    {
        if (ignored == 0) {
            selectShape = 0;
            ignoreActor = 0;
            return;
        }
        int n = ignored->count;
        if (n > 1) {
            selectShape = 1;
        } else {
            selectShape = 0;
            if (n == 1) ignoreActor = ignored->data[0];
            else ignoreActor = 0;
        }
    }
};
struct LineQueryTable : LineQueryBase {
    LineQueryTable(const Id16& id) : LineQueryBase(id) { vtable = lbl_80384B70; }
};
struct LineQuery : LineQueryTable {
    RayShape ray;

    LineQuery(const Id16& id = *(const Id16*)kClass_64000000) : LineQueryTable(id)
    {
        selectShape = 0;
        ownShape = 1;
        shape = &ray;
        single.SetShape(&ray);
        ApplyIgnored();
    }
    LineQuery* Self() { return this; }      // the destructor call needs it for the right registers
    ~LineQuery() { CastQuery__dtor_a(Self(), 2); }
};
SIZE_CHECK(LineQuery, 0x90);

extern "C" void CastLine(CCollisionMgr* self, PooledListChunk* out, MarkPool* p, LineQuery* query) asm("CCollisionMgr__Cast");

// PooledListChunk whose constructor sets the pool before the vtable, for BanjoCamera__ComputeWallPush.
struct LineQueryResult {
    GP(MarkPool) pool;
    S32 prev, self, end;
    GP(char) vtable;
    GP(Contact) items;

    void* operator new(unsigned n) { return ::operator new(n); }
    void* operator new(unsigned n, MarkPool* p) throw() { return p->Alloc(n); }
    LineQueryResult(MarkPool* p) { pool = p; vtable = lbl_80344E50; items = 0; }
    static PooledListChunk* NewResult(MarkPool* p)
    {
        if (p) return (PooledListChunk*)new (p) LineQueryResult(p);
        return (PooledListChunk*)new LineQueryResult(p);
    }
};
SIZE_CHECK(LineQueryResult, 0x18);

// CCollisionMgr::Find for a LineQuery. Maker is the class whose NewResult makes the result: CCollisionMgr or LineQueryResult.
template <class Maker> inline PooledListChunk* FindLine(CCollisionMgr* collision, LineQuery* query, Maker*)
{
    MarkPool* p = &collision->pool;
    PooledListChunk* n = Maker::NewResult(p);
    if (!n) return 0;
    CastLine(collision, n, p, query);
    if (!n->items) {
        PoolDelete(n);
        n = 0;
    }
    return n;
}

// Push away from the walls around the eye. Casts the first eight feelers, turned into the frame of the view, from a point in
// front of the eye and returns half the sum of the hit points (in world space, not relative to the eye).
extern "C" Vec3f BanjoCamera__ComputeWallPush(const Vec3f* feelers, const Vec3f* eye, const Vec3f* at)
{
    Vec3f d(*eye - *at);
    NormFast(d);
    Mtx33 rot;
    Matrix3__FromUnitDirection(&rot, &d, 2, 1, 1);
    Vec3f from = -d * lbl_803A9390[0] + *eye;
    Vec3f sum(0.0f, 0.0f, 0.0f);
    Vec3f p;                            // keeps its value when the hit is of another kind
    gCollision->pool.Rewind();
    LineQuery q;
    RayShape& ray = q.ray;
    ray.SetMode(kRayNearest);
    q.includeMask = kLayerC0000000;
    q.ray.Start() = from;
    for (int i = 0; i < 8; i++) {
        q.ray.Dir() = feelers[i] * rot;
        if (FindLine(gCollision, &q, (LineQueryResult*)0)) {
            GetHitPos(ray, p);
            sum += p;
        }
    }
    sum *= 0.5f;
    return sum;
}

// ---- Start and settings ----

static inline void SetLine(RayShape& ray, const Vec3f& a, const Vec3f& b)
{
    ray.Start() = a;
    ray.Dir() = b - a;
}

BanjoCamera::BanjoCamera()
{
    target = 0;
    height = lbl_80405714;
    radius = lbl_80405710;
    spin = 0.0f;
    decay = 1.0f;
    unk_024 = 2.0f;
    follow = 0.5f;
    side = 0;
    easeLeft = 0.0f;
    fixed = 0;
    heightLocked = 0;
    eye.Set(0.0f, 0.0f, -radius);
    lastFocus.Set(0.0f, 0.0f, 0.0f);
}

// Sets the target and starts beside it. Callers also pass a distance and a height, which are not used.
extern "C" void BanjoCamera__SetTarget(BanjoCamera* self, CActor* target, float, float)
{
    self->target = target;
    self->BanjoCamera_v05(0);
    BanjoCamera__InitFeelers(self->feelers);
}

// When a wall is between the target and the side it starts on, the camera tries the next side: 1, 2, 4, 3.
void BanjoCamera::BanjoCamera_v05(Vec3f* start)
{
    lastFocus = *target->Actor_v10();
    height = lbl_80405714;
    radius = lbl_80405710;
    fixed = 0;
    spin = 0.0f;
    look = target->rot.Row(2);
    look *= lbl_80405720;
    look += *target->Actor_v10();
    SetY(look, Y(look) + lbl_80405724);
    if (!start) {
        const Mtx33& rot = target->rot;
        Vec3f v;
        switch (side) {
        case 2:
            v = rot.Row(2);
            break;
        case 3:
            v = rot.Row(0);
            v *= -1.0f;
            break;
        case 4:
            v = rot.Row(0);
            break;
        case 1:
        default:
            v = rot.Row(2);
            v *= -1.0f;
            break;
        }
        v *= lbl_80405710;
        AddY(v, lbl_80405714);
        eye = *target->Actor_v10() + v;
        gCollision->pool.Rewind();
        CQueryLine q;
        RayShape& ray = q.ray;
        ray.SetMode(kRayAny);
        q.includeMask = kLayerC0000000;
        SetLine(q.ray, target->pos, eye);
        if (gCollision->Find(&q)) {
            switch (side) {
            case 1:
            default:
                SetSide(2);
                break;
            case 2:
                SetSide(4);
                break;
            case 4:
                SetSide(3);
                break;
            case 3:
                break;
            }
        }
    } else {
        eye = *start;
    }
}

// Sets the distance, for all banjo cameras; returns the old one.
extern "C" float BanjoCamera__SetDistance(BanjoCamera*, float distance)
{
    float old = lbl_80405710;
    lbl_80405710 = distance;
    return old;
}

// Sets how far ahead of the target the cameras look; returns the old value.
extern "C" float BanjoCamera__SetLeadDistance(BanjoCamera*, float distance)
{
    float old = lbl_80405720;
    lbl_80405720 = distance;
    return old;
}

// Sets the height within MinHeight and MaxHeight unless it is locked; returns the old one.
extern "C" float BanjoCamera__SetHeight(BanjoCamera* self, float height)
{
    if (self->heightLocked) return self->height;
    if (height > lbl_8040571C) height = lbl_8040571C;
    if (height < lbl_80405718) height = lbl_80405718;
    float old = self->height;
    self->height = height;
    return old;
}

// Sets the share of the target's movement that the eye takes over; returns the old one.
extern "C" float BanjoCamera__SetFollow(BanjoCamera* self, float follow)
{
    float old = self->follow;
    self->follow = follow;
    return old;
}

// Loads the settings from a file and starts with the height and the distance in it.
extern "C" void BanjoCamera__LoadSettings(BanjoCamera* self, char* file)
{
    char* section = "PlatCam";
    CmdCon__RemoveContext(gConsole, section);
    CmdCon__SetContextScriptPath(gConsole, section, file);
    CConsole__BindFloat(1.0f, gConsole, section, "Distance", &lbl_80405710, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "Height", &lbl_80405714, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "MinHeight", &lbl_80405718, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "MaxHeight", &lbl_8040571C, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "LeadDistance", &lbl_80405720, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "LeadHeight", &lbl_80405724, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "LeadGain", &lbl_80405728, 0, 0, -1, 0);
    CConsole__ExecFile(gConsole, file);
    CmdCon__RemoveContext(gConsole, section);
    CmdCon__RemoveContext(gConsole, section);
    self->height = lbl_80405714;
    self->radius = lbl_80405710;
}

// Turns the camera around the target. The spin is the angle still to turn, in radians; decay is the share of it that is
// turned per second.
extern "C" void BanjoCamera__SetSpin(BanjoCamera* self, float spin, float decay)
{
    self->spin = spin;
    self->decay = decay;
}

// ---- Update ----

// Starts again when a side was set, or when the eye is more than 1.5 times the largest distance away. During an ease, eye and
// look point move from easeEye and easeLook to their places in easeLeft seconds. The view is built from viewEye, not from the
// eye computed here.
void BanjoCamera::ComputeMatrix(Mtx44* out)
{
    if (fixed) {
        Mtx44__LookAt(&viewEye, &look, &lbl_803D6148, out);
        return;
    }
    float dt = gTime.dt;
    if (side > 0) {
        BanjoCamera_v05(0);
        side = 0;
    }
    Vec3f move, at;
    move = *target->Actor_v10() - lastFocus;
    at = BanjoCamera__ComputeLook(this, &move);
    eye = BanjoCamera__ComputeEye(this, &eye, &at);
    float dist = (eye - target->pos).Length();
    if (dist > sqrtf(lbl_80405710 * lbl_80405710 + lbl_8040571C * lbl_8040571C) * 1.5f) BanjoCamera_v05(0);
    if (easeLeft > 0.0f) {
        float k = dt / easeLeft;
        if (k > 1.0f) k = 1.0f;
        Vec3f a = viewEye;
        a -= easeEye;
        a *= k;
        a += easeEye;
        Vec3f b = at;
        b -= easeLook;
        b *= k;
        b += easeLook;
        Mtx44__LookAt(&a, &b, &lbl_803D6148, out);
        easeLeft -= dt;
        easeEye = a;
        easeLook = b;
    } else {
        Mtx44__LookAt(&viewEye, &at, &lbl_803D6148, out);
    }
    lastFocus = *target->Actor_v10();
    look = at;
}

// Next look point: goes to a point ahead of and above the target, on top of the target's own movement. The point is lower
// the more the target faces the camera. The height is eased on its own.
extern "C" Vec3f BanjoCamera__ComputeLook(BanjoCamera* self, const Vec3f* move)
{
    Vec3f pos = *self->target->Actor_v10();
    Vec3f ahead;
    ahead = self->target->rot.Fwd();
    ahead *= lbl_80405720;
    Vec3f goal = pos + ahead;
    float dot = 1.0f;
    if (lbl_80405720 != 0.0f) {
        Vec3f a;
        a = pos - self->eye;
        SetY(a, 0.0f);
        NormFast(a);
        Vec3f b;
        b = goal - pos;
        SetY(b, 0.0f);
        b.Normalize();
        dot = Dot(a, b);
    }
    goal.y += lbl_80405724 * dot;
    Vec3f d = goal - self->look;
    float len = d.Length();
    float step = lbl_80405728 * len * gTime.dt;
    float y = goal.y;
    if (len > 0.0f) {
        NormFast(d);
        d *= step;
    }
    goal = self->look + d + *move;
    goal.y = Y(self->look);
    goal.y += (y - Y(self->look)) * gTime.dt * 3.0f;
    return goal;
}

// Next eye point: takes over a share of the target's movement, turns around `at` unless a wall is beside it and eases to the
// wanted height, as long as there is a metre of room above or below. A wall within a metre behind the eye moves it in; one
// within a metre in front of it moves it out and starts a turn of pi / 4 away from it.
extern "C" Vec3f BanjoCamera__ComputeEye(BanjoCamera* self, const Vec3f* eye, const Vec3f* at)
{
    Vec3f pos = *eye;
    Vec3f move = *self->target->Actor_v10();
    move -= self->lastFocus;
    move *= self->follow;
    pos += move;
    {
        Vec3f up;
        up.Set(0.0f, 1.0f, 0.0f);
        Vec3f fwd = pos - *at;
        Vec3f right = Cross(fwd, up);
        NormFast(right);
        Vec3f left(-right.x, -right.y, -right.z);
        gCollision->pool.Rewind();
        LineQuery q;
        RayShape& ray = q.ray;
        ray.SetMode(kRayAny);
        q.includeMask = kLayerC0000000;
        if (self->spin < 0.0f) {
            q.ray.Set(pos, right);
            if (FindLine(gCollision, &q, (CCollisionMgr*)0)) self->spin = 0.0f;
        }
        if (self->spin > 0.0f) {
            q.ray.Set(pos, left);
            if (FindLine(gCollision, &q, (CCollisionMgr*)0)) self->spin = 0.0f;
        }
    }
    float turn = self->decay * self->spin * gTime.dt;
    if (IsInfOrNan(turn)) turn = self->spin = 0.0f;
    self->spin -= turn;
    Mtx33 rot;
    rot.SetRotY(turn);
    Vec3f rel = pos;
    rel -= *at;
    rel = rel * rot;
    float y = rel.y;
    SetY(rel, 0.0f);
    NormFast(rel);
    rel *= self->radius;
    rel.y = y;
    pos = *at + rel;
    float want = self->target->Actor_v10()->y + self->height;
    float now = eye->y;
    SetY(pos, now);
    if (want > now) {
        Vec3f a(pos);
        a.y = now;
        Vec3f b(a);
        b.y += 1.0f;
        if (!BanjoCamera__IsLevelBetween(&a, &b)) {
            float k = gTime.dt * 4.0f;
            AddY(pos, (want - now) * k);
        }
    } else if (want < now) {
        Vec3f a(pos);
        a.y = now;
        Vec3f b(a);
        b.y -= 1.0f;
        if (BanjoCamera__IsLevelBetween(&a, &b)) {
            SetY(pos, now);
        } else {
            float k = gTime.dt * 4.0f;
            AddY(pos, (want - now) * k);
            Vec3f low = pos;
            low.y -= 1.0f;
            LineQuery q;
            q.includeMask = kLayerC0000000;
            RayShape& ray = q.ray;
            q.ray.Set(pos, low - pos);
            ray.SetMode(kRayNearest);
            gCollision->pool.Rewind();
            if (FindLine(gCollision, &q, (CCollisionMgr*)0)) {
                Vec3f p;
                if (GetHitPos(ray, p)) SetY(pos, p.y + 1.0f);
            }
        }
    }
    Vec3f push = BanjoCamera__ComputeWallPush(self->feelers, &pos, at);
    int blocked = 0;
    pos += push;
    gCollision->pool.Rewind();
    LineQuery q;
    RayShape& ray = q.ray;
    q.includeMask = kLayerC0000000;
    ray.SetMode(kRayNearest);
    q.ray.start = pos;
    q.ray.Dir() = pos - *at;
    SetY(q.ray.Dir(), 0.0f);
    NormFast(q.ray.Dir());
    if (FindLine(gCollision, &q, (CCollisionMgr*)0)) {
        blocked = 1;
        pos -= q.ray.Dir() * (1.0f - ray.t);
        self->radius -= 1.0f - ray.t;
    } else {
        Negate(q.ray.Dir());
        if (FindLine(gCollision, &q, (CCollisionMgr*)0)) {
            float k = 1.0f - ray.t;
            Vec3f d = q.ray.Dir() * -k;
            Vec3f n;
            GetHitNormal(ray, n);
            Vec3f s = Cross(d, n);
            if (s.y > 0.0f) {
                float limit = lbl_80406F68 * 0.25f;
                if (self->spin >= -0.01f && self->spin < limit) BanjoCamera__SetSpin(self, limit, 1.0f);
            } else {
                float limit = -lbl_80406F68 * 0.25f;
                if (self->spin <= 0.01f && self->spin > limit) BanjoCamera__SetSpin(self, limit, 1.0f);
            }
            blocked = 1;
            pos += d;
            self->radius += k;
        }
    }
    if (!blocked) self->radius += (lbl_80405710 - self->radius) * gTime.dt;
    return pos;
}
