#include "math/vec.h"
inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
inline float DistSq(const Vec3f& a, const Vec3f& b) { Vec3f d = a - b; return LenSq(d.Ref()); }
struct Light { Vec4f color; Vec3f pos; char pad1c[0xc]; Vec3f dir; char pad34[0x18]; U32 type; char pad50[0x10]; F32 scale; char pad64[0xc]; U32 flags;
    const Vec3f& Pos() const { return pos; }
};
struct LightRef {
    GP(Light) light;
    F32 dist;
};
struct LightSet {
    S32 f0;
    U32 nAmbient;
    LightRef ambient[2];
    U32 count;
    LightRef refs[3];
    U32 count2;
    LightRef refs2[3];
    U32 flags;
};
extern "C" {
extern Vec3f lbl_803D61B8;
extern S32 lbl_804057F8;
extern U32 lbl_80406074;
}
inline int Min(int a, int b) { if (a < b) return a; return b; }
// Inserts a light into the set, sorted by distance.
extern "C" void fn_80277C90(LightSet* o, int max, Light* l)
{
    float dist = DistSq(l->Pos(), lbl_803D61B8);
    switch (l->type) {
    case 0:
        if (lbl_804057F8 && (lbl_80406074 & 8) && !(o->flags & 2)) {
            int n = Min(max, o->count + 1);
            for (int i = 0; i < n; i++) {
                if (!(PORT_F(F32, o, i * 8 + 0x20) < dist)) {
                    if (i < max - 1) {
                        for (int j = max - 1; j > i; j--)
                            o->refs[j] = o->refs[j - 1];
                    }
                    PORT_F(Light*, o, i * 8 + 0x1c) = l;
                    PORT_F(F32, o, i * 8 + 0x20) = dist;
                    o->count = Min(o->count + 1, max);
                    break;
                }
            }
        }
        break;
    case 4:
        if ((lbl_80406074 & 8) && !(o->flags & 4)) {
            unsigned n = Min(3, o->count2 + 1);
            for (unsigned i = 0; i < n; i++) {
                if (!(PORT_F(F32, o, i * 8 + 0x3c) < dist)) {
                    if (i < 2) {
                        for (int j = i + 1; j != 0; j--)
                            o->refs2[j] = o->refs2[j - 1];
                    }
                    PORT_F(Light*, o, i * 8 + 0x38) = l;
                    PORT_F(F32, o, i * 8 + 0x3c) = dist;
                    o->count2 = Min(o->count2 + 1, 3);
                    break;
                }
            }
        }
        break;
    case 5:
        if (!(lbl_80406074 & 8) || (o->flags & 1))
            break;
        {
            unsigned n = Min(2, o->nAmbient + 1);
            for (unsigned i = 0; i < n; i++) {
                if (!(PORT_F(F32, o, i * 8 + 0xc) < dist)) {
                    if (i < 1) {
                        for (int j = i + 1; j != 0; j--)
                            o->ambient[j] = o->ambient[j - 1];
                    }
                    PORT_F(Light*, o, i * 8 + 0x8) = l;
                    PORT_F(F32, o, i * 8 + 0xc) = dist;
                    o->nAmbient = Min(o->nAmbient + 1, 2);
                    break;
                }
            }
        }
        break;
    }
}
