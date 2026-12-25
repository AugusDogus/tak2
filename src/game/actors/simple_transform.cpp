// CSimple: size of the box, rotation to an angle or a target, turning speed, scale and alpha.
// Angles are radians. A rotation or change of scale starts after a delay in seconds and runs in the update of the actor.
#define OWNS_80201F68
#include "game/functions.h"
#include "game/model.h"
#include "game/script.h"
#include "game/simple.h"

extern "C" {
int fn_80205190(CSimple* self, float size);
void fn_802052A4(CSimple* self, float size);
int fn_802053BC(CSimple* self, float size);
void fn_80205600(CSimple* self, float angle);
void fn_80205680(CSimple* self, float angle);
void fn_80205704(CSimple* self, float angle);
void fn_802057D4(CSimple* self, float angle, float seconds, float delay);
void fn_80205B5C(CSimple* self, float angle, float seconds, float delay);
void fn_80205D20(CSimple* self, float angle, float speed, float delay, float maxSeconds);
void fn_8020669C(CSimple* self, float speed);
void fn_802066D8(CSimple* self, float speed);
void fn_80206714(CSimple* self, float speed);
void fn_8020679C(CSimple* self, const Vec3f* factor);
void fn_802069E0(CSimple* self, float target, float seconds, float delay, int die);
void fn_80206A54(CSimple* self, float target, float seconds, float delay, int die);
void fn_80206AC8(CSimple* self, float target, float seconds, float delay, int die);
}

static inline void SetBox(ObbShape& shape, const Aabb& b)
{
    shape.box.Set(b.lo, b.hi);
    shape.radius = shape.box.hi.Length();
    { Vec3f u, v, w; }              // only its stack space remains
}
// The half size is reached through a checked pointer, as in a conversion to a base class.
static inline Vec3f& Checked(Vec3f* v) { return v ? *v : *(Vec3f*)0; }

// A macro: as an inline function it would load the constant later.
#define NOT_ZERO(v) (v.x != 0.0f || v.y != 0.0f || v.z != 0.0f)
static inline int NotOne(const Vec3f& v) { return v.x != 1.0f || v.y != 1.0f || v.z != 1.0f; }
static inline void SetQuotient(Vec3f& v, const Vec3f& a, const Vec3f& b) { v.Set(a.x / b.x, a.y / b.y, a.z / b.z); }
// Angle about x of a direction, positive downwards.
static inline float Pitch(const Vec3f& v) { return Atan2(-v.y, LenXZ(v)); }
// The way to turn from one angle to another, the shorter one. Half a turn, with a tolerance of 2 degrees, is always positive.
static inline float AngleTo(float from, float to)
{
    float d = WrapPi(to - from);
    if (d < lbl_80406F88 + lbl_80406F88 - lbl_80406F68) d += lbl_80406F6C;
    return d;
}

extern "C" {
// Sets the size of the box.
void fn_80205134(CSimple* self, float x, float y, float z)
{
    fn_80205190(self, x);
    fn_802052A4(self, y);
    fn_802053BC(self, z);
}

int fn_80205190(CSimple* self, float size)
{
    Vec3f& half = Checked(&self->obbHalfSize);
    half.x = size * 0.5f;
    Aabb b;
    b.hi = half;
    b.lo = -half;
    SetBox(self->box, b);
    fn_80208090(self);
}

void fn_802052A4(CSimple* self, float size)
{
    Vec3f& half = Checked(&self->obbHalfSize);
    half.y = size * 0.5f;
    Aabb b;
    b.hi = half;
    b.lo = -half;
    SetBox(self->box, b);
    fn_80208090(self);
}

int fn_802053BC(CSimple* self, float size)
{
    Vec3f& half = Checked(&self->obbHalfSize);
    half.z = size * 0.5f;
    Aabb b;
    b.hi = half;
    b.lo = -half;
    SetBox(self->box, b);
    fn_80208090(self);
}

// Makes the box square, as wide as its narrow side.
void fn_802054D4(CSimple* self)
{
    Vec3f& half = Checked(&self->obbHalfSize);
    float m = MinN(half.x, half.z);
    half.x = m;
    half.z = m;
    Aabb b;
    b.hi = half;
    b.lo = -half;
    SetBox(self->box, b);
    fn_80208090(self);
}

// Sets one angle at once.
void fn_80205600(CSimple* self, float angle)
{
    self->angles.x = WrapPi(angle);
    self->turned = 1;
}

void fn_80205680(CSimple* self, float angle)
{
    SetY(self->angles, WrapPi(angle));
    self->turned = 1;
}

void fn_80205704(CSimple* self, float angle)
{
    SetZ(self->angles, WrapPi(angle));
    self->turned = 1;
}

// Sets all angles.
void fn_80205788(CSimple* self, const Vec3f* angles)
{
    fn_80205600(self, angles->x);
    fn_80205680(self, angles->y);
    fn_80205704(self, angles->z);
}

// Turns to an angle about x in a given time, 0 for at once.
void fn_802057D4(CSimple* self, float angle, float seconds, float delay)
{
    angle = WrapPi(angle);
    if (self->angles.x != angle) {
        Vec3f& delays = self->rotateDelay;
        delays.x = delay;
        self->rotateDelayed = NOT_ZERO(delays);
        if (seconds == 0.0f) {
            fn_80205600(self, angle);
        } else {
            float d = AngleTo(self->angles.x, angle);
            self->rotatingToX = 1;
            self->targetAngles.x = angle;
            self->angVel.x = d / seconds;
        }
    }
}

// Turns to an angle about x with a given speed, 0 for at once. When maxSeconds is above 0 and the turn would take less time,
// it takes this time instead.
void fn_80205974(CSimple* self, float angle, float speed, float delay, float maxSeconds)
{
    angle = WrapPi(angle);
    if (self->angles.x != angle) {
        Vec3f& delays = self->rotateDelay;
        delays.x = delay;
        self->rotateDelayed = NOT_ZERO(delays);
        if (speed == 0.0f) {
            fn_80205600(self, angle);
        } else {
            float d = AngleTo(self->angles.x, angle);
            if (maxSeconds > 0.0f) {
                if (Abs(d / speed) < maxSeconds) speed = Abs(d / maxSeconds);
            }
            if (d < 0.0f) self->angVel.x = -speed;
            else self->angVel.x = speed;
            self->targetAngles.x = angle;
            self->rotatingToX = 1;
        }
    }
}

// The same two about y.
void fn_80205B5C(CSimple* self, float angle, float seconds, float delay)
{
    angle = WrapPi(angle);
    Vec3f& angles = self->angles;
    if (angles.y != angle) {
        Vec3f& delays = self->rotateDelay;
        delays.y = delay;
        self->rotateDelayed = NOT_ZERO(delays);
        if (seconds == 0.0f) {
            fn_80205680(self, angle);
        } else {
            float d = AngleTo(angles.y, angle);
            Vec3f& angVel = self->angVel;
            Vec3f& target = self->targetAngles;
            angVel.y = d / seconds;
            target.y = angle;
            self->rotatingToY = angVel.y != 0.0f;
        }
    }
}

void fn_80205D20(CSimple* self, float angle, float speed, float delay, float maxSeconds)
{
    angle = WrapPi(angle);
    Vec3f& angles = self->angles;
    if (angles.y != angle) {
        Vec3f& delays = self->rotateDelay;
        delays.y = delay;
        self->rotateDelayed = NOT_ZERO(delays);
        if (speed == 0.0f) {
            fn_80205680(self, angle);
        } else {
            float d = AngleTo(angles.y, angle);
            Vec3f& angVel = self->angVel;
            Vec3f& target = self->targetAngles;
            if (maxSeconds > 0.0f && Abs(d / speed) < maxSeconds) speed = Abs(d / maxSeconds);
            if (d < 0.0f) angVel.y = -speed;
            else angVel.y = speed;
            target.y = angle;
            self->rotatingToY = 1;
        }
    }
}

// The same two about z.
void fn_80205F14(CSimple* self, float angle, float seconds, float delay)
{
    angle = WrapPi(angle);
    Vec3f& angles = self->angles;
    if (angles.z != angle) {
        Vec3f& delays = self->rotateDelay;
        delays.z = delay;
        self->rotateDelayed = NOT_ZERO(delays);
        if (seconds == 0.0f) {
            fn_80205704(self, angle);
        } else {
            float d = AngleTo(angles.z, angle);
            Vec3f& angVel = self->angVel;
            Vec3f& target = self->targetAngles;
            angVel.z = d / seconds;
            target.z = angle;
            self->rotatingToZ = 1;
        }
    }
}

void fn_802060C4(CSimple* self, float angle, float speed, float delay, float maxSeconds)
{
    angle = WrapPi(angle);
    Vec3f& angles = self->angles;
    if (angles.z != angle) {
        Vec3f& delays = self->rotateDelay;
        delays.z = delay;
        self->rotateDelayed = NOT_ZERO(delays);
        if (speed == 0.0f) {
            fn_80205704(self, angle);
        } else {
            float d = AngleTo(angles.z, angle);
            Vec3f& angVel = self->angVel;
            Vec3f& target = self->targetAngles;
            if (maxSeconds > 0.0f && Abs(d / speed) < maxSeconds) speed = Abs(d / maxSeconds);
            if (d < 0.0f) angVel.z = -speed;
            else angVel.z = speed;
            target.z = angle;
            self->rotatingToZ = 1;
        }
    }
}

// Turns about y by an angle.
void fn_802062BC(CSimple* self, float angle, float seconds, float delay)
{
    fn_80205B5C(self, self->angles.y + angle, seconds, delay);
}

// Turns about x and y until it looks at the target.
void fn_802062E4(CSimple* self, const Vec3f* target, float seconds, float delay)
{
    Vec3f d = *target - self->pos;
    fn_802057D4(self, Pitch(d), seconds, delay);
    fn_80205B5C(self, Yaw(d), seconds, delay);
}

// Turns about y until it faces the target.
void fn_80206454(CSimple* self, const Vec3f* target, float seconds, float delay)
{
    float dz = target->z - self->pos.z;
    float dx = target->x - self->pos.x;
    fn_80205B5C(self, Atan2(dx, dz), seconds, delay);
}

// Turns about y until it faces away from the target.
void fn_80206514(CSimple* self, const Vec3f* target, float seconds, float delay)
{
    float dx = self->pos.x - target->x;
    float dz = self->pos.z - target->z;
    fn_80205B5C(self, Atan2(dx, dz), seconds, delay);
}

// Turns about y with a given speed until it faces the target.
void fn_802065D4(CSimple* self, const Vec3f* target, float speed, float delay)
{
    float dz = target->z - self->pos.z;
    float dx = target->x - self->pos.x;
    fn_80205D20(self, Atan2(dx, dz), speed, delay, 0.0f);
}

// Sets the turning speed about one axis, without a delay.
void fn_8020669C(CSimple* self, float speed)
{
    Vec3f& delays = self->rotateDelay;
    self->angVel.x = speed;
    delays.x = 0.0f;
    self->rotateDelayed = NOT_ZERO(delays);
}

void fn_802066D8(CSimple* self, float speed)
{
    Vec3f& delays = self->rotateDelay;
    self->angVel.y = speed;
    delays.y = 0.0f;
    self->rotateDelayed = NOT_ZERO(delays);
}

void fn_80206714(CSimple* self, float speed)
{
    Vec3f& delays = self->rotateDelay;
    self->angVel.z = speed;
    delays.z = 0.0f;
    self->rotateDelayed = NOT_ZERO(delays);
}

// Sets the turning speed about all axes.
void fn_80206750(CSimple* self, const Vec3f* speed)
{
    fn_8020669C(self, speed->x);
    fn_802066D8(self, speed->y);
    fn_80206714(self, speed->z);
}

// Sets the scale at once, relative to the source scale, and stops a change of it. A model with a scale of 0 on one axis is hidden.
void fn_8020679C(CSimple* self, const Vec3f* factor)
{
    self->scale = *factor * self->sourceScale;
    self->scaled = NotOne(self->scale);
    self->flat = X(self->scale) == 0.0f || Y(self->scale) == 0.0f || Z(self->scale) == 0.0f;
    self->Actor_v11(self->flat);
    ZeroVec(self->scaleRate);
    ZeroVec(self->scaleDelay);
    self->scaling = 0;
    self->scaleDelayed = 0;
    fn_80208090(self);
    self->Actor_v20();
}

// Sets the source scale and keeps the scale relative to it.
void fn_802068F8(CSimple* self, const Vec3f* sourceScale)
{
    Vec3f v;
    Vec3f& factor = v;
    SetQuotient(factor, self->scale, self->sourceScale);
    if (Abs(factor.x - 1.0f) < 1e-7f) factor.x = 1.0f;
    if (Abs(factor.y - 1.0f) < 1e-7f) factor.y = 1.0f;
    if (Abs(factor.z - 1.0f) < 1e-7f) factor.z = 1.0f;
    self->sourceScale = *sourceScale;
    fn_8020679C(self, &v);
}

// Scales one axis to a value relative to the source scale in a given time, then dies if asked to.
void fn_802069E0(CSimple* self, float target, float seconds, float delay, int die)
{
    float t = target * self->sourceScale.x;
    if (self->scale.x == t) return;
    self->targetScale.x = t;
    Vec3f& delays = self->scaleDelay;
    delays.x = delay;
    self->scaleDelayed = NOT_ZERO(delays);
    self->scaling = 1;
    self->scaleRate.x = (t - self->scale.x) / seconds;
    self->dieAtTargetScale[0] = die;
}

void fn_80206A54(CSimple* self, float target, float seconds, float delay, int die)
{
    float t = target * self->sourceScale.y;
    if (self->scale.y == t) return;
    self->targetScale.y = t;
    Vec3f& delays = self->scaleDelay;
    delays.y = delay;
    self->scaleDelayed = NOT_ZERO(delays);
    self->scaling = 1;
    self->scaleRate.y = (t - self->scale.y) / seconds;
    self->dieAtTargetScale[1] = die;
}

void fn_80206AC8(CSimple* self, float target, float seconds, float delay, int die)
{
    float t = target * self->sourceScale.z;
    if (self->scale.z == t) return;
    self->targetScale.z = t;
    Vec3f& delays = self->scaleDelay;
    delays.z = delay;
    self->scaleDelayed = NOT_ZERO(delays);
    self->scaling = 1;
    self->scaleRate.z = (t - self->scale.z) / seconds;
    self->dieAtTargetScale[2] = die;
}

// Scales all axes.
int fn_80206B40(CSimple* self, const Vec3f* target, float seconds, float delay, int die)
{
    fn_802069E0(self, target->x, seconds, delay, die);
    fn_80206A54(self, target->y, seconds, delay, die);
    fn_80206AC8(self, target->z, seconds, delay, die);
}

// Sets the alpha at once.
void fn_80206BCC(CSimple* self, float alpha) { self->ts->alpha = alpha; }

float fn_80206BD8(CSimple* self) { return self->ts->alpha; }
}
