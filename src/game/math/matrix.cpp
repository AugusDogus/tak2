// Random numbers and the operations on 3x3 and 4x4 matrices: inverses, frames from a direction, Euler angles, decomposition.
#include "game/functions.h"
#include "math/geom.h"

// Sets row i, the first for a wrong number.
static inline void SetAxis(Mtx33& m, int i, const Vec3f& v)
{
    switch (i) {
    case 0:
    default: m.m[0] = v.x; m.m[1] = v.y; m.m[2] = v.z; break;
    case 1: m.m[3] = v.x; m.m[4] = v.y; m.m[5] = v.z; break;
    case 2: m.m[6] = v.x; m.m[7] = v.y; m.m[8] = v.z; break;
    }
}
// Returns the vector by value: the copy is a dead store in the caller.
static inline Vec3f SetCopy(Vec3f& v, float x, float y, float z) { v.x = x; v.y = y; v.z = z; return v; }

// View matrix of a camera at eye that looks at target: world to camera space, with the camera looking along -z.
extern "C" void Matrix__LookAt(const Vec3f* eye, const Vec3f* target, const Vec3f* up, Mtx44* view)
{
    Vec3f x, y, z;
    z = *eye - *target;
    NormFast(z);
    float d = Dot(*up, z);
    y = *up - z * d;
    NormFast(y);
    x = Cross(y, z);
    view->m[0][0] = x.x;
    view->m[1][0] = Y(x);
    view->m[2][0] = Z(x);
    view->m[0][1] = y.x;
    view->m[1][1] = y.y;
    view->m[2][1] = y.z;
    view->m[0][2] = z.x;
    view->m[1][2] = z.y;
    view->m[2][2] = z.z;
    view->m[3][0] = -(x.x * eye->x) - Y(x) * eye->y - Z(x) * eye->z;
    view->m[3][1] = -(y.x * eye->x) - y.y * eye->y - y.z * eye->z;
    view->m[3][2] = -(z.x * eye->x) - z.y * eye->y - z.z * eye->z;
    view->m[0][3] = 0.0f;
    view->m[1][3] = 0.0f;
    view->m[2][3] = 0.0f;
    view->m[3][3] = 1.0f;
}

extern "C" int Random__Int() { return rand(); }

// Random number from 0 to 1.
extern "C" float Random__Float()
{
    int n = Random__Int();
    float scale = 1.0f / 2147483648.0f;
    return n * scale;
}

// Random number from -1 to 1.
extern "C" float Random__FloatSigned()
{
    float r = Random__Float();
    return 1.0f - (r + r);
}

// Random integer from 0 to n - 1, 0 when n is 0.
extern "C" int Random__IntBelow(int n)
{
    int r;
    if (n) r = Random__Int() % n;
    else r = 0;
    return r;
}

// Random number from 0 to max.
extern "C" float Random__FloatBelow(float max) { return Random__Float() * max; }

// Random integer from lo to hi - 1, lo when the range is empty.
extern "C" int Random__IntRange(int lo, int hi)
{
    int r;
    if (lo < hi) r = lo + Random__IntBelow(hi - lo);
    else r = lo;
    return r;
}

// Random number from lo to hi, lo when the range is empty.
extern "C" float Random__FloatRange(float lo, float hi)
{
    float r;
    if (lo < hi) r = lo + Random__FloatBelow(hi - lo);
    else r = lo;
    return r;
}

// The transposed matrix of cofactors: the inverse times the determinant.
static inline void Adjoint(const F32* s, F32* d)
{
    d[0] = Det2(s[4], s[5], s[7], s[8]);
    d[3] = -Det2(s[3], s[5], s[6], s[8]);
    d[6] = Det2(s[3], s[4], s[6], s[7]);
    d[1] = -Det2(s[1], s[2], s[7], s[8]);
    d[4] = Det2(s[0], s[2], s[6], s[8]);
    d[7] = -Det2(s[0], s[1], s[6], s[7]);
    d[2] = Det2(s[1], s[2], s[4], s[5]);
    d[5] = -Det2(s[0], s[2], s[3], s[5]);
    d[8] = Det2(s[0], s[1], s[3], s[4]);
}
static inline void Divide(Mtx33* m, float s) { m->Scale(1.0f / s); }

// The functions named Dropped are not in retail: its linker dropped what nothing calls, but kept the constants. What the code did
// is a guess.
extern "C" void Matrix3__Dropped1(Mtx33* m, float s) { Divide(m, s); }
extern "C" void Matrix3__Dropped2(Vec3f* v, float s) { *v *= 1.0f / s; }

// Inverse of a 3x3 matrix; 0 when it is singular, with inv unchanged.
extern "C" int Matrix3__Invert(const Mtx33* m, Mtx33* inv)
{
    float det = m->Det();
    if (det == 0.0f) return 0;
    Adjoint(m->m, inv->m);
    Divide(inv, det);
    return 1;
}

// Always returns 1. The two matrices must be different objects.
extern "C" int Matrix3__Transpose(const Mtx33* m, Mtx33* out)
{
    out->SetTransposed(*m);
    return 1;
}

// Makes the columns orthonormal again. The first one keeps its direction.
extern "C" void Matrix3__Orthonormalize(Mtx33* m)
{
    Vec3f x, y, z;
    x = m->Col(0);
    y = m->Col(1);
    NormFast(x);
    z = Unit(Cross(x, y));
    y = Cross(z, x);
    m->m[0] = x.x; m->m[3] = Y(x); m->m[6] = Z(x);
    m->m[1] = y.x; m->m[4] = y.y; m->m[7] = y.z;
    m->m[2] = z.x; m->m[5] = z.y; m->m[8] = z.z;
}

// Scales a row whose length is nearly 1 to length 1, with the first terms of the series of 1 / sqrt(1 + e).
static inline void Renormalize(F32* row)
{
    float e = row[0] * row[0] + row[1] * row[1] + row[2] * row[2] - 1.0f;
    float k = ((-0.3125f * e + 0.375f) * e - 0.5f) * e + 1.0f;
    row[0] *= k; row[1] *= k; row[2] *= k;
}
extern "C" void Matrix3__Dropped3(Mtx33* m)
{
    Renormalize(&m->m[0]);
    Renormalize(&m->m[3]);
    Renormalize(&m->m[6]);
}

// Euler angles of a rotation in radians: rotation about z, then x, then y. Returns 0 when the sine for x
// is out of range (tested on one side only).
extern "C" int Matrix3__ToEulerAngles(const Mtx33* m, Vec3f* angles)
{
    S16 unused[3];   // only takes stack space
    if (!(m->m[7] <= 1.0f)) return 0;
    angles->Set(asinf(-m->m[7]), Atan2(m->m[6], m->m[8]), Atan2(m->m[1], m->m[4]));
    return 1;
}

// Probably two other orders of the rotations.
extern "C" int Matrix3__Dropped4(const Mtx33* m, Vec3f* angles)
{
    if (!(m->m[2] <= 1.0f)) return 0;
    angles->Set(Atan2(m->m[5], m->m[8]), asinf(-m->m[2]), Atan2(m->m[1], m->m[0]));
    return 1;
}
extern "C" int Matrix3__Dropped5(const Mtx33* m, Vec3f* angles)
{
    if (!(m->m[1] <= 1.0f)) return 0;
    angles->Set(Atan2(m->m[7], m->m[4]), Atan2(m->m[2], m->m[0]), asinf(-m->m[1]));
    return 1;
}

// As Matrix3__FromUnitDirection for a direction of any length. Returns 0 and the identity when it has none.
extern "C" int Matrix3__FromDirection(Mtx33* m, const Vec3f* dir, int row, int second, int axis)
{
    Vec3f v = *dir;
    if (!Normalize(v)) {
        m->SetIdentity();
        return 0;
    }
    return Matrix3__FromUnitDirection(m, &v, row, second, axis);
}

// Rotation matrix from a unit vector. Row number `row` becomes dir, row number `second` the vector perpendicular to it that is nearest to
// the coordinate axis number `axis` (0 to 2), and the third row completes the right-handed frame: 2, 1, 1 looks along dir with y up.
// Without a valid axis, or with one parallel to dir, the axis with the smallest component of dir is used.
// Returns 0 and the identity when row and second are not two different row numbers.
extern "C" int Matrix3__FromUnitDirection(Mtx33* m, const Vec3f* dir, int row, int second, int axis)
{
    if (row < 0 || row > 2 || second < 0 || second > 2 || row == second) {
        m->SetIdentity();
        return 0;
    }
    Vec3f side;   // dir x axis
    int ok;
    switch (axis) {
    case 0: side.Set(0.0f, dir->z, -dir->y); ok = Normalize(side); break;
    case 1: side.Set(-dir->z, 0.0f, dir->x); ok = Normalize(side); break;
    case 2: side.Set(Y(*dir), -X(*dir), 0.0f); ok = Normalize(side); break;
    default: ok = 0; break;
    }
    if (!ok) {
        Vec3f size = Abs(*dir);
        if (!(size.x >= size.y)) axis = !(size.x >= size.z) ? 0 : 2;
        else axis = !(size.y >= size.z) ? 1 : 2;
        switch (axis) {
        case 0: side.Set(0.0f, dir->z, -dir->y); break;
        case 1: side.Set(-dir->z, 0.0f, dir->x); break;
        case 2: side.Set(Y(*dir), -X(*dir), 0.0f); break;
        }
        NormFast(side);
    }
    SetAxis(*m, row, *dir);
    SetAxis(*m, second, Cross(side, *dir));
    switch (row) {
    case 0:
        if (second == 1) SetAxis(*m, 2, side);
        else SetAxis(*m, 1, -side);
        break;
    case 1:
        if (second == 0) SetAxis(*m, 2, -side);
        else SetAxis(*m, 0, side);
        break;
    case 2:
        if (second == 0) SetAxis(*m, 1, side);
        else SetAxis(*m, 0, -side);
        break;
    }
    return 1;
}

// Takes the matrix by value, so the caller does not see the result.
static inline void Negate(Mtx33 r)
{
    r.m[0] = -r.m[0]; r.m[1] = -r.m[1]; r.m[2] = -r.m[2];
    r.m[3] = -r.m[3]; r.m[4] = -r.m[4]; r.m[5] = -r.m[5];
    r.m[6] = -r.m[6]; r.m[7] = -r.m[7]; r.m[8] = -r.m[8];
}

// Splits a matrix into a rotation, the scale of its rows and the shears between them (Gram-Schmidt). Returns 0 when it is singular.
// For a mirrored matrix the scales change sign, but the rotation stays mirrored (bug: only a copy of it is negated).
extern "C" int Matrix3__Decompose(const Mtx33* m, Mtx33* rot, F32* scaleX, F32* scaleY, F32* scaleZ, F32* shearXY, F32* shearXZ, F32* shearYZ)
{
    float k = m->Det();
    if (!(k >= 0.000001f) && !(k <= -0.000001f)) return 0;
    Vec3f x, y, z;
    x = m->Right();
    y = m->Up();
    z = m->Fwd();
    *scaleX = x.Length();
    x /= *scaleX;
    *shearXY = Dot(x, y);
    y -= x * *shearXY;
    *scaleY = y.Length();
    k = 1.0f / *scaleY;
    y *= k;
    *shearXY *= k;
    *shearXZ = Dot(x, z);
    *shearYZ = Dot(y, z);
    z -= x * *shearXZ + y * *shearYZ;
    *scaleZ = z.Length();
    k = 1.0f / *scaleZ;
    z *= k;
    *shearXZ *= k;
    *shearYZ *= k;
    rot->SetRows(x, y, z);
    if (!(rot->Det() >= 0.0f)) {
        Negate(*rot);
        *scaleX = -*scaleX;
        *scaleY = -*scaleY;
        *scaleZ = -*scaleZ;
    }
    return 1;
}

extern "C" void Matrix3__Dropped6(Mtx33* m, float s) { Divide(m, s); }

static inline float Det4(const Mtx44* m)
{
    float m00 = m->m[0][0], m01 = m->m[0][1], m02 = m->m[0][2], m03 = m->m[0][3];
    float m10 = m->m[1][0], m11 = m->m[1][1], m12 = m->m[1][2], m13 = m->m[1][3];
    float m20 = m->m[2][0], m21 = m->m[2][1], m22 = m->m[2][2], m23 = m->m[2][3];
    float m30 = m->m[3][0], m31 = m->m[3][1], m32 = m->m[3][2], m33 = m->m[3][3];
    return m00 * Det3(m11, m12, m13, m21, m22, m23, m31, m32, m33)
         - m01 * Det3(m10, m12, m13, m20, m22, m23, m30, m32, m33)
         + m02 * Det3(m10, m11, m13, m20, m21, m23, m30, m31, m33)
         - m03 * Det3(m10, m11, m12, m20, m21, m22, m30, m31, m32);
}
static inline void Divide(Mtx44* m, float s)
{
    float k = 1.0f / s;
    m->m[0][0] *= k; m->m[0][1] *= k; m->m[0][2] *= k; m->m[0][3] *= k;
    m->m[1][0] *= k; m->m[1][1] *= k; m->m[1][2] *= k; m->m[1][3] *= k;
    m->m[2][0] *= k; m->m[2][1] *= k; m->m[2][2] *= k; m->m[2][3] *= k;
    m->m[3][0] *= k; m->m[3][1] *= k; m->m[3][2] *= k; m->m[3][3] *= k;
}

// Inverse of any 4x4 matrix by cofactors; 0 when it is singular, with inv unchanged.
extern "C" int Matrix__Invert(const Mtx44* matrix, Mtx44* inv)
{
    float det = Det4(matrix);
    if (det == 0.0f) return 0;
    const F32* m = matrix->m[0];
    inv->m[0][0] = Det3(m[5], m[6], m[7], m[9], m[10], m[11], m[13], m[14], m[15]);
    inv->m[1][0] = -Det3(m[4], m[6], m[7], m[8], m[10], m[11], m[12], m[14], m[15]);
    inv->m[2][0] = Det3(m[4], m[5], m[7], m[8], m[9], m[11], m[12], m[13], m[15]);
    inv->m[3][0] = -Det3(m[4], m[5], m[6], m[8], m[9], m[10], m[12], m[13], m[14]);
    inv->m[0][1] = -Det3(m[1], m[2], m[3], m[9], m[10], m[11], m[13], m[14], m[15]);
    inv->m[1][1] = Det3(m[0], m[2], m[3], m[8], m[10], m[11], m[12], m[14], m[15]);
    inv->m[2][1] = -Det3(m[0], m[1], m[3], m[8], m[9], m[11], m[12], m[13], m[15]);
    inv->m[3][1] = Det3(m[0], m[1], m[2], m[8], m[9], m[10], m[12], m[13], m[14]);
    inv->m[0][2] = Det3(m[1], m[2], m[3], m[5], m[6], m[7], m[13], m[14], m[15]);
    inv->m[1][2] = -Det3(m[0], m[2], m[3], m[4], m[6], m[7], m[12], m[14], m[15]);
    inv->m[2][2] = Det3(m[0], m[1], m[3], m[4], m[5], m[7], m[12], m[13], m[15]);
    inv->m[3][2] = -Det3(m[0], m[1], m[2], m[4], m[5], m[6], m[12], m[13], m[14]);
    inv->m[0][3] = -Det3(m[1], m[2], m[3], m[5], m[6], m[7], m[9], m[10], m[11]);
    inv->m[1][3] = Det3(m[0], m[2], m[3], m[4], m[6], m[7], m[8], m[10], m[11]);
    inv->m[2][3] = -Det3(m[0], m[1], m[3], m[4], m[5], m[7], m[8], m[9], m[11]);
    inv->m[3][3] = Det3(m[0], m[1], m[2], m[4], m[5], m[6], m[8], m[9], m[10]);
    Divide(inv, det);
    return 1;
}

// Inverse of an affine matrix; 0 when it is singular, with inv unchanged.
extern "C" int Matrix__InvertAffine(const Mtx44* m, Mtx44* inv)
{
    Mtx33 r;
    r.Set(*m);
    float det = r.Det();
    if (IsZero(det, 1.0f)) return 0;
    Mtx33 invRot;
    Adjoint(r.m, invRot.m);
    det = 1.0f / det;
    invRot.Scale(det);
    Vec3f pos;
    pos.Set(-det * Det3(m->m[1][0], m->m[1][1], m->m[1][2], m->m[2][0], m->m[2][1], m->m[2][2], m->m[3][0], m->m[3][1], m->m[3][2]),
            det * Det3(m->m[0][0], m->m[0][1], m->m[0][2], m->m[2][0], m->m[2][1], m->m[2][2], m->m[3][0], m->m[3][1], m->m[3][2]),
            -det * Det3(m->m[0][0], m->m[0][1], m->m[0][2], m->m[1][0], m->m[1][1], m->m[1][2], m->m[3][0], m->m[3][1], m->m[3][2]));
    inv->Set(invRot, pos);
    return 1;
}

// Inverse of a rotation and translation. Always returns 1. The two matrices must be different objects.
extern "C" int Matrix__InvertOrthonormal(const Mtx44* m, Mtx44* inv)
{
    float zero = 0.0f;
    inv->m[0][0] = m->m[0][0];
    inv->m[0][1] = m->m[1][0];
    inv->m[0][2] = m->m[2][0];
    inv->m[0][3] = zero;
    inv->m[1][0] = m->m[0][1];
    inv->m[1][1] = m->m[1][1];
    inv->m[1][2] = m->m[2][1];
    inv->m[1][3] = zero;
    inv->m[2][0] = m->m[0][2];
    inv->m[2][1] = m->m[1][2];
    inv->m[2][2] = m->m[2][2];
    inv->m[2][3] = zero;
    inv->m[3][0] = -m->m[3][0] * m->m[0][0] - m->m[3][1] * m->m[0][1] - m->m[3][2] * m->m[0][2];
    inv->m[3][1] = -m->m[3][0] * m->m[1][0] - m->m[3][1] * m->m[1][1] - m->m[3][2] * m->m[1][2];
    inv->m[3][2] = -m->m[3][0] * m->m[2][0] - m->m[3][1] * m->m[2][1] - m->m[3][2] * m->m[2][2];
    inv->m[3][3] = 1.0f;
    return 1;
}

// Matrix3__ToEulerAngles for the rotation of a 4x4 matrix.
extern "C" int Matrix__ToEulerAngles(const Mtx44* m, Vec3f* angles)
{
    S16 unused[3];   // only takes stack space
    if (m->m[2][1] > 1.0f) return 0;
    angles->Set(asinf(-m->m[2][1]), Atan2(m->m[2][0], m->m[2][2]), Atan2(m->m[0][1], m->m[1][1]));
    return 1;
}

// Matrix3__Dropped4 and Matrix3__Dropped5 for a 4x4 matrix.
extern "C" int Matrix__Dropped1(const Mtx44* m, Vec3f* angles)
{
    if (m->m[0][2] > 1.0f) return 0;
    angles->Set(Atan2(m->m[1][2], m->m[2][2]), asinf(-m->m[0][2]), Atan2(m->m[0][1], m->m[0][0]));
    return 1;
}
extern "C" int Matrix__Dropped2(const Mtx44* m, Vec3f* angles)
{
    if (m->m[0][1] > 1.0f) return 0;
    angles->Set(Atan2(m->m[2][1], m->m[1][1]), Atan2(m->m[0][2], m->m[0][0]), asinf(-m->m[0][1]));
    return 1;
}
extern "C" void Matrix__Dropped3(Mtx44* m, const Vec3f* pos)
{
    m->m[0][3] = m->m[1][3] = m->m[2][3] = 0.0f;
    m->m[3][0] = pos->x; m->m[3][1] = pos->y; m->m[3][2] = pos->z;
    m->m[3][3] = 1.0f;
}

// Matrix3__FromDirection for a 4x4 matrix without translation.
extern "C" int Matrix__FromDirection(Mtx44* m, const Vec3f* dir, int row, int second, int axis)
{
    Vec3f v = *dir;
    if (!Normalize(v)) {
        m->SetIdentity();
        return 0;
    }
    return Matrix__FromUnitDirection(m, &v, row, second, axis);
}

// Matrix3__FromUnitDirection for a 4x4 matrix without translation.
extern "C" int Matrix__FromUnitDirection(Mtx44* m, const Vec3f* dir, int row, int second, int axis)
{
    Mtx33 r;
    if (!Matrix3__FromUnitDirection(&r, dir, row, second, axis)) {
        m->SetIdentity();
        return 0;
    }
    m->Set(r);
    return 1;
}

// Points in the space of a camera, divided by w.
static inline float W(const Mtx44* m, const Vec3f* v) { return v->x * m->m[0][3] + v->y * m->m[1][3] + v->z * m->m[2][3] + m->m[3][3]; }
extern "C" void Matrix__Dropped4(const Mtx44* m, const Vec3f* in, Vec3f* out) { *out = m->Transform(*in) * (1.0f / W(m, in)); }
extern "C" void Matrix__Dropped5(const Mtx44* m, const Vec3f* in, Vec3f* out, int count)
{
    for (int i = 0; i < count; i++) out[i] = m->Transform(in[i]) * (1.0f / W(m, &in[i]));
}

extern "C" void Matrix__TransformPoints(const Mtx44* m, const Vec3f* in, Vec3f* out, int count)
{
    for (int i = 0; i < count; i++) {
        float x = in->x, y = in->y, z = in->z;
        in++;
        SetCopy(*out, x * m->m[0][0] + y * m->m[1][0] + z * m->m[2][0] + m->m[3][0],
                x * m->m[0][1] + y * m->m[1][1] + z * m->m[2][1] + m->m[3][1],
                x * m->m[0][2] + y * m->m[1][2] + z * m->m[2][2] + m->m[3][2]);
        out++;
    }
}

extern "C" void Matrix__RotateVectors(const Mtx44* m, const Vec3f* in, Vec3f* out, int count)
{
    for (int i = 0; i < count; i++) {
        float x = in->x, y = in->y, z = in->z;
        SetCopy(*out, x * m->m[0][0] + y * m->m[1][0] + z * m->m[2][0],
                x * m->m[0][1] + y * m->m[1][1] + z * m->m[2][1],
                x * m->m[0][2] + y * m->m[1][2] + z * m->m[2][2]);
        in++;
        out++;
    }
}

// Matrix3__Decompose for an affine matrix, with its translation.
extern "C" int Matrix__Decompose(const Mtx44* m, Mtx33* rot, Vec3f* pos, F32* scaleX, F32* scaleY, F32* scaleZ, F32* shearXY, F32* shearXZ,
                           F32* shearYZ)
{
    Mtx33 r;
    r.Set(*m);
    pos->Set(m->m[3][0], m->m[3][1], m->m[3][2]);
    return Matrix3__Decompose(&r, rot, scaleX, scaleY, scaleZ, shearXY, shearXZ, shearYZ);
}
