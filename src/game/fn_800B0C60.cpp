#include "port/types.h"
#include "math/vec.h"
struct Vec2 {
    F32 x, y;
    void Zero() { y = 0.0f; x = 0.0f; }
    float LenSq() const { return x * x + y * y; }
};
struct Node { char p0[0x28]; Vec3f pos; };
struct Rope {
    char p0[8];
    S32 n;
    GP(Node) nodes;
    char p10[0x54 - 0x10];
    F32 limit, limitSq, grab, held;
    Vec2 swing, vel;
    F32 speed, heading;
    GP(Vec3f) rest;
    char p80[0xac - 0x80];
    F32 angle;
    char pb0[8];
    U32 flags;
    F32 hookAt;
    S32 hasHook;
    Vec3f hook;

    Node& At(int i) { return nodes[i]; }

};
extern "C" {
float cosf(float);                // cos
float sinf(float);                // sin
Vec3f* fn_800AFFF4(Rope*, float);        // point on the rope at a fraction
void fn_8023F858(Rope*);
}
static inline float Fabs(float x) { return __builtin_fabs(x); }
static inline float X(const Vec2& v) { return v.x; }
static inline float Y(const Vec2& v) { return v.y; }
static inline Vec3f Lerp(const Vec3f& a, const Vec3f& b, float k) { return a + (b - a) * k; }
// Rope / vine shape for this frame. The swing displacement d = (amp * cos(angle), lift, -amp * sin(angle)) is applied
// to the rest positions (o+0x7c) and written to the nodes (o+0xc, 0x34 bytes, position at +0x28).
// Free rope (o+0x60 == 0): a parabola along the length, or the rest shape once the swing has died down.
// Held rope: the node at the grab fraction (o+0x5c) and its neighbours within one segment move fully, the next
// segment blends, and the rest is scaled toward the fixed end (first node below the grab, last node above it).
extern "C" void fn_800B0C60(Rope* o)
{
    Vec3f d(X(o->swing) * cosf(o->angle), Y(o->swing), X(o->swing) * -sinf(o->angle));
    if (o->held == 0.0f) {
        if (o->held == 0.0f && !(Fabs(o->swing.LenSq()) >= 0.05f * 0.05f) && !(Fabs(o->vel.LenSq()) >= 0.01f * 0.01f)) {
            for (int i = 0; i < o->n; i++) o->At(i).pos = o->rest[i];
            o->swing.Zero();
            o->vel.Zero();
            o->speed = 0.0f;
            o->heading = 0.0f;
            o->flags &= ~0x80000000;
            o->limit = 0.0f;
        } else {
            float step = 1.0f / (float)o->n;
            float u = step + -0.5f;
            for (int i = 1; i < o->n; i++) {
                float w = 1.0f + u * -4.0f * u;
                o->At(i).pos = o->rest[i] + d * w;
                u += step;
            }
        }
    } else {
        int g = (int)((float)o->n * o->grab);
        if (g > o->n - 1) g = o->n - 1;
        float seg = 1.0f / (float)o->n;
        float two = 2.0f * seg;
        Vec3f cur;
        int i, prev;
        for (i = g; i > 0; i--) {
            float t = o->grab - (float)i * seg;
            if (t <= seg || i == g) {
                prev = i;
                cur = o->rest[i] + d;
                o->At(i).pos = cur;
            } else if (!(t > two)) {
                t = t / seg - 1.0f;
                prev = i;
                Vec3f a = o->rest[i] + d;
                Vec3f m = o->rest[0] + (o->rest[i + 1] + d - o->rest[0]) * ((float)i / (float)(i + 1));
                cur = a + (m - a) * t;
                o->At(i).pos = cur;
            } else {
                o->At(i).pos = Lerp(o->rest[0], cur, (float)i / (float)prev);
            }
        }
        int last = o->n - 1;
        for (i = g + 1; i < last; i++) {
            float t = (float)i * seg - o->grab;
            if (!(t >= seg)) {
                prev = i;
                cur = o->rest[i] + d;
                o->At(i).pos = cur;
            } else if (!(t >= two)) {
                t = t / seg - 1.0f;
                prev = i;
                Vec3f a = o->rest[i] + d;
                Vec3f m = o->rest[last] + (o->rest[i - 1] + d - o->rest[last]) * ((float)(last - i) / (float)(last - (i - 1)));
                cur = a + (m - a) * t;
                o->At(i).pos = cur;
            } else {
                float k = (float)(last - i) / (float)(last - prev);
                o->At(i).pos = Lerp(o->rest[last], cur, k);
            }
        }
    }
    if (o->hasHook) o->hook = *fn_800AFFF4(o, o->hookAt);
    fn_8023F858(o);
}
