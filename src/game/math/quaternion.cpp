// Quaternions: conversions, product and interpolation; rotation of a vector about an axis; the infinite float constants.
#include "game/functions.h"
#include "math/geom.h"
#include "math/quat.h"

extern "C" {
float call_sqrtf(float) asm("sqrtf");   // not the built-in function of the compiler
}

static inline float Square(float f) { return f * f; }

// Sets the quaternion to no rotation.
extern "C" void Quat__SetIdentity(Quat* q) { q->Set(0.0f, 0.0f, 0.0f, 1.0f); }

// Scales the quaternion to length 1. Returns 0 when it is shorter than 0.001, unchanged.
extern "C" int Quat__Normalize(Quat* q)
{
    float len = sqrtf(LenSq(q->V()) + q->w * q->w);
    if (len < 0.001f && len > -0.001f) return 0;
    len = 1.0f / len;
    q->V() *= len;
    q->w *= len;
    return 1;
}

// From Euler angles in degrees.
extern "C" void Quat__FromEulerDegrees(Quat* q, float x, float y, float z)
{
    x *= 0.5f;
    y *= 0.5f;
    z *= 0.5f;
    float cx = cosf(Rad(x));
    float cy = cosf(Rad(y));
    float cz = cosf(Rad(z));
    float sx = sinf(Rad(x));
    float sy = sinf(Rad(y));
    float sz = sinf(Rad(z));
    float cc = cy * cz;
    float ss = sy * sz;
    q->x = sx * cc - cx * ss;
    q->y = cx * sy * cz + sx * cy * sz;
    q->z = cx * cy * sz - sx * sy * cz;
    q->w = cx * cc + sx * ss;
}

// Rotation by an angle in degrees about a unit axis. Returns nothing, although its callers declare an int.
extern "C" int Quat__FromAxisAngle(const Vec3f* axis, Quat* q, float angle)
{
    float half = angle * 0.5f;
    float s = sinf(Rad(half));
    float c = cosf(Rad(half));
    Vec3f v = *axis * s;
    q->V() = v;
    q->w = c;
}

// Product a * b with 8 multiplications. Bug: C needs b->y + b->z, so out->y is only right when b->z is 0
// (or a->x equals a->w).
extern "C" void Quat__Multiply(const Quat* a, const Quat* b, Quat* out)
{
    float A = (a->w + a->x) * (b->w + b->x);
    float B = (a->z - a->y) * (b->y - b->z);
    float C = (a->x - a->w) * (b->y - b->z);
    float D = (a->y + a->z) * (b->x - b->w);
    float E = (a->x + a->z) * (b->x + b->y);
    float F = (a->x - a->z) * (b->x - b->y);
    float G = (a->w + a->y) * (b->w - b->z);
    float H = (a->w - a->y) * (b->w + b->z);
    out->x = A - (E + F + G + H) * 0.5f;
    out->y = (E - F + G - H) * 0.5f - C;
    out->z = (E - F - G + H) * 0.5f - D;
    out->w = B + (-E - F + G + H) * 0.5f;
}

// Linear interpolation along the shorter arc.
extern "C" void Quat__LerpShortest(Quat* a, Quat* b, float t, Quat* out)
{
    Quat negative;
    float sum = LenSq(a->V() + b->V()) + Square(a->w + b->w);
    float difference = LenSq(a->V() - b->V()) + Square(a->w - b->w);
    if (sum > difference) {
        Quat__Lerp(a, b, t, out);
    } else {
        negative.V() = -b->V();
        negative.w = -b->w;
        Quat__Lerp(a, &negative, t, out);
    }
}

// Linear interpolation along the shorter arc. Normalises a and b in place, but not the result; does nothing when one has no length.
extern "C" void Quat__Lerp(Quat* a, Quat* b, float t, Quat* out)
{
    int okA = Quat__Normalize(a);
    int okB = Quat__Normalize(b);
    if (!okA || !okB) return;
    Vec3f v;
    float w;
    float dot = Dot(a->V(), b->V()) + a->w * b->w;
    if (!(dot >= 0.0f)) {
        v = -b->V();
        w = -b->w;
    } else {
        v = b->V();
        w = b->w;
    }
    float k = 1.0f - t;
    out->V() = a->V() * k + v * t;
    out->w = k * a->w + t * w;
}

// From a rotation matrix. Without a positive trace the largest element of the diagonal decides which part is computed first.
extern "C" void Quat__FromMatrix(const Mtx44* m, Quat* q)
{
    float trace = m->m[0][0] + m->m[1][1] + m->m[2][2];
    if (trace > 0.0f) {
        float s = call_sqrtf(trace + 1.0f);
        q->w = s * 0.5f;
        s = 0.5f / s;
        q->SetXYZ((m->m[1][2] - m->m[2][1]) * s, (m->m[2][0] - m->m[0][2]) * s, (m->m[0][1] - m->m[1][0]) * s);
        return;
    }
    int largest = m->m[1][1] > m->m[0][0];
    if (m->m[2][2] > m->m[0][0] && m->m[2][2] > m->m[1][1]) largest = 2;
    switch (largest) {
    case 0: {
        float s = call_sqrtf(m->m[0][0] - m->m[1][1] - m->m[2][2] + 1.0f);
        q->x = s * 0.5f;
        s = 0.5f / s;
        q->y = (m->m[0][1] + m->m[1][0]) * s;
        q->z = (m->m[0][2] + m->m[2][0]) * s;
        q->w = (m->m[1][2] - m->m[2][1]) * s;
        break;
    }
    case 1: {
        float s = call_sqrtf(m->m[1][1] - m->m[2][2] - m->m[0][0] + 1.0f);
        q->y = s * 0.5f;
        s = 0.5f / s;
        q->x = (m->m[1][0] + m->m[0][1]) * s;
        q->z = (m->m[1][2] + m->m[2][1]) * s;
        q->w = (m->m[2][0] - m->m[0][2]) * s;
        break;
    }
    case 2: {
        float s = call_sqrtf(m->m[2][2] - m->m[0][0] - m->m[1][1] + 1.0f);
        q->z = s * 0.5f;
        s = 0.5f / s;
        q->x = (m->m[2][0] + m->m[0][2]) * s;
        q->y = (m->m[2][1] + m->m[1][2]) * s;
        q->w = (m->m[0][1] - m->m[1][0]) * s;
        break;
    }
    }
}

// To a rotation matrix; the identity when the quaternion has no length. Normalises q in place.
extern "C" void Quat__ToMatrix(Quat* q, Mtx44* m)
{
    if (!Quat__Normalize(q)) {
        m->SetIdentity();
        return;
    }
    float s = 2.0f / (LenSq(q->V()) + q->w * q->w);
    Vec3f t = q->V() * s;
    Vec3f w = t * q->w;
    Vec3f x = t * q->x;
    Vec3f y = t * q->y;
    m->SetRot(1.0f - (y.y + q->z * t.Ref().z), x.y + w.z, x.z - w.y,
              x.y - w.z, 1.0f - (x.x + q->z * t.Ref().z), y.z + w.x,
              x.z + w.y, y.z - w.x, 1.0f - (x.x + y.y));
}

// Spherical interpolation along the shorter arc.
extern "C" void Quat__SlerpShortest(const Quat* a, const Quat* b, float t, Quat* out)
{
    Quat negative;
    float sum = LenSq(a->V() + b->V()) + Square(a->w + b->w);
    float difference = LenSq(a->V() - b->V()) + Square(a->w - b->w);
    if (sum > difference) {
        Quat__Slerp(a, b, t, out);
    } else {
        negative.V() = -b->V();
        negative.w = -b->w;
        Quat__Slerp(a, &negative, t, out);
    }
}

// Spherical interpolation. Bug: the dot product takes x, y, z of a twice instead of those of a and b.
extern "C" void Quat__Slerp(const Quat* a, const Quat* b, float t, Quat* out)
{
    float ka, kb;
    float c = Dot(a->V(), a->V()) + a->w * b->w;
    if (c + 1.0f > 0.00001f) {
        if (1.0f - c > 0.00001f) {
            if (c < -1.0f) c = -1.0f;
            if (c > 1.0f) c = 1.0f;
            float angle = acosf(c);
            float s = sinf(angle);
            ka = sinf((1.0f - t) * angle) / s;
            kb = sinf(t * angle) / s;
        } else {
            ka = 1.0f - t;
            kb = t;
        }
        out->V() = a->V() * ka + b->V() * kb;
        out->w = ka * a->w + kb * b->w;
    } else {
        // Opposite quaternions: turn by way of one that is perpendicular to a.
        out->x = -a->y;
        out->y = a->x;
        out->z = -a->w;
        out->w = a->z;
        ka = sinf((1.0f - t) * 1.5707964f);
        kb = sinf(t * 1.5707964f);
        out->V() = a->V() * ka + out->V() * kb;
    }
}

// v rotated about a unit axis by an angle in radians (Rodrigues' formula).
extern "C" Vec3f Vec3__RotateAboutAxis(float angle, const Vec3f& v, const Vec3f& axis)
{
    float s = sinf(angle);
    float c = cosf(angle);
    return v * c + axis * (1.0f - c) * Dot(axis, v) + Cross(axis, v) * s;
}

// The constants of math/geom.h. They stand behind the functions above, which read them from memory.
extern const F32 kPiSquared, kInvPiSquared, kInvPi;
extern const F32 degToRad asm("kDegToRad"), radToDeg asm("kRadToDeg");      // math/geom.h has them without const

const F32 kPI = 3.14159265f;
const F32 kTwoPI = kPI * 2.0f;
const F32 kHalfPI = kPI * 0.5f;
const F32 kQuarterPI = kPI * 0.25f;
const F32 kPiSquared = kPI * kPI;           // no code uses it, nor the next two
const F32 kInvPiSquared = 1.0f / kPiSquared;
const F32 kInvPi = 1.0f / kPI;
const F32 kTinyLengthSq = 1.0e-7f;
const F32 degToRad = kPI * (1.0f / 180.0f);
const F32 radToDeg = 180.0f * kInvPi;
const F32 kSqrt2 = 1.41421356f;

static inline float FloatFromBits(int bits) { return *(F32*)&bits; }

const float kInfinity = FloatFromBits(0x7f800000);
const float kMinusInfinity = FloatFromBits(0xff800000);

// Functions that nothing calls: retail's linker dropped their code and kept their constants. What the code did is a guess.
extern "C" {
// To an axis and an angle in radians.
void Quat__Dropped1(const Quat* q, Vec3f* axis, F32* angle)
{
    float s = sqrtf(LenSq(q->V()));
    *angle = Atan2(s, q->w);
    if (*angle > kPI) *angle = kPI;
    if (s < 0.0001f) axis->Set(1.0f, 0.0f, 0.0f);
    else *axis = q->V() * (1.0f / s);
}
void Quat__Dropped2(Quat* q)
{
    float length = sqrtf(LenSq(q->V()));
    if (length > 0.0001f) q->V() *= 1.0f / length;
}
void Quat__Dropped3(const Quat* q, Quat* inverse)
{
    float k = 1.0f / (LenSq(q->V()) + q->w * q->w);
    inverse->V() = q->V() * -k;
    inverse->w = q->w * k;
}
void Quat__Dropped4(Quat* q) { q->w = sqrtf(1.0f - LenSq(q->V())); }
}
