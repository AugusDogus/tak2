// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_RET=fn_801E1F28=0x92100000,fn_801CBA50=0x92200000,fn_801E1E04=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_RET=fn_801E1F28=0x92100000,fn_801CBA50=0x92200000,fn_801E1E04=1
// ppcdiff-run: PPC_RET=fn_801E1F28=0x92100000,fn_801CBA50=0x92200000,fn_801E1E04=5
// ppcdiff-run: PPC_RET=fn_801E1F28=0x92100000,fn_801CBA50=0x92200000,fn_801E1E04=1 PPC_POKE=0x92200030=0,0x92200038=0
// ppcdiff-run: PPC_RET=fn_801E1F28=0x92100000,fn_801CBA50=0x92200000,fn_801E1E04=1 PPC_POKE=0x92200030=0xbf800000,0x92200038=0x3f000000
// ppcdiff-run: PPC_RET=fn_801E1F28=0x92100000,fn_801CBA50=0x92200000,fn_801E1E04=0 PPC_POKE=0x92200030=0x3f800000,0x92200038=0xbf000000
// ppcdiff-run: PPC_RET=fn_801E1F28=0x92100000,fn_801CBA50=0
// ppcdiff-run: PPC_RET=fn_801E1F28=0
#include "port/types.h"
#include "math/vec.h"
// Node matrix: rows of 4 floats, translation in the last row.
struct M4 {
    F32 m[16];
    Vec3f Fwd() const { return Vec3f(m[8], m[9], m[10]); }
    Vec3f Xform(const Vec3f& v) const
    {
        float x = v.x, y = v.y, z = v.z;
        return Vec3f(x * m[0] + y * m[4] + z * m[8] + m[12],
                     x * m[1] + y * m[5] + z * m[9] + m[13],
                     x * m[2] + y * m[6] + z * m[10] + m[14]);
    }
};
struct Node { char pad[0x10]; M4 mtx; };
struct Globals {
    char pad[0x54];
    Vec3f startPos[2];
    F32 startYaw[2];
};
extern "C" {
extern char lbl_803D55F4[];              // level settings
extern char lbl_803D53E4[];              // scene node table
extern char lbl_80355318[];              // setting name
extern char lbl_803552A0[];              // its default
extern GP(Globals) lbl_80404F64;         // game globals
float fn_8018BDD4(float);                // acos
Node* fn_801CBA50(char*, char*, int, int);
int fn_801E1E04(char*, const char*, const char*);
char* fn_801E1F28(char*);
}
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
static inline float Acos(float c)
{
    if (!(c >= -1.0f)) c = -1.0f;
    if (!(c <= 1.0f)) c = 1.0f;
    return fn_8018BDD4(c);
}
// Reads a start marker: the scene node named by the level settings gives a position (its origin) and a heading (the
// angle of its flattened forward axis from +z, negative when it points to -x), stored in the game globals' start
// slot 0 or 1 chosen by a setting.
extern "C" void fn_80088F34(void)
{
    char* nm = fn_801E1F28(lbl_803D55F4);
    if (nm == 0) return;
    Node* node = fn_801CBA50(lbl_803D53E4, nm, 0, 0);
    if (node == 0) return;
    Vec3f zero(0.0f, 0.0f, 0.0f);
    Vec3f dir;
    Vec3f fwd(0.0f, 0.0f, 1.0f);
    M4& m = node->mtx;
    Vec3f pos = m.Xform(zero);
    dir = m.Fwd();
    SetY(dir, 0.0f);
    if (!(LenSq(dir) >= 0.00001f)) dir.Set(0.0f, 0.0f, 1.0f);
    NormFast(dir);
    int i = fn_801E1E04(lbl_803D55F4, lbl_80355318, lbl_803552A0);
    if (i > 1) i = 0;
    Globals* g = lbl_80404F64;
    g->startPos[i] = pos;
    g->startYaw[i] = Acos(Dot(dir, fwd));
    if (!(dir.x >= 0.0f)) lbl_80404F64->startYaw[i] = -lbl_80404F64->startYaw[i];
}
