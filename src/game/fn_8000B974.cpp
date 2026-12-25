#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct TypeId { U32 value, mask; };
extern "C" {
extern TypeId lbl_803C5D1C[];
extern F32 lbl_80406F68, lbl_80406F88;
char* fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
float fn_8018C24C(float, float);
float fn_8018D424(float);
}
static inline int IsA(char* o, const TypeId* t) { return (F(unsigned, o, 0x0) & t->mask) == t->value; }
static inline float Atan2(float y, float x) {
    float z = 0.0f;
    if (x == z) {
        if (y == z) return z;
        if (!(y <= z)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(y, x);
}
static inline float LenXZ(const Vec3f& d) { return fn_8018CF54(d.x * d.x + d.z * d.z); }
static inline float X(const Vec3f& d) { return d.x; }
static inline float Z(const Vec3f& d) { return d.z; }
static inline float Y(const Vec3f& d) { return d.y; }
static inline const Vec3f& Rot(char* o) { return F(Vec3f, o, 0x2a0); }
// Unary minus written back, returning by value like the other compound operators.
static inline Vec3f Negate(Vec3f& v) { v = Vec3f(-v.x, -v.y, -v.z); return v; }

// Script: is arg0 one of the creature types; plus pitch/yaw to face along -(arg1's direction)
// (keeps the current yaw when that direction points too far down). Defaults: current pitch/yaw.
extern "C" void fn_8000B974(char* a, void* b) {
    char* o = fn_802AB650(a, b);
    int isType = 0;
    char* src = fn_802AB650(a, b);
    char* self = F(char*, a, 0xc8);
    if (o && IsA(o, lbl_803C5D1C)) {
        switch (F(int, o, 0x1fc)) {
        case 0x14: case 0x15: case 0x1a: case 0x1b: case 0x27: case 0x28: case 0x29:
            isType = 1;
        }
    }
    float pitch = Rot(self).x;
    float yaw = Rot(self).y;
    if (!o) {
        Vec3f v = *F(Vec3f*, src, 0x4);
        Negate(v);
        pitch = Atan2(-Y(v), LenXZ(v));
        yaw = Atan2(X(v), Z(v));
        if (!(Y(v) >= fn_8018D424(lbl_80406F88 * -60.0f))) yaw = Rot(self).y;
    }
    fn_802AB564(a, b, isType);
    fn_802AB5A4(a, b, pitch);
    fn_802AB5A4(a, b, yaw);
}
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x92600000/0x92700000 PPC_POKE=0x803C5D1C=0x1000,0x803C5D20=0xff00,a1+0xc8=0x92500000,0x925002a0=0x3e800000,0x925002a4=0x3f000000,0x92700004=0x92710000,0x92600000=0x1055,0x926001fc=0x14
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x92600000/0x92700000 PPC_POKE=0x803C5D1C=0x1000,0x803C5D20=0xff00,a1+0xc8=0x92500000,0x925002a0=0x3e800000,0x925002a4=0x3f000000,0x92700004=0x92710000,0x92600000=0x1055,0x926001fc=0x29
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x92600000/0x92700000 PPC_POKE=0x803C5D1C=0x1000,0x803C5D20=0xff00,a1+0xc8=0x92500000,0x925002a0=0x3e800000,0x925002a4=0x3f000000,0x92700004=0x92710000,0x92600000=0x1055,0x926001fc=0x16
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x92600000/0x92700000 PPC_POKE=0x803C5D1C=0x1000,0x803C5D20=0xff00,a1+0xc8=0x92500000,0x925002a0=0x3e800000,0x925002a4=0x3f000000,0x92700004=0x92710000,0x92600000=0x2055,0x926001fc=0x14
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0/0x92700000 PPC_POKE=0x803C5D1C=0x1000,0x803C5D20=0xff00,a1+0xc8=0x92500000,0x925002a0=0x3e800000,0x925002a4=0x3f000000,0x92700004=0x92710000,0x92710000=0x3f000000,0x92710004=0xbf4ccccd,0x92710008=0x3f000000
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0/0x92700000 PPC_POKE=0x803C5D1C=0x1000,0x803C5D20=0xff00,a1+0xc8=0x92500000,0x925002a0=0x3e800000,0x925002a4=0x3f000000,0x92700004=0x92710000,0x92710000=0x3f000000,0x92710004=0x3f4ccccd,0x92710008=0x3f000000
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0/0x92700000 PPC_POKE=0x803C5D1C=0x1000,0x803C5D20=0xff00,a1+0xc8=0x92500000,0x925002a0=0x3e800000,0x925002a4=0x3f000000,0x92700004=0x92710000,0x92710000=0,0x92710004=0,0x92710008=0
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0/0x92700000 PPC_POKE=0x803C5D1C=0x1000,0x803C5D20=0xff00,a1+0xc8=0x92500000,0x925002a0=0x3e800000,0x925002a4=0x3f000000,0x92700004=0x92710000,0x92710000=0,0x92710004=0x3f800000,0x92710008=0
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0/0x92700000 PPC_POKE=0x803C5D1C=0x1000,0x803C5D20=0xff00,a1+0xc8=0x92500000,0x925002a0=0x3e800000,0x925002a4=0x3f000000,0x92700004=0x92710000,0x92710000=0x3f800000,0x92710004=0xbf800000,0x92710008=0
