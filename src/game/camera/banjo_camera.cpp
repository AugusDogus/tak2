// BanjoCamera: turns around its target, keeps out of walls and looks at a point ahead of the target.
#include "game/functions.h"
#include "game/actor.h"
#include "game/camera.h"
#include "game/gfx.h"
#include "game/engine.h"
#include "game/query.h"
#include "game/variables.h"

// Settings of all banjo cameras, the section PlatCam of a file.
F32 gPlatCamDistance = 3.0f;
F32 gPlatCamHeight = 1.0f;
F32 gPlatCamMinHeight = 0.0f;
F32 gPlatCamMaxHeight = 5.0f;
F32 gPlatCamLeadDistance = 0.0f;    // how far ahead of the target they look
F32 gPlatCamLeadHeight = 0.0f;
F32 gPlatCamLeadGain = 1.0f;

static inline int IsInfOrNan(float f) { return (*(unsigned*)&f & 0x7f800000) == 0x7f800000; }

// ---- Tests against the level ----

// 1 if the level has something between the two points.
extern "C" int BanjoCamera__IsLevelBetween(const Vec3f* a, const Vec3f* b)
{
    gCollision->pool.Rewind();
    static CQueryLine query;
    CQueryLine& q = query;
    q.includeMask = kLayerWorld;
    q.ray.SetSegment(*a, *b);
    q.ray.SetMode(kRayAny);
    return gCollision->Find(&q) != 0;
}

// The functions named Dropped are not in retail: its linker left out what nothing calls, but kept the constants and strings. Their code
// is a guess, here and in the other files of the unit cameras, and no larger than the constants need.

// Not in retail, see above: speed of the eye towards a place: 4 m/s, less in the last metre.
extern "C" float BanjoCamera__Dropped1(float distance)
{
    float share = 1.0f - distance;
    if (share < 0.0f) share = 0.0f;
    return share * 4.0f;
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

// Push away from the walls around the eye. Casts the first eight feelers, turned into the frame of the view, from a point in
// front of the eye and returns half the sum of the hit points (in world space, not relative to the eye).
extern "C" Vec3f BanjoCamera__ComputeWallPush(const Vec3f* feelers, const Vec3f* eye, const Vec3f* at)
{
    Vec3f d(*eye - *at);
    NormFast(d);
    Mtx33 rot;
    Matrix3__FromUnitDirection(&rot, &d, 2, 1, 1);
    Vec3f from = -d * gDisplay.nearZ + *eye;
    Vec3f sum(0.0f, 0.0f, 0.0f);
    Vec3f p;                            // keeps its value when the hit is of another kind
    gCollision->pool.Rewind();
    CQueryLine q;
    RayShape& ray = q.ray;
    ray.SetMode(kRayNearest);
    q.includeMask = kLayerWorld;
    q.ray.Start() = from;
    for (int i = 0; i < 8; i++) {
        q.ray.Dir() = feelers[i] * rot;
        if (gCollision->Find(&q)) {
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
    height = gPlatCamHeight;
    radius = gPlatCamDistance;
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
extern "C" void BanjoCamera__SetTarget(BanjoCamera* self, CActor* target, float, float, float)
{
    self->target = target;
    self->Start(0);
    BanjoCamera__InitFeelers(self->feelers);
}

// When a wall is between the target and the side it starts on, the camera tries the next side: 1, 2, 4, 3.
void BanjoCamera::Start(Vec3f* start)
{
    lastFocus = *target->GetPosition();
    height = gPlatCamHeight;
    radius = gPlatCamDistance;
    fixed = 0;
    spin = 0.0f;
    look = target->rot.Row(2);
    look *= gPlatCamLeadDistance;
    look += *target->GetPosition();
    SetY(look, Y(look) + gPlatCamLeadHeight);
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
        v *= gPlatCamDistance;
        AddY(v, gPlatCamHeight);
        eye = *target->GetPosition() + v;
        gCollision->pool.Rewind();
        CQueryLine q;
        RayShape& ray = q.ray;
        ray.SetMode(kRayAny);
        q.includeMask = kLayerWorld;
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
    float old = gPlatCamDistance;
    gPlatCamDistance = distance;
    return old;
}

// Sets how far ahead of the target the cameras look; returns the old value.
extern "C" float BanjoCamera__SetLeadDistance(BanjoCamera*, float distance)
{
    float old = gPlatCamLeadDistance;
    gPlatCamLeadDistance = distance;
    return old;
}

// Sets the height within MinHeight and MaxHeight unless it is locked; returns the old one.
extern "C" float BanjoCamera__SetHeight(BanjoCamera* self, float height)
{
    if (self->heightLocked) return self->height;
    if (height > gPlatCamMaxHeight) height = gPlatCamMaxHeight;
    if (height < gPlatCamMinHeight) height = gPlatCamMinHeight;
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
    CConsole__BindFloat(1.0f, gConsole, section, "Distance", &gPlatCamDistance, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "Height", &gPlatCamHeight, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "MinHeight", &gPlatCamMinHeight, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "MaxHeight", &gPlatCamMaxHeight, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "LeadDistance", &gPlatCamLeadDistance, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "LeadHeight", &gPlatCamLeadHeight, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "LeadGain", &gPlatCamLeadGain, 0, 0, -1, 0);
    CConsole__ExecFile(gConsole, file);
    CmdCon__RemoveContext(gConsole, section);
    CmdCon__RemoveContext(gConsole, section);
    self->height = gPlatCamHeight;
    self->radius = gPlatCamDistance;
}

// Turns the camera around the target. The spin is the angle still to turn, in radians; decay is the share of it that is
// turned per second.
extern "C" void BanjoCamera__SetSpin(BanjoCamera* self, float spin, float decay)
{
    self->spin = spin;
    self->decay = decay;
}

// Not in retail, see above. Nothing starts the ease that BanjoCamera::ComputeMatrix finishes, so this may have been the function that did.
extern "C" void BanjoCamera__Dropped2(BanjoCamera* self)
{
    if (self->easeLeft > 0.0f) return;
    self->easeLeft = 0.5f;
}

// ---- Update ----

// Starts again when a side was set, or when the eye is more than 1.5 times the largest distance away. During an ease, eye and
// look point move from easeEye and easeLook to their places in easeLeft seconds. The view is built from viewEye, not from the
// eye computed here.
void BanjoCamera::ComputeMatrix(Mtx44* out)
{
    if (fixed) {
        Mtx44__LookAt(&viewEye, &look, &kUpVector, out);
        return;
    }
    float dt = gTime.dt;
    if (side > 0) {
        Start(0);
        side = 0;
    }
    Vec3f move, at;
    move = *target->GetPosition() - lastFocus;
    at = BanjoCamera__ComputeLook(this, &move);
    eye = BanjoCamera__ComputeEye(this, &eye, &at);
    float dist = (eye - target->pos).Length();
    if (dist > sqrtf(gPlatCamDistance * gPlatCamDistance + gPlatCamMaxHeight * gPlatCamMaxHeight) * 1.5f) Start(0);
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
        Mtx44__LookAt(&a, &b, &kUpVector, out);
        easeLeft -= dt;
        easeEye = a;
        easeLook = b;
    } else {
        Mtx44__LookAt(&viewEye, &at, &kUpVector, out);
    }
    lastFocus = *target->GetPosition();
    look = at;
}

// Next look point: goes to a point ahead of and above the target, on top of the target's own movement. The point is lower
// the more the target faces the camera. The height is eased on its own.
extern "C" Vec3f BanjoCamera__ComputeLook(BanjoCamera* self, const Vec3f* move)
{
    Vec3f pos = *self->target->GetPosition();
    Vec3f ahead;
    ahead = self->target->rot.Fwd();
    ahead *= gPlatCamLeadDistance;
    Vec3f goal = pos + ahead;
    float dot = 1.0f;
    if (gPlatCamLeadDistance != 0.0f) {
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
    goal.y += gPlatCamLeadHeight * dot;
    Vec3f d = goal - self->look;
    float len = d.Length();
    float step = gPlatCamLeadGain * len * gTime.dt;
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
    Vec3f move = *self->target->GetPosition();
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
        CQueryLine q;
        RayShape& ray = q.ray;
        ray.SetMode(kRayAny);
        q.includeMask = kLayerWorld;
        if (self->spin < 0.0f) {
            q.ray.Set(pos, right);
            if (gCollision->Find(&q)) self->spin = 0.0f;
        }
        if (self->spin > 0.0f) {
            q.ray.Set(pos, left);
            if (gCollision->Find(&q)) self->spin = 0.0f;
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
    float want = self->target->GetPosition()->y + self->height;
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
            CQueryLine q;
            q.includeMask = kLayerWorld;
            RayShape& ray = q.ray;
            q.ray.Set(pos, low - pos);
            ray.SetMode(kRayNearest);
            gCollision->pool.Rewind();
            if (gCollision->Find(&q)) {
                Vec3f p;
                if (GetHitPos(ray, p)) SetY(pos, p.y + 1.0f);
            }
        }
    }
    Vec3f push = BanjoCamera__ComputeWallPush(self->feelers, &pos, at);
    int blocked = 0;
    pos += push;
    gCollision->pool.Rewind();
    CQueryLine q;
    RayShape& ray = q.ray;
    q.includeMask = kLayerWorld;
    ray.SetMode(kRayNearest);
    q.ray.start = pos;
    q.ray.Dir() = pos - *at;
    SetY(q.ray.Dir(), 0.0f);
    NormFast(q.ray.Dir());
    if (gCollision->Find(&q)) {
        blocked = 1;
        pos -= q.ray.Dir() * (1.0f - ray.t);
        self->radius -= 1.0f - ray.t;
    } else {
        Negate(q.ray.Dir());
        if (gCollision->Find(&q)) {
            float k = 1.0f - ray.t;
            Vec3f d = q.ray.Dir() * -k;
            Vec3f n;
            GetHitNormal(ray, n);
            Vec3f s = Cross(d, n);
            if (s.y > 0.0f) {
                float limit = kPI * 0.25f;
                if (self->spin >= -0.01f && self->spin < limit) BanjoCamera__SetSpin(self, limit, 1.0f);
            } else {
                float limit = -kPI * 0.25f;
                if (self->spin <= 0.01f && self->spin > limit) BanjoCamera__SetSpin(self, limit, 1.0f);
            }
            blocked = 1;
            pos += d;
            self->radius += k;
        }
    }
    if (!blocked) self->radius += (gPlatCamDistance - self->radius) * gTime.dt;
    return pos;
}
