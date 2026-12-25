// Numeric helpers: roots of polynomials, ballistic paths, systems of linear equations and a secant root finder.
#include "game/functions.h"
#include "game/offset.h"
#include "game/floater.h"
#include "math/geom.h"

// Coefficients and determinants below this count as zero.
#define ROOT_EPSILON 1.0e-10f
static F32 sUnusedEpsilon = 1.0e-6f;     // no code uses it; its owner is a guess, it lies between the variables of rigid_body and runtime

enum BallisticSolveMode {
    BALLISTIC_KEEP_RISE,        // the vertical speed is given
    BALLISTIC_KEEP_SPEED        // the length of the velocity is given
};

// Owner of an array of rows and two more arrays (descriptive names). Nothing in the game creates one.
struct RowTableBase {
    S32 rowCount;
    GP(GP(char)) rows;
    GP(char) array1;
    GP(char) array2;
    // vtable pointer at 0x10

    virtual ~RowTableBase() {}
};
struct RowTableMiddle : RowTableBase {
    virtual ~RowTableMiddle() {}
};
struct RowTable : RowTableMiddle {
    virtual ~RowTable();
};
SIZE_CHECK(RowTable, 0x14);

// Function of one variable for MathUtil__FindRootSecant, for example the one that shapes a hanging rope (descriptive name).
struct RootFunction {
    virtual int ReturnsZero();                      // 0x801B7684
    virtual int Eval(float x, F32* y) = 0;          // 0 if there is no value at x
};

extern "C" {
// ---- Polynomials ----

// Splits a polynomial into quadratic factors x^2 - p x - q (Bairstow's method) and writes the pairs (p, q) to `factors`. A single root r
// gives the pair (r, 0). a[0..degree] are the coefficients, lowest power first; they are destroyed. `work` has room for
// 2 * (degree + 1) floats. p and q are the first guess. Returns the degree without leading zeros, -1 if a factor needs more than
// maxIterations steps, -2 if the polynomial is constant.
int MathUtil__FactorPolynomial(int degree, F32* a, F32* factors, F32* work, int maxIterations, float p, float q, float toleranceP, float toleranceQ)
{
    int i;
    while (degree > 0 && Abs(a[degree]) <= ROOT_EPSILON) degree--;
    if (degree <= 0) return -2;

    // Roots at 0 are taken out first.
    int m = degree;
    int zeroRoots = 0;
    while (Abs(a[0]) <= ROOT_EPSILON) {
        zeroRoots++;
        for (i = 0; i < m; i++) a[i] = a[i + 1];
        m--;
    }

    F32* b = work;
    F32* c = b + m + 1;
    int count = 0;
    while (m > 2) {
        int step;
        for (step = 0; step < maxIterations; step++) {
            b[m] = a[m];
            i = m - 1;
            b[i] = a[i] + p * b[m];
            c[m] = b[m];
            c[i] = b[i] + p * c[m];
            for (i--; i >= 0; i--) {
                b[i] = a[i] + p * b[i + 1] + q * b[i + 2];
                c[i] = b[i] + p * c[i + 1] + q * c[i + 2];
            }
            float det = c[2] * c[2] - c[3] * c[1];
            if (Abs(det) > ROOT_EPSILON) {
                float dp = (b[0] * c[3] - b[1] * c[2]) / det;
                float dq = (b[1] * c[1] - b[0] * c[2]) / det;
                p += dp;
                q += dq;
                // The error is relative for values above 1.
                float error;
                if (Abs(p) > 1.0f) error = Abs(dp / p);
                else error = Abs(dp);
                if (error < toleranceP) {
                    if (Abs(q) > 1.0f) error = Abs(dq / q);
                    else error = Abs(dq);
                    if (error < toleranceQ) break;
                }
            } else {
                // No solution from here: start again from another guess.
                p += 1.0f;
                q += 1.0f;
                step = -1;
            }
        }
        if (step >= maxIterations) return -1;
        factors[count++] = p;
        factors[count++] = q;
        m -= 2;
        for (i = 0; i <= m; i++) a[i] = b[i + 2];
    }

    switch (m) {
    case 1:
        factors[count++] = -a[0] / a[1];
        factors[count++] = 0.0f;
        zeroRoots--;                // the pair (r, 0) has one of them
        break;
    case 2:
        factors[count++] = -a[1] / a[2];
        factors[count++] = -a[0] / a[2];
        break;
    }
    while (zeroRoots > 0) {
        factors[count++] = 0.0f;
        factors[count++] = 0.0f;
        zeroRoots -= 2;
    }
    return degree;
}

// Roots of x^2 - p x - q. Returns 0 if they are complex; with wantComplex, root1 and root2 are then the real and the imaginary part.
int MathUtil__SolveQuadratic(float p, float q, F32* root1, F32* root2, int wantComplex)
{
    if (Abs(q) < ROOT_EPSILON) {
        *root1 = p;
        *root2 = 0.0f;
        return 1;
    }
    float disc = p * p + q * 4.0f;
    if (disc < 0.0f) {
        if (wantComplex) {
            *root1 = p * 0.5f;
            *root2 = sqrtf(-disc) * 0.5f;
        }
        return 0;
    }
    *root2 = sqrtf(disc);
    *root1 = (p + *root2) * 0.5f;
    *root2 = (p - *root2) * 0.5f;
    return 1;
}

// Real roots of a polynomial. The parameters are those of MathUtil__FactorPolynomial. Returns the number of roots, or its negative error code.
int MathUtil__SolvePolynomial(int degree, F32* a, F32* roots, F32* work, float p, float q, int maxIterations, float toleranceP, float toleranceQ)
{
    int found = MathUtil__FactorPolynomial(degree, a, roots, work, maxIterations, p, q, toleranceP, toleranceQ);
    if (found < 0) return found;
    // The roots replace the factors in the same array.
    int count = 0;
    for (int i = 0; i < found; i += 2) {
        if (MathUtil__SolveQuadratic(roots[i], roots[i + 1], &roots[count], &roots[count + 1], 0)) count += 2;
    }
    // With an odd degree the last root is the 0 that filled up a pair.
    if (found & 1) return count - 1;
    return count;
}

// The functions named Dropped stand for functions that retail does not have: its linker dropped what nothing calls, but kept
// the constants. Only the constants and their order are known, so these bodies do no more than use them.
void MathUtil__Dropped1(F32* out) { out[0] = 0.0f; }

// ---- Ballistic paths ----
// Gravity is an acceleration along y, negative for down.

// Starts a path without a target.
void MathUtil__StartBallisticPath(BallisticPath* path, const Vec3f* from, const Vec3f* vel, float gravity)
{
    path->from = *from;
    ZeroVec(path->to);
    path->vel = *vel;
    path->hasTarget = 0;
    path->time = 0.0f;
    path->gravity = gravity;
    path->active = 1;
    path->paused = 0;
}

// Starts a path from `from` to `to`; `mode` is a BallisticSolveMode. *vel gives the vertical speed or the speed and receives the velocity
// at the start. With `rising`, a target above the start is met on the way up. Returns 0 if the target is out of reach.
int MathUtil__StartBallisticPathTo(BallisticPath* path, const Vec3f* from, const Vec3f* to, Vec3f* vel, int mode, int rising, float gravity)
{
    switch (mode) {
    case BALLISTIC_KEEP_RISE: return MathUtil__StartBallisticPathWithRise(path, from, to, vel, gravity, rising);
    case BALLISTIC_KEEP_SPEED: return MathUtil__StartBallisticPathWithSpeed(path, from, to, vel, 0, rising, gravity);
    default: return 0;
    }
}

// Starts a path to `to` with the vertical speed vel->y; sets the horizontal velocity.
int MathUtil__StartBallisticPathWithRise(BallisticPath* path, const Vec3f* from, const Vec3f* to, Vec3f* vel, float gravity, int rising)
{
    float fall = -gravity;
    float disc = vel->y * vel->y - 2.0f * fall * (to->y - from->y);
    float t = 0.0f;
    if (disc < 0.0f) {
        path->active = 0;
        return 0;
    }
    float root = sqrtf(disc);
    t = (vel->y + root) / fall;
    if (rising && to->y > from->y) t = (vel->y - root) / fall;
    vel->x = (to->x - from->x) / t;
    vel->z = (to->z - from->z) / t;
    path->from = *from;
    path->to = *to;
    path->vel = *vel;
    path->hasTarget = 1;
    path->time = 0.0f;
    path->gravity = gravity;
    path->duration = t;
    path->active = 1;
    path->paused = 0;
    return 1;
}

// Starts a path to `to` with the speed |*vel|, by the angle with the shorter flight. With onlyRise it sets vel->y, clears the horizontal
// velocity and does not start the path. Returns 0 if the target is out of reach.
int MathUtil__StartBallisticPathWithSpeed(BallisticPath* path, const Vec3f* from, const Vec3f* to, Vec3f* vel, int onlyRise, int rising, float gravity)
{
    float speed = vel->Length();
    float dy = to->y - from->y;
    float range = LenXZ(*from - *to);
    // Quadratic equation for the square of the horizontal speed.
    float c = gravity * gravity * range * range * range * range * 0.25f;
    float a = dy * dy + range * range;
    float b = -(speed * speed * range * range) - dy * gravity * range * range;
    float c4 = c * 4.0f;            // a separate variable: the compiler would join the two constants
    float disc = b * b - a * c4;
    if (disc < 0.0f) {
        path->active = 0;
        return 0;
    }
    float root = sqrtf(disc);
    float run[2];
    run[0] = (-b + root) / (2.0f * a);
    run[1] = (-b - root) / (2.0f * a);
    float bestTime = 1000.0f, bestRun;
    for (int i = 0; i < 2; i++) {
        if (run[i] >= 0.0f) {
            run[i] = sqrtf(run[i]);
            float t = range / run[i];
            if (t < bestTime) {
                bestTime = t;
                bestRun = run[i];
            }
        }
    }
    if (bestTime == 1000.0f) {
        path->active = 0;
        return 0;
    }
    float cosine = bestRun / speed;
    if (cosine > 1.0f) cosine = 1.0f;
    float up = speed * sqrtf(1.0f - cosine * cosine);
    float down = -up;
    // Up or down: whichever ends nearer to the height of the target.
    vel->y = up;
    float y = up * bestTime + from->y + gravity * bestTime * bestTime * 0.5f;
    float errorUp = Abs(y - to->y);
    vel->y = down;
    y = down * bestTime + from->y + gravity * bestTime * bestTime * 0.5f;
    float errorDown = Abs(y - to->y);
    if (errorDown > errorUp) vel->y = up;
    if (onlyRise) {
        vel->x = 0.0f;
        vel->z = 0.0f;
        return 1;
    }
    return MathUtil__StartBallisticPathWithRise(path, from, to, vel, gravity, rising);
}

// Moves *pos and *vel along the path by dt seconds; the time of the path itself is advanced by MathUtil__AdvanceBallisticPathTime. `drag`
// slows the horizontal movement and only counts without a target. At the end of the path *pos is the target.
void MathUtil__AdvanceBallisticPath(BallisticPath* path, Vec3f* pos, Vec3f* vel, float drag, float dt)
{
    if (path->paused) return;
    if (path->hasTarget) drag = 0.0f;
    if (drag != 0.0f) {
        vel->x -= vel->x * drag * dt;
        vel->z -= vel->z * drag * dt;
    }
    float t = path->time + dt;
    // A horizontal velocity that something has changed is followed step by step.
    if (vel->x != path->vel.x) pos->x += vel->x * dt;
    else pos->x = path->vel.x * t + path->from.x;
    if (vel->z != Z(path->vel)) pos->z += vel->z * dt;
    else pos->z = Z(path->vel) * t + Z(path->from);
    vel->y = path->gravity * t + Y(path->vel);
    pos->y = path->gravity * t * t * 0.5f + (Y(path->from) + Y(path->vel) * t);
    if (path->hasTarget && t >= path->duration) *pos = path->to;
}

void MathUtil__AdvanceBallisticPathTime(BallisticPath* path, float dt)
{
    if (path->paused) return;
    path->time += dt;
    if (path->hasTarget && path->time >= path->duration) path->active = 0;
}

// Position on the path at the time t. The result is overwritten by the next call.
Vec3f* MathUtil__GetBallisticPathPosition(const BallisticPath* path, float t)
{
    static Vec3f position;
    Vec3f line;
    line = path->from + path->vel * t;
    const Vec3f& p = line;
    float drop = path->gravity * t * t * 0.5f;
    position.Set(p.x, p.y + drop, p.z);
    return &position;
}

void MathUtil__Dropped2(F32* out) { out[0] = 0.0f; out[1] = 0.5f; }

// Vertical speed that is needed to rise from y0 to y1; 0 if y1 is not above y0.
float MathUtil__YVelocityToReachHeight(float y0, float y1, float gravity)
{
    float none = 0.0f;
    float dy = y1 - y0;
    if (dy > none) {
        float fall = -gravity;
        return sqrtf(2.0f * fall * dy);
    }
    return none;
}

// Seconds until something that starts at y0 with the vertical speed vy comes down to y1; 0 if it never gets there.
float MathUtil__BallisticTimeToHeight(float y0, float y1, float vy, float gravity)
{
    float fall = -gravity;
    float dy = y1 - y0;
    float disc = vy * vy - 2.0f * fall * dy;
    if (disc < 0.0f) return 0.0f;
    return (vy + sqrtf(disc)) / fall;
}

// ---- Symmetric systems ----
// The matrix is its upper triangle, stored by rows without gaps. Element (row, column) is at PackedRow(size, row) + column.

static inline int PackedRow(int size, int row)
{
    int twice = size << 1;
    return (row * (twice - row - 1)) >> 1;
}

// Factors the matrix in place into L D L^T. Returns 0 if a pivot is smaller than epsilon.
int MathUtil__FactorSymmetricMatrix(F32* matrix, int size, float epsilon)
{
    int i, j, k, row;
    int at = 0;
    float sum;
    for (j = 0; j < size; j++) {
        sum = 0.0f;
        for (k = 0; k < j; k++) {
            row = PackedRow(size, k);
            sum += matrix[row + k] * matrix[row + j] * matrix[row + j];
        }
        matrix[at] = matrix[at] - sum;
        if (Abs(matrix[at]) < epsilon) return 0;
        float inverse = 1.0f / matrix[at];
        at++;
        for (i = j + 1; i < size; i++) {
            sum = 0.0f;
            for (k = 0; k < j; k++) {
                row = PackedRow(size, k);
                sum += matrix[row + k] * matrix[row + j] * matrix[row + i];
            }
            matrix[at] = inverse * (matrix[at] - sum);
            at++;
        }
    }
    return 1;
}

// Solves a system that MathUtil__FactorSymmetricMatrix has factored. `values` holds the right side and receives the solution.
void MathUtil__SolveFactoredSystem(F32* matrix, F32* values, int size)
{
    int i, j;
    float sum;
    for (i = 1; i < size; i++) {
        sum = values[0] * matrix[i];
        for (j = 1; j < i; j++) sum += values[j] * matrix[PackedRow(size, j) + i];
        values[i] = values[i] - sum;
    }
    for (i = size - 1; i >= 0; i--) {
        sum = 0.0f;
        int row = PackedRow(size, i);
        for (j = i + 1; j < size; j++) sum += matrix[row + j] * values[j];
        values[i] = values[i] / matrix[row + i] - sum;
    }
}

// Solves a symmetric system; the matrix is destroyed. Returns 0 if it has no unique solution.
int MathUtil__SolveSymmetricSystem(F32* matrix, F32* values, int size, float epsilon)
{
    if (MathUtil__FactorSymmetricMatrix(matrix, size, epsilon)) {
        MathUtil__SolveFactoredSystem(matrix, values, size);
        return 1;
    }
    return 0;
}

void MathUtil__Dropped3(F32* out) { out[0] = 0.0f; out[1] = 1.0f; }
void MathUtil__Dropped4(F32* out) { out[0] = 0.0f; out[1] = 1.0f; }
void MathUtil__Dropped5(F32* out) { out[0] = 0.0f; out[1] = 1.0f; }
void MathUtil__Dropped6(F32* out) { out[0] = 0.0f; out[1] = 1.0f; out[2] = 0.5f; }
void MathUtil__Dropped7(F32* out) { out[0] = 1.0f; out[1] = 0.0f; }
}

RowTable::~RowTable()
{
    if (array2) delete[] array2;
    if (array1) delete[] array1;
    for (int i = 0; i < rowCount; i++) {
        if (rows[i]) delete[] rows[i];
    }
    if (rows) delete[] rows;
}

extern "C" {
// ---- General systems ----
// The matrix is square and stored by rows. The rows stay in place: order[i] is the row that is used as row i.

// Factors the matrix in place into L U, with row pivots relative to the largest element of each row (rowMax receives those). Counts the
// swapped rows in *swaps. Returns 0 if a relative pivot is smaller than epsilon.
int MathUtil__FactorMatrix(F32* a, S32* order, S32* swaps, F32* rowMax, int size, float epsilon)
{
    int i, j, k;
    int pivot;                      // a row, then its offset in the matrix
    int m;                          // end of the row, then the place of the best pivot
    k = 0;
    for (i = 0; i < size; i++) {
        order[i] = i;
        m = k + size;
        rowMax[i] = Abs(a[k]);
        for (k++; k < m; k++) {
            float value = Abs(a[k]);
            if (value > rowMax[i]) rowMax[i] = value;
        }
    }
    *swaps = 0;
    int last = size - 1;
    for (i = 0; i < last; i++) {
        pivot = order[i];
        float best = Abs(a[pivot * size + i] / rowMax[pivot]);
        m = i;
        for (j = i + 1; j < size; j++) {
            int row = order[j];
            float value = Abs(a[row * size + i] / rowMax[row]);
            if (value > best) {
                best = value;
                m = j;
            }
        }
        if (best < epsilon) return 0;
        if (m != i) {
            int old = order[i];
            pivot = order[m];
            order[m] = old;
            order[i] = pivot;
            (*swaps)++;
        }
        pivot *= size;
        for (j = i + 1; j < size; j++) {
            int row = order[j] * size;
            float factor = a[row + i] / a[pivot + i];
            a[row + i] = factor;
            for (k = i + 1; k < size; k++) a[row + k] -= factor * a[pivot + k];
        }
    }
    pivot = order[last];
    return Abs(a[pivot * size + i] / rowMax[pivot]) >= epsilon;
}

// Solves a system that MathUtil__FactorMatrix has factored. `values` holds the right side and receives the solution.
void MathUtil__SolveFactoredMatrix(F32* a, S32* order, F32* values, F32* work, int size)
{
    int i, j;
    int offset;
    int row = order[0];
    float sum;
    work[row] = values[row];
    for (i = 1; i < size; i++) {
        row = order[i];
        offset = row * size;
        sum = values[row];
        for (j = 0; j < i; j++) sum -= a[offset + j] * work[order[j]];
        work[row] = sum;
    }
    i = size - 1;
    row = order[i];
    values[i] = work[row] / a[row * size + i];
    for (i--; i >= 0; i--) {
        row = order[i];
        offset = row * size;
        sum = 0.0f;
        for (j = i + 1; j < size; j++) sum += a[offset + j] * values[j];
        values[i] = (work[row] - sum) / a[offset + i];
    }
}

// Solves a system; the matrix is destroyed. `order` and `work` have room for `size` elements. Returns 0 if there is no unique solution.
int MathUtil__SolveLinearSystem(F32* a, F32* values, S32* order, F32* work, int size, float epsilon)
{
    int swaps;
    if (!MathUtil__FactorMatrix(a, order, &swaps, work, size, epsilon)) return 0;
    MathUtil__SolveFactoredMatrix(a, order, values, work, size);
    return 1;
}

// Sets x and z of *to to the point at `distance` from *from. The angle is in degrees, 0 along +z. to->y stays as it is.
void MathUtil__OffsetPointXZByAngle(float angle, float distance, Vec3f* from, Vec3f* to)
{
    float a = Rad(angle);
    float s = sinf(a);
    float c = cosf(a);
    to->x = from->x + distance * s;
    to->z = from->z + distance * c;
}

void MathUtil__Dropped8(F32* out) { out[0] = 0.0f; out[1] = 1.0f; }
void MathUtil__Dropped9(F32* out) { out[0] = 0.0f; }
void MathUtil__Dropped10(F32* out) { out[0] = 0.0f; out[1] = 1.0f; }
void MathUtil__Dropped11(F32* out) { out[0] = 1.0f; out[1] = 0.0f; }
void MathUtil__Dropped12(F32* out) { out[0] = 1.0f; out[1] = 0.0f; }
void MathUtil__Dropped13(F32* out) { out[0] = 1.0f; out[1] = 0.0f; }
void MathUtil__Dropped14(F32* out) { out[0] = 1.0f; out[1] = 0.0f; }
void MathUtil__Dropped15(F32* out) { out[0] = 1.0f; out[1] = 1.0e-6f; }
void MathUtil__Dropped16(F32* out) { out[0] = 1.0f; out[1] = 0.0f; }
void MathUtil__Dropped17(F32* out) { out[0] = 1.0f; out[1] = 1.0e-6f; }
void MathUtil__Dropped18(F32* out, int n)
{
    out[0] = 1.0f;
    out[1] = 0.999999f;
    out[2] = 1.000001f;
    out[3] = (float)n;
    out[4] = 1.0e-4f;
    out[5] = -1.0e-4f;
    out[6] = 0.0f;
}
// This one stands for the vtable of RowTableMiddle, which retail has.
RowTableMiddle* MathUtil__Dropped19() { return new RowTableMiddle; }

// Finds a root of the function by the secant method, starting from *x and *x - step. Returns 0 if the function has no value somewhere,
// gives the same value twice, or does not converge within maxIterations.
int MathUtil__FindRootSecant(RootFunction* f, F32* x, float step, float tolerance, int maxIterations)
{
    float y0;
    float y1;
    if (!f->Eval(*x - step, &y0)) return 0;
    for (int i = 0; i < maxIterations; i++) {
        if (!f->Eval(*x, &y1)) return 0;
        float margin = Abs(step * y1) * 1e-9f;
        if (!(y0 < y1 - margin) && !(y0 > y1 + margin)) return 0;
        step = step * (y1 / (y0 - y1));
        *x = *x + step;
        // The error is relative for values above 1.
        if (Abs(*x) > 1.0f) {
            if (Abs(step / *x) < tolerance) return 1;
        } else {
            if (Abs(step) < tolerance) return 1;
        }
        y0 = y1;
    }
    return 0;
}
}

int RootFunction::ReturnsZero() { return 0; }
