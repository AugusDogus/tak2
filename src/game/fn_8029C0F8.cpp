#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern F32 lbl_80406F68;               // pi
extern F32 lbl_80406064;               // view yaw
extern S32 lbl_8040603C;
extern GP(char) lbl_803D6A44[];             // current view object
extern F32 lbl_803D5FB8[16], lbl_803D5FF8[16];   // view matrices
extern F32 lbl_803D5C0C[3];            // forward reference vector
extern S32 lbl_803D6C28[];
struct Buf { char pad[0x40]; GP(char) data; S32 count; };
extern Buf lbl_803D6A08;                 // (+0x40 buffer, +0x44 count)
struct Hooks {
    char pad[0xc];
    S32 en0;
    GFN(void, fn0, (void*));
    GP(void) arg0;
    S32 en1;
    GFN(void, fn1, (void*));
    GP(void) arg1;
};
extern Hooks lbl_803D6B98;
void* memset(void*, int, unsigned int);
float atan2f(float, float);         // atan2f
void fn_8029BCC8(char*);
int fn_8020E6CC(char*, F32*);
void ReflectionMgr__RenderAll(char*);
int View__Apply(char*);
int fn_802B6ECC(char*);
void fn_80270A7C(char*, F32*);
void fn_80281FDC(char*, char*);
void fn_802720AC(char*);
void fn_8029CDB4(char*, int);
void fn_80309520(F32*);
void Profiler_Start(int);
void Profiler_Stop(int);
void SceneTree__Render(char*);
int fn_802BB2BC(void);
void fn_802B1CE8(void);
void RenderState__SetDefaults(void);
void fn_8029CAF4(char*, int);
int fn_8029D2E0(char*);
unsigned fn_8029D2A8(char*);
void fn_8029E374(char*);
int fn_8029C8A4(char*);
void fn_8028E024(char*);
int SwooshStreak__RenderAll(void);
void SceneLights__RenderProjectedLights(char*);
void fn_802B1D44(int);
void fn_802BA2C4(int);
void MatrixStack__Load(F32*);
int fn_802B56C4(void);
int fn_802B8D50(void);
void SceneTree__DebugDrawBounds(char*);
}

struct Mtx44 {
    F32 m[16];
    Vec3f Pos() const { return Vec3f(m[12], m[13], m[14]); }
};
// Returns the result by value as well; the unused copy is in the retail code.
static inline Vec3f RotateTo(Vec3f& d, const Vec3f& w, const Mtx44& A) {
    d.Set(w.x * A.m[0] + w.y * A.m[4] + w.z * A.m[8],
          w.x * A.m[1] + w.y * A.m[5] + w.z * A.m[9],
          w.x * A.m[2] + w.y * A.m[6] + w.z * A.m[10]);
    return d;
}

static inline float Atan2(float y, float x) {
    float z = 0.0f;
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(y, x);
}

static inline float Yaw(const Vec3f& v) { return Atan2(v.z, v.x); }

// Render one frame for the view object c (matrix at +0x284, scene at +0x2d0): update its matrices
// unless `skip`, publish them to the globals, then draw the scene layers in order with the debug
// hooks around them.
extern "C" void fn_8029C0F8(char* c, int skip) {
    if (F(int, c, 0x324) == 0) return;
    if (F(int, c, 0x2d0) == 0) return;
    F32* M = (F32*)(c + 0x284);
    if (skip == 0) {
        fn_8029BCC8(c);
        fn_8020E6CC(F(char*, c, 8), M);
        F(Vec3f, c, 0x2c4) = ((Mtx44*)M)->Pos();
        ReflectionMgr__RenderAll(c);
    }
    lbl_803D6A44[0] = c;
    F32* src = F(F32*, c, 8);
#define CP16(d, s) d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3]; d[4] = s[4]; d[5] = s[5]; d[6] = s[6]; d[7] = s[7]; \
    d[8] = s[8]; d[9] = s[9]; d[10] = s[10]; d[11] = s[11]; d[12] = s[12]; d[13] = s[13]; d[14] = s[14]; d[15] = s[15];
    CP16(lbl_803D5FB8, src)
    CP16(lbl_803D5FF8, M)
    if (lbl_803D6B98.en0) lbl_803D6B98.fn0(lbl_803D6B98.arg0);
    char* p = c + 0xc;
    View__Apply(p);
    fn_802B6ECC(p);
    if (lbl_8040603C == 0) {
        lbl_803D5C0C[0] = 1.0f;
        lbl_803D5C0C[1] = 0.0f;
        lbl_803D5C0C[2] = 0.0f;
        lbl_8040603C = 1;
    }
    Vec3f v;
    RotateTo(v, *(Vec3f*)lbl_803D5C0C, *(Mtx44*)lbl_803D5FB8);
    lbl_80406064 = Yaw(v);
    char* p2 = c + 0x98;
    fn_80270A7C(p2, lbl_803D5FF8);
    memset(lbl_803D6A08.data, 0, lbl_803D6A08.count * 4);
    fn_80281FDC(F(char*, c, 0x2d0), p2);
    fn_802720AC(p2);
    fn_8029CDB4(c, 1);
    fn_80309520(lbl_803D5FB8);
    Profiler_Start(7);
    SceneTree__Render(F(char*, c, 0x2d0));
    Profiler_Stop(7);
    fn_802BB2BC();
    fn_802B1CE8();
    RenderState__SetDefaults();
    Profiler_Start(8);
    fn_8029CAF4(c, 0);
    fn_8029CAF4(c, 1);
    if (fn_8029D2E0(c) && !(fn_8029D2A8(c) & 0x10)) fn_8029CAF4(c, 2);
    fn_8029CAF4(c, 3);
    fn_8029CAF4(c, 4);
    Profiler_Stop(8);
    Profiler_Start(9);
    fn_8029E374(c);
    Profiler_Stop(9);
    if (lbl_803D6B98.en1) lbl_803D6B98.fn1(lbl_803D6B98.arg1);
    if (fn_8029D2E0(c) && !(fn_8029D2A8(c) & 0x20)) {
        fn_8029C8A4(c);
        if (fn_8029D2A8(c) & 0x10) fn_8029CAF4(c, 2);
    }
    Profiler_Start(6);
    fn_8028E024(c);
    SwooshStreak__RenderAll();
    Profiler_Stop(6);
    if (fn_8029D2E0(c) && (fn_8029D2A8(c) & 0x20)) {
        fn_8029C8A4(c);
        if (fn_8029D2A8(c) & 0x10) fn_8029CAF4(c, 2);
    }
    SceneLights__RenderProjectedLights(c);
    fn_802B1D44(0);
    RenderState__SetDefaults();
    fn_802BA2C4(1);
    MatrixStack__Load(lbl_803D5FB8);
    fn_802B56C4();
    fn_802B8D50();
    if (lbl_803D6C28[0]) {
        fn_802BA2C4(1);
        MatrixStack__Load(lbl_803D5FB8);
        SceneTree__DebugDrawBounds(F(char*, c, 0x2d0));
    }
    fn_80281FDC(F(char*, c, 0x2d0), 0);
}
