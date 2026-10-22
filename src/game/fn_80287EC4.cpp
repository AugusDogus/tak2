#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a3=0xffff PPC_POKE=0x803D6EDC=3,0x803D6ED8=0x91400000,0x91400000=0x91401000,0x91400004=0x91402000,0x91400008=0x91403000,0x91401002=0x0000,0x91402001=0x0100,0x91403001=0x0200
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a3=0xffff PPC_POKE=0x803D6EDC=3,0x803D6ED8=0x91400000,0x91400000=0x91401000,0x91400004=0x91402000,0x91400008=0x91403000,0x91401002=0x0000,0x91402001=0x0100,0x91403001=0x0200
// ppcdiff-run: PPC_CMPVALS=1 PPC_ARGS=a3=0xffff PPC_POKE=0x803D6EDC=3,0x803D6ED8=0x91400000,0x91400000=0x91401000,0x91400004=0x91402000,0x91400008=0x91403000,0x91401002=0x0000,0x91402001=0x0100,0x91403001=0x0200
#include "math/vec.h"
#include "game/cross.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_80383A1C[];
extern const F32 lbl_80383A20[];
extern const F32 lbl_80383A24[];
extern const F32 lbl_80383A28[];
extern const F32 lbl_803D5278[];
extern Vec3f lbl_803D6148;
extern char lbl_803D6EAC[];
}
static inline Vec3f Sub(const Vec3f& a, const Vec3f& b) { return Vec3f(a.x - b.x, a.y - b.y, a.z - b.z); }
static inline float Len2(const Vec3f& v)
{
    float x = v.x * v.x;
    float y = v.y * v.y;
    float z = v.z * v.z;
    return (x + y) + z;
}
// Force/position field update: every node whose mask matches pushes the accumulator `a` (or the position `o`).
extern "C" void fn_80287EC4(Vec3f* o, Vec3f* a, int mask)
{
    Vec3f ov = *o;
    float dt = lbl_803D5278[0];
    for (int i = 0; i < F(int, lbl_803D6EAC, 0x30); i++) {
        char* n = F(GP(char)*, lbl_803D6EAC, 0x2c)[i];
        if (!(F(unsigned short, n, 2) & mask))
            continue;
        switch (F(unsigned char, n, 1)) {
        case 0: {
            Vec3f c = F(Vec3f, n, 0x18);
            Vec3f v = Sub(ov, c);
            float dist = fn_8018CF54(Len2(v));
            float inv = lbl_80383A1C[0] / dist;
            Vec3f w = F(Vec3f, n, 0x48);
            Vec3f d2(w.x * inv, w.y * inv, w.z * inv);
            if (F(unsigned char, n, 0x58) & 1) {
                float K = lbl_80383A20[0];
                if (!(d2.x >= K)) d2.x = K;
                if (!(d2.y >= K)) d2.y = K;
                if (!(d2.z >= K)) d2.z = K;
                v = Vec3f(v.x * d2.x, v.y * d2.y, v.z * d2.z);
            } else
                v = d2;
            *a = Vec3f(a->x + v.x, a->y + v.y, a->z + v.z);
            break;
        }
        case 1: {
            Vec3f c = F(Vec3f, n, 0x18);
            Vec3f s(c.x * dt, c.y * dt, c.z * dt);
            *a = Vec3f(a->x + s.x, a->y + s.y, a->z + s.z);
            break;
        }
        case 2: {
            float dx = ov.x - F(float, n, 0x18);
            float dz = ov.z - F(float, n, 0x20);
            Vec3f d(dx, lbl_80383A24[0], dz);
            float dist = fn_8018CF54(Len2(d));
            if (!(__builtin_fabsf(F(float, n, 0x24) - dist) < F(float, n, 0x28)))
                break;
            Vec3f c = Cross(d, lbl_803D6148);
            float len = fn_8018CF54(Len2(c));
            float inv = lbl_80383A1C[0] / len;
            c = Vec3f(c.x * inv, c.y * inv, c.z * inv);
            float f = F(float, n, 0x34) * (F(float, n, 0x28) - dist) / F(float, n, 0x28);
            c = Vec3f(c.x * f, c.y * f, c.z * f);
            Vec3f s(c.x * dt, c.y * dt, c.z * dt);
            *a = Vec3f(a->x + s.x, a->y + s.y, a->z + s.z);
            break;
        }
        case 3: {
            if (F(float, n, 0x6c) != lbl_80383A24[0])
                break;
            Vec3f d = Sub(ov, F(Vec3f, n, 0x48));
            float d2 = Len2(d);
            if (!(d2 < F(float, n, 0x64)))
                break;
            float f;
            if (F(unsigned char, n, 0x7c) & 8)
                f = lbl_80383A1C[0];
            else {
                f = fn_8018CF54(d2);
                f = F(float, n, 0x60) / f;
                f = f * dt;
            }
            Vec3f w = F(Vec3f, n, 0x54);
            Vec3f v(w.x * f, w.y * f, w.z * f);
            *a = Vec3f(a->x + v.x, a->y + v.y, a->z + v.z);
            break;
        }
        case 4: {
            Vec3f c = F(Vec3f, n, 0xc);
            if (ov.y <= c.y)
                break;
            if (!(ov.y < c.y + F(float, n, 0x18)))
                break;
            float dx = ov.x - c.x;
            float dz = ov.z - c.z;
            float zz = dz * dz;
            float d2 = dx * dx + zz;
            if (!(d2 < F(float, n, 0x24)))
                break;
            a->y = F(float, n, 0x18) * dt + a->y;
            break;
        }
        case 5: {
            Vec3f c = F(Vec3f, n, 0x1c);
            Vec3f d = Sub(ov, c);
            float d2 = Len2(d);
            if (!(d2 < F(float, n, 0x2c)))
                break;
            if (__builtin_fabsf(d2) < lbl_80383A28[0])
                break;
            float f = fn_8018CF54(d2);
            f = F(float, n, 0x28) / f;
            Vec3f v(d.x * f, d.y * f, d.z * f);
            *o = Vec3f(c.x + v.x, c.y + v.y, c.z + v.z);
            break;
        }
        case 6: {
            float dx = ov.x - F(float, n, 0x18);
            float dy = ov.y - F(float, n, 0x1c);
            float yy = dy * dy;
            float r = fn_8018CF54(dx * dx + yy);
            float f31 = __builtin_fabsf(F(float, n, 0x24) - r);
            float n28 = F(float, n, 0x28);
            if (!(f31 < n28))
                break;
            float f = F(float, n, 0x34) * (n28 - f31);
            f = f / n28;
            a->z = a->z + f;
            break;
        }
        case 7: {
            float d2 = Len2(ov);
            if (!(d2 < F(float, n, 0x48)))
                break;
            float f = fn_8018CF54(d2);
            f = f / F(float, n, 0x44);
            f = f * F(float, n, 0x40) + F(float, n, 0x3c);
            *a = Vec3f(a->x * f, a->y * f, a->z * f);
            break;
        }
        case 8: {
            Vec3f d = Sub(ov, F(Vec3f, n, 0x18));
            float d2 = Len2(d);
            if (!(d2 < F(float, n, 0x4c)))
                break;
            const F32* M = (const F32*)(F(char*, n, 0x58) + 0xc);
            volatile float mx = a->y * M[4];
            float x = mx;
            x = a->x * M[0] + x;
            x = a->z * M[8] + x;
            volatile float my = a->y * M[5];
            float y = my;
            y = a->x * M[1] + y;
            y = a->z * M[9] + y;
            volatile float mz = a->y * M[6];
            float z = mz;
            z = a->x * M[2] + z;
            z = a->z * M[10] + z;
            Vec3f q(x + M[12], y + M[13], z + M[14]);
            float s = fn_8018CF54(d2);
            s = s / F(float, n, 0x48);
            Vec3f df = Sub(*a, q);
            Vec3f sc(df.x * s, df.y * s, df.z * s);
            *a = Vec3f(q.x + sc.x, q.y + sc.y, q.z + sc.z);
            break;
        }
        default:
            break;
        }
    }
}
