#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_803D5278;        // frame time
extern const F32 lbl_80406F88;        // degrees -> radians
void fn_800843D8(char*);
char* fn_802AD9D8(char*, int);
float fn_8018D424(float);         // sinf
float fn_8018D25C(float);         // cosf
void fn_802AD2A8(char*);
}
typedef void (*Callback)(char*, char*);
struct MtxRaw { F32 m[4][4]; };
extern "C" void fn_8000FBA0(MtxRaw* dst, const MtxRaw* src);   // matrix copy

// c = a * b for affine 4x4 matrices (row vectors, translation in row 3).
#define AROW(i) { \
    float r0 = a.m[i][0] * b.m[0][0] + a.m[i][1] * b.m[1][0] + a.m[i][2] * b.m[2][0]; \
    float r1 = a.m[i][0] * b.m[0][1] + a.m[i][1] * b.m[1][1] + a.m[i][2] * b.m[2][1]; \
    float r2 = a.m[i][0] * b.m[0][2] + a.m[i][1] * b.m[1][2] + a.m[i][2] * b.m[2][2]; \
    c.m[i][0] = r0; c.m[i][1] = r1; c.m[i][2] = r2; }
static inline void Affine(MtxRaw& c, const MtxRaw& a, const MtxRaw& b) {
    float zero = 0.0f, one = 1.0f;
    AROW(0) c.m[0][3] = zero;
    AROW(1) c.m[1][3] = zero;
    AROW(2) c.m[2][3] = zero;
    AROW(3)
    c.m[3][0] += b.m[3][0];
    c.m[3][1] += b.m[3][1];
    c.m[3][2] += b.m[3][2];
    c.m[3][3] = one;
}
#undef AROW

static inline void RotX(MtxRaw& r, float a) {
    float s = fn_8018D424(a), c = fn_8018D25C(a);
    r.m[0][0] = 1.0f; r.m[2][1] = -s; r.m[2][2] = c; r.m[1][1] = c; r.m[1][2] = s;
    r.m[0][1] = 0.0f; r.m[0][2] = 0.0f; r.m[0][3] = 0.0f; r.m[1][0] = 0.0f; r.m[1][3] = 0.0f;
    r.m[2][0] = 0.0f; r.m[2][3] = 0.0f; r.m[3][0] = 0.0f; r.m[3][1] = 0.0f; r.m[3][2] = 0.0f;
    r.m[3][3] = 1.0f;
}
static inline void RotY(MtxRaw& r, float a) {
    float s = fn_8018D424(a), c = fn_8018D25C(a);
    r.m[2][0] = s; r.m[2][2] = c; r.m[0][2] = -s; r.m[0][0] = c;
    r.m[0][1] = 0.0f; r.m[0][3] = 0.0f; r.m[1][0] = 0.0f; r.m[1][1] = 1.0f; r.m[1][2] = 0.0f;
    r.m[1][3] = 0.0f; r.m[2][1] = 0.0f; r.m[2][3] = 0.0f; r.m[3][0] = 0.0f; r.m[3][1] = 0.0f;
    r.m[3][2] = 0.0f; r.m[3][3] = 1.0f;
}
static inline void RotZ(MtxRaw& r, float a) {
    float s = fn_8018D424(a), c = fn_8018D25C(a);
    r.m[0][1] = s; r.m[1][1] = c; r.m[0][0] = c; r.m[1][0] = -s;
    r.m[0][2] = 0.0f; r.m[0][3] = 0.0f; r.m[1][2] = 0.0f; r.m[1][3] = 0.0f; r.m[2][0] = 0.0f;
    r.m[2][1] = 0.0f; r.m[2][2] = 1.0f; r.m[2][3] = 0.0f; r.m[3][0] = 0.0f; r.m[3][1] = 0.0f;
    r.m[3][2] = 0.0f; r.m[3][3] = 1.0f;
}

// Spinning part: run the base update and the per-frame callback (+0x36c type +0x58), then, if the
// type spins (flag 0x2000), advance the angles (+0x46c) by the type's rate (+0x64 -> +0x30) times
// the frame time and set the part's bone matrix (+0x468 bone index) to Rx * Ry * Rz.
extern "C" void fn_80078BC4(char* o)
{
    fn_800843D8(o);
    F(int, o, 0x42c) = 0;
    Callback cb = F(Callback, F(char*, o, 0x36c), 0x58);
    if (cb && !F(int, o, 0x45c)) cb(o, o + 0x368);
    if (!(F(unsigned, F(char*, o, 0x36c), 0x60) & 0x2000)) return;
    char* bone = fn_802AD9D8(F(char*, F(char*, o, 0x80), 0xc), F(unsigned char, o, 0x468));
    Vec3f& ang = F(Vec3f, o, 0x46c);
    Vec3f rate = F(Vec3f, F(char*, F(char*, o, 0x36c), 0x64), 0x30);
    ang += rate * lbl_803D5278;
    MtxRaw rx, ry, rz;
    RotX(rx, ang.x * lbl_80406F88);
    RotY(ry, ang.y * lbl_80406F88);
    RotZ(rz, ang.z * lbl_80406F88);
    MtxRaw xy, t;
    Affine(t, rx, ry);
    fn_8000FBA0(&xy, &t);
    Affine(t, rz, xy);
    fn_8000FBA0((MtxRaw*)(bone + 0x40), &t);
    fn_802AD2A8(bone);
}
