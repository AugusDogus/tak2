// CSimple: size of the box, rotation to an angle or a target, turning speed, scale and alpha.
// Angles are radians. A rotation or change of scale starts after a delay in seconds and runs in the update of the actor.
#include "game/functions.h"
#include "game/model.h"
#include "game/script.h"
#include "game/simple.h"
#include "game/inline/simple.h"

// The half size is reached through a checked pointer, as in a conversion to a base class.
static inline Vec3f& Checked(Vec3f* v) { return v ? *v : *(Vec3f*)0; }

// A macro: as an inline function it would load the constant later.
#define NOT_ZERO(v) (v.x != 0.0f || v.y != 0.0f || v.z != 0.0f)
static inline int NotOne(const Vec3f& v) { return v.x != 1.0f || v.y != 1.0f || v.z != 1.0f; }
static inline void SetQuotient(Vec3f& v, const Vec3f& a, const Vec3f& b) { v.Set(a.x / b.x, a.y / b.y, a.z / b.z); }
// Angle about x of a direction, positive downwards.
static inline float PitchOf(const Vec3f& v) { return Atan2(-v.y, LenXZ(v)); }
// The way to turn from one angle to another, the shorter one. Half a turn, with a tolerance of 2 degrees, is always positive.
static inline float AngleTo(float from, float to)
{
    float d = WrapPi(to - from);
    if (d < kDegToRad + kDegToRad - kPI) d += kTwoPI;
    return d;
}

extern "C" {
// The linker dropped the functions here, only their constants are left. The bodies are guesses: a setting that may be missing, and
// a box from the ground up.
float CSimple__Dropped1(const char* key, float other)
{
    float value = Attr__ReadFloat(&gAttrReader, key, key);
    if (value == 3.39e38f) value = other;
    return value;
}

void CSimple__Dropped2(CSimple* self)
{
    self->obbCenterLocal.x = 0.0f;
    self->obbCenterLocal.y = self->obbHalfSize.y * 0.5f;
}

// Sets the size of the box.
void CSimple__SetBoxSize(CSimple* self, float x, float y, float z)
{
    CSimple__SetBoxSizeX(self, x);
    CSimple__SetBoxSizeY(self, y);
    CSimple__SetBoxSizeZ(self, z);
}

int CSimple__SetBoxSizeX(CSimple* self, float size)
{
    Vec3f& half = Checked(&self->obbHalfSize);
    half.x = size * 0.5f;
    Aabb b;
    b.hi = half;
    b.lo = -half;
    SetBox(self->box, b);
    CSimple__UpdateObb(self);
}

void CSimple__SetBoxSizeY(CSimple* self, float size)
{
    Vec3f& half = Checked(&self->obbHalfSize);
    half.y = size * 0.5f;
    Aabb b;
    b.hi = half;
    b.lo = -half;
    SetBox(self->box, b);
    CSimple__UpdateObb(self);
}

int CSimple__SetBoxSizeZ(CSimple* self, float size)
{
    Vec3f& half = Checked(&self->obbHalfSize);
    half.z = size * 0.5f;
    Aabb b;
    b.hi = half;
    b.lo = -half;
    SetBox(self->box, b);
    CSimple__UpdateObb(self);
}

// Makes the box square, as wide as its narrow side.
void CSimple__TightenBoxXZ(CSimple* self)
{
    Vec3f& half = Checked(&self->obbHalfSize);
    float m = MinN(half.x, half.z);
    half.x = m;
    half.z = m;
    Aabb b;
    b.hi = half;
    b.lo = -half;
    SetBox(self->box, b);
    CSimple__UpdateObb(self);
}

// Sets one angle at once.
void CSimple__SetAngleX(CSimple* self, float angle)
{
    self->angles.x = WrapPi(angle);
    self->turned = 1;
}

void CSimple__SetAngleY(CSimple* self, float angle)
{
    SetY(self->angles, WrapPi(angle));
    self->turned = 1;
}

void CSimple__SetAngleZ(CSimple* self, float angle)
{
    SetZ(self->angles, WrapPi(angle));
    self->turned = 1;
}

// Sets all angles.
void CSimple__SetAngles(CSimple* self, const Vec3f* angles)
{
    CSimple__SetAngleX(self, angles->x);
    CSimple__SetAngleY(self, angles->y);
    CSimple__SetAngleZ(self, angles->z);
}

// The linker dropped the function here, only its constants are left. The body is a guess: turns about y at once.
void CSimple__Dropped3(CSimple* self, float angle)
{
    self->angles.y = WrapPi(self->angles.y + angle);
    self->turned = 1;
}

// Turns to an angle about x in a given time, 0 for at once.
void CSimple__RotateToXAngle(CSimple* self, float angle, float seconds, float delay)
{
    angle = WrapPi(angle);
    if (self->angles.x != angle) {
        Vec3f& delays = self->rotateDelay;
        delays.x = delay;
        self->rotateDelayed = NOT_ZERO(delays);
        if (seconds == 0.0f) {
            CSimple__SetAngleX(self, angle);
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
void CSimple__RotateToXAngleRotVel(CSimple* self, float angle, float speed, float delay, float maxSeconds)
{
    angle = WrapPi(angle);
    if (self->angles.x != angle) {
        Vec3f& delays = self->rotateDelay;
        delays.x = delay;
        self->rotateDelayed = NOT_ZERO(delays);
        if (speed == 0.0f) {
            CSimple__SetAngleX(self, angle);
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
void CSimple__RotateToYAngle(CSimple* self, float angle, float seconds, float delay)
{
    angle = WrapPi(angle);
    Vec3f& angles = self->angles;
    if (angles.y != angle) {
        Vec3f& delays = self->rotateDelay;
        delays.y = delay;
        self->rotateDelayed = NOT_ZERO(delays);
        if (seconds == 0.0f) {
            CSimple__SetAngleY(self, angle);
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

void CSimple__RotateToYAngleRotVel(CSimple* self, float angle, float speed, float delay, float maxSeconds)
{
    angle = WrapPi(angle);
    Vec3f& angles = self->angles;
    if (angles.y != angle) {
        Vec3f& delays = self->rotateDelay;
        delays.y = delay;
        self->rotateDelayed = NOT_ZERO(delays);
        if (speed == 0.0f) {
            CSimple__SetAngleY(self, angle);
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
void CSimple__RotateToZAngle(CSimple* self, float angle, float seconds, float delay)
{
    angle = WrapPi(angle);
    Vec3f& angles = self->angles;
    if (angles.z != angle) {
        Vec3f& delays = self->rotateDelay;
        delays.z = delay;
        self->rotateDelayed = NOT_ZERO(delays);
        if (seconds == 0.0f) {
            CSimple__SetAngleZ(self, angle);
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

void CSimple__RotateToZAngleRotVel(CSimple* self, float angle, float speed, float delay, float maxSeconds)
{
    angle = WrapPi(angle);
    Vec3f& angles = self->angles;
    if (angles.z != angle) {
        Vec3f& delays = self->rotateDelay;
        delays.z = delay;
        self->rotateDelayed = NOT_ZERO(delays);
        if (speed == 0.0f) {
            CSimple__SetAngleZ(self, angle);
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
void CSimple__RotateToYAngleRelative(CSimple* self, float angle, float seconds, float delay)
{
    CSimple__RotateToYAngle(self, self->angles.y + angle, seconds, delay);
}

// Turns about x and y until it looks at the target.
void CSimple__RotateToFaceTarget(CSimple* self, const Vec3f* target, float seconds, float delay)
{
    Vec3f d = *target - self->pos;
    CSimple__RotateToXAngle(self, PitchOf(d), seconds, delay);
    CSimple__RotateToYAngle(self, Yaw(d), seconds, delay);
}

// The linker dropped the functions here and below CSimple_YRotateToFaceTargetRotVel, only their constants are left. The bodies are
// guesses: turns about x only.
void CSimple__Dropped4(CSimple* self, const Vec3f* target, float seconds, float delay)
{
    CSimple__RotateToXAngle(self, PitchOf(*target - self->pos), seconds, delay);
}

// Turns about y until it faces the target.
void CSimple_YRotateToFaceTarget(CSimple* self, const Vec3f* target, float seconds, float delay)
{
    float dz = target->z - self->pos.z;
    float dx = target->x - self->pos.x;
    CSimple__RotateToYAngle(self, Atan2(dx, dz), seconds, delay);
}

// Turns about y until it faces away from the target.
void CSimple_YRotateToFaceAwayFromTarget(CSimple* self, const Vec3f* target, float seconds, float delay)
{
    float dx = self->pos.x - target->x;
    float dz = self->pos.z - target->z;
    CSimple__RotateToYAngle(self, Atan2(dx, dz), seconds, delay);
}

// Turns about y with a given speed until it faces the target.
void CSimple_YRotateToFaceTargetRotVel(CSimple* self, const Vec3f* target, float speed, float delay)
{
    float dz = target->z - self->pos.z;
    float dx = target->x - self->pos.x;
    CSimple__RotateToYAngleRotVel(self, Atan2(dx, dz), speed, delay, 0.0f);
}

// See CSimple__Dropped4.
void CSimple__Dropped5(CSimple* self, const Vec3f* target, float seconds, float delay)
{
    CSimple__RotateToXAngle(self, PitchOf(self->pos - *target), seconds, delay);
}

// Sets the turning speed about one axis, without a delay.
void CSimple__SetRotVelX(CSimple* self, float speed)
{
    Vec3f& delays = self->rotateDelay;
    self->angVel.x = speed;
    delays.x = 0.0f;
    self->rotateDelayed = NOT_ZERO(delays);
}

void CSimple__SetRotVelY(CSimple* self, float speed)
{
    Vec3f& delays = self->rotateDelay;
    self->angVel.y = speed;
    delays.y = 0.0f;
    self->rotateDelayed = NOT_ZERO(delays);
}

void CSimple__SetRotVelZ(CSimple* self, float speed)
{
    Vec3f& delays = self->rotateDelay;
    self->angVel.z = speed;
    delays.z = 0.0f;
    self->rotateDelayed = NOT_ZERO(delays);
}

// Sets the turning speed about all axes.
void CSimple__SetRotVel(CSimple* self, const Vec3f* speed)
{
    CSimple__SetRotVelX(self, speed->x);
    CSimple__SetRotVelY(self, speed->y);
    CSimple__SetRotVelZ(self, speed->z);
}

// The linker dropped the functions here, only their constants are left. The bodies are guesses: the scale of one axis.
void CSimple__Dropped6(CSimple* self, float scale)
{
    self->scale.x = scale;
    self->scaled = scale != 1.0f;
    self->flat = scale == 0.0f;
}

void CSimple__Dropped7(CSimple* self, float scale)
{
    self->scale.y = scale;
    self->scaled = scale != 1.0f;
    self->flat = scale == 0.0f;
}

void CSimple__Dropped8(CSimple* self, float scale)
{
    self->scale.z = scale;
    self->scaled = scale != 1.0f;
    self->flat = scale == 0.0f;
}

// Sets the scale at once, relative to the source scale, and stops a change of it. A model with a scale of 0 on one axis is hidden.
void CSimple__SetScale(CSimple* self, const Vec3f* factor)
{
    self->scale = *factor * self->sourceScale;
    self->scaled = NotOne(self->scale);
    self->flat = X(self->scale) == 0.0f || Y(self->scale) == 0.0f || Z(self->scale) == 0.0f;
    self->Hide(self->flat);
    ZeroVec(self->scaleRate);
    ZeroVec(self->scaleDelay);
    self->scaling = 0;
    self->scaleDelayed = 0;
    CSimple__UpdateObb(self);
    self->UpdateInstanceMatrix();
}

// Sets the source scale and keeps the scale relative to it.
void CSimple__SetSourceScale(CSimple* self, const Vec3f* sourceScale)
{
    Vec3f v;
    Vec3f& factor = v;
    SetQuotient(factor, self->scale, self->sourceScale);
    if (Abs(factor.x - 1.0f) < 1e-7f) factor.x = 1.0f;
    if (Abs(factor.y - 1.0f) < 1e-7f) factor.y = 1.0f;
    if (Abs(factor.z - 1.0f) < 1e-7f) factor.z = 1.0f;
    self->sourceScale = *sourceScale;
    CSimple__SetScale(self, &v);
}

// Scales one axis to a value relative to the source scale in a given time, then dies if asked to.
void CSimple__ScaleToTargetX(CSimple* self, float target, float seconds, float delay, int die)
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

void CSimple__ScaleToTargetY(CSimple* self, float target, float seconds, float delay, int die)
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

void CSimple__ScaleToTargetZ(CSimple* self, float target, float seconds, float delay, int die)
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
int CSimple__ScaleToTarget(CSimple* self, const Vec3f* target, float seconds, float delay, int die)
{
    CSimple__ScaleToTargetX(self, target->x, seconds, delay, die);
    CSimple__ScaleToTargetY(self, target->y, seconds, delay, die);
    CSimple__ScaleToTargetZ(self, target->z, seconds, delay, die);
}

// Sets the alpha at once.
void CSimple__SetAlpha(CSimple* self, float alpha) { self->ts->alpha = alpha; }

float CSimple__GetAlpha(CSimple* self) { return self->ts->alpha; }
}
