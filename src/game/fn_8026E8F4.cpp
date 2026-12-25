#include "port/types.h"
#include "math/vec.h"
struct Key { char pad[0x14]; F32 len, start; };
struct Curve {
    char pad[8]; F32 length; char padc[0x18 - 0xc]; S32 n; GP(Vec3f) pts; S32 keyCount; GP(Key) keys;
    char pad28[0x58 - 0x28]; GP(Vec3f) h;
};
// Measures the segments of the curve: ten chords each.
extern "C" void fn_8026E8F4(Curve* c)
{
    c->length = 0.0f;
    for (int i = 0; i < c->keyCount; i++) {
        c->keys[i].len = 0.0f;
        Vec3f* p0 = &c->pts[i];
        Vec3f* p1 = &c->h[i * 2];
        Vec3f* p2 = &c->h[i * 2 + 1];
        Vec3f* p3 = &c->pts[i + 1];
        if (i + 1 >= c->n) p3 = &c->pts[0];
        Vec3f prev = *p0;
        float t = 0.1f;
        for (int k = 0; k < 9; k++) {
            float v = 1.0f - t;
            float t2 = t * t;
            float t3 = t * t2;
            float v2 = v * v;
            float v3 = v * v2;
            Vec3f pt = *p0 * v3 + *p1 * (3.0f * t * v2) + *p2 * (3.0f * t2 * v) + *p3 * t3;
            c->keys[i].len += (pt - prev).Length();
            prev = pt;
            t += 0.1f;
        }
        c->keys[i].len += (*p3 - prev).Length();
        c->keys[i].start = c->length;
        c->length += c->keys[i].len;
    }
}
