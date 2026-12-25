#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_SEEDSTUB=1
extern "C" float fn_8018CF54(float);     // sqrtf
struct Vec3 {
    F32 x, y, z;
    Vec3() {}
    Vec3(float a, float b, float c) : x(a), y(b), z(c) {}
    void Set(float a, float b, float c) { x = a; y = b; z = c; }
    const Vec3& Ref() const { return *this; }
    Vec3 operator*(float s) const { return Vec3(x * s, y * s, z * s); }
    Vec3 operator*(const Vec3& o) const { return Vec3(x * o.x, y * o.y, z * o.z); }
    Vec3 operator*=(float s) { *this = *this * s; return *this; }
    float Sum() const { return x + y + z; }
    float Length() const { return fn_8018CF54((*this * *this).Ref().Sum()); }
};
struct Light {
    U32 flags;                           // 1 on, 2 point, 4 directional
    Vec3 pos;
    char pad10[4];
    F32 radius;                          // +0x14
    Vec3 color;                          // +0x18
    Vec3 view;                           // +0x24 position or direction in view space
};
struct GXCol { U8 r, g, b, a; };
struct GXLight { U32 w[16]; };
extern "C" {
extern S32 lbl_803D6BE4[];                // lighting enabled
extern S32 lbl_8040584C;                 // number of lights
extern S32 lbl_80405850;                 // lights changed
extern U32 lbl_80406060;                 // lights in use (bit per slot)
extern GP(Light) lbl_803DAA34[];
int fn_802B1C34(int);
int fn_802B1D60(int);
void fn_8028ACEC(S32* changed, F32* scale);
void fn_8028AD18(void);
void fn_8032182C(GXLight*, GXCol);
void fn_8032181C(GXLight*, float x, float y, float z);
void fn_803215A0(GXLight*, float a, float b, float c, float d, float e, float f);
void fn_8032174C(GXLight*, float radius, float bright, int fn);
void fn_80321838(GXLight*, unsigned mask);
}
static inline float Clamp(float v, float lo, float hi)
{
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}
static inline int Lighting() 
{
    if (!fn_802B1C34(0x17) && fn_802B1D60(0x17)) return 0;
    return lbl_803D6BE4[0];
}
// Load the active lights into the GX light slots when they or the global scale changed.
extern "C" void fn_802BAEFC(void)
{
    if (!Lighting()) return;
    if (!lbl_8040584C) return;
    PORT_TEMP0(S32, changed);
    PORT_TEMP0(F32, scale);
    fn_8028ACEC(&changed, &scale);
    if (!changed && !lbl_80405850) return;
    lbl_80406060 = 0;
    for (int i = 0; i < lbl_8040584C; i++) {
        Light* l = lbl_803DAA34[i];
        if ((l->flags & 6) && (l->flags & 1)) {
            lbl_80406060 |= 1 << i;
            PORT_TEMP0(GXLight, obj);
            GXCol col;
            Vec3 v;
            col.r = (int)(Clamp(l->color.x * scale, 0.0f, 1.0f) * 255.0f);
            col.g = (int)(Clamp(l->color.y * scale, 0.0f, 1.0f) * 255.0f);
            col.b = (int)(Clamp(l->color.z * scale, 0.0f, 1.0f) * 255.0f);
            col.a = 0xff;
            fn_8032182C(&obj, col);
            switch (l->flags & 6) {
            case 4: {
                const Vec3& d = l->view;
                v.Set(d.x, d.y, d.z);
                float len = v.Length();
                v *= 1.0f / len;
                v *= 1048576.0f;
                fn_8032181C(&obj, v.x, v.y, v.z);
                fn_803215A0(&obj, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
                break;
            }
            case 2: {
                const Vec3& p = l->view;
                fn_8032181C(&obj, p.x, p.y, p.z);
                fn_803215A0(&obj, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
                fn_8032174C(&obj, l->radius, 0.01f, 2);
                break;
            }
            }
            fn_80321838(&obj, 1 << i);
        }
    }
    fn_8028AD18();
    lbl_80405850 = 0;
}
