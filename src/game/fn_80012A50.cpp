#include "port/types.h"
// ppcdiff-run: PPC_AFTER=fn_801CA6EC:a3+0x10=0x92600000 PPC_POKE=0x92600034=0,0x9260003c=0,a1+0x40=0,a1+0x48=0,0x92600058=0,0x92600060=0 PPC_RETFSEQ=fn_802AB6B8=0/0/0
// ppcdiff-run: PPC_AFTER=fn_801CA6EC:a3+0x10=0x92600000 PPC_POKE=0x92600034=0,0x9260003c=0,a1+0x40=0,a1+0x48=0,0x92600058=0x3f800000,0x92600060=0 PPC_RETFSEQ=fn_802AB6B8=0/0/0
// ppcdiff-run: PPC_AFTER=fn_801CA6EC:a3+0x10=0x92600000 PPC_POKE=0x92600034=0,0x9260003c=0,a1+0x40=0,a1+0x48=0,0x92600058=0xbf800000,0x92600060=0 PPC_RETFSEQ=fn_802AB6B8=1/0/0
// ppcdiff-run: PPC_AFTER=fn_801CA6EC:a3+0x10=0x92600000 PPC_POKE=0x92600034=0,0x9260003c=0,a1+0x40=0,a1+0x48=0,0x92600058=0,0x92600060=0x3f800000 PPC_RETFSEQ=fn_802AB6B8=-1/0/0
// ppcdiff-run: PPC_AFTER=fn_801CA6EC:a3+0x10=0x92600000 PPC_POKE=0x92600034=0,0x9260003c=0,a1+0x40=0,a1+0x48=0,0x92600058=0x3f800000,0x92600060=0x3f800000 PPC_RETFSEQ=fn_802AB6B8=0/0/1e9 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_AFTER=fn_801CA6EC:a3+0x10=0x92600000 PPC_POKE=0x92600034=0,0x9260003c=0,a1+0x40=0,a1+0x48=0,0x92600058=0x7fc00000,0x92600060=0x3f800000 PPC_RETFSEQ=fn_802AB6B8=1/0/0
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char lbl_803D5340[];             // message dispatcher
extern F32 lbl_80346644[];            // 100000.0f
extern F32 lbl_80346648[];            // 0.0f
extern F32 lbl_8034664C[];            // 0.5f
extern F32 lbl_80346650[];            // 1000.0f
extern F32 lbl_80346654[];            // -1000.0f
extern float lbl_80406F68, lbl_80406F6C;  // pi, 2pi
void fn_801CA6EC(void*, int, void*, void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB5A4(void*, void*, float);
float fn_8018C24C(float, float);        // atan2f
}
struct ScriptPos {                       // at script +0x10
    char pad[0x30]; F32 x, y, z;
    Vec3f Pos() const { return Vec3f(x, y, z); }
};
struct Rot {                             // object +0x40 rotation matrix
    F32 m[9];
    Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); }
};
struct FindMsg { Vec3f pos; F32 range; GP(char) found; };

static inline float Atan2(float y, float x) {
    float z = lbl_80346648[0];
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * lbl_8034664C[0];
        return -lbl_80406F68 * lbl_8034664C[0];
    }
    return fn_8018C24C(y, x);
}

static inline void ReadVec(Vec3f* v, void* a, void* b) {
    v->x = fn_802AB6B8(a, b);
    v->y = fn_802AB6B8(a, b);
    v->z = fn_802AB6B8(a, b);
}

static inline float Sane(float a) {
    if (a > lbl_80346650[0] || !(a >= lbl_80346654[0])) a = lbl_80346648[0];
    return a;
}
static inline float WrapPi(float a) {
    float pi = lbl_80406F68;
    while (a < -pi) a += lbl_80406F6C;
    while (a > pi) a -= lbl_80406F6C;
    return a;
}

// Script (x, y, z): find the nearest object (message 0x10000 from the script position) and
// return the signed angle from its facing to the point (x, z), wrapped to [-pi, pi].
// The found object is not null-checked, as in the original.
extern "C" void fn_80012A50(char* a, void* b) {
    Vec3f p;
    ReadVec(&p, a, b);
    Vec3f* pp = &p;
    FindMsg m;
    m.found = 0;
    m.range = lbl_80346644[0];
    Vec3f v = ((ScriptPos*)(a + 0x10))->Pos();
    Vec3f* pv = &v;
    m.pos = *pv;
    fn_801CA6EC(lbl_803D5340, 0x10000, &m, F(void*, a, 0xc8), 0);
    char* o = m.found;
    *pv = ((Rot*)(o + 0x40))->Fwd();
    float yaw = Atan2(v.x, v.z);
    float d = Atan2(p.x - F(float, o, 0x34), pp->z - F(float, o, 0x3c)) - yaw;
    fn_802AB5A4(a, b, WrapPi(Sane(d)));
}
