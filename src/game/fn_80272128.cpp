#include "port/types.h"
extern "C" {
extern const F32 lbl_80406F88;         // pi / 180
extern F32 lbl_803D5F38[16];           // identity 4x4
extern F32 lbl_803D60B8[9];            // 90 degree rotation about y
extern F32 lbl_803D613C[3];            // origin
extern F32 lbl_803D6148[3];            // up (0, 1, 0)
float sinf(float);                // sinf
float cosf(float);                // cosf
int App__InitializeRuntime(void);
int Gfx__Initialize(void);
int fn_8029901C(void);
int fn_802B7678(int);
void fn_8029A404(int, int);
void fn_8029D2E8(int);
void fn_80298354(int);
void EffectHandle__InitializeSystem(int);
int fn_8028C19C(int, int, int);
void SceneLights__Initialize(int);
int OscillatorPool__Initialize(int);
int WindMgr__Initialize(int);
void DBFileMgr__Initialize(int);
void fn_80272D24(int, int);
int fn_80284200(int);
int fn_802A0504(int, int);
int MatrixPool__Initialize(int);
int fn_8028BA6C(int);
int fn_8028BC3C(int);
}
struct Settings {
    S32 w[0x14];                         // +0x00..+0x4c subsystem settings
    S32 w50;
    U32 magic;                      // +0x54
};
extern "C" Settings lbl_803A8C78;
static inline void SetIdentity(F32* m)
{
    m[0] = 1.0f;
    m[1] = 0.0f;
    m[2] = 0.0f;
    m[3] = 0.0f;
    m[4] = 0.0f;
    m[5] = 1.0f;
    m[6] = 0.0f;
    m[7] = 0.0f;
    m[8] = 0.0f;
    m[9] = 0.0f;
    m[10] = 1.0f;
    m[11] = 0.0f;
    m[12] = 0.0f;
    m[13] = 0.0f;
    m[14] = 0.0f;
    m[15] = 1.0f;
}
static inline void SetRotationY(F32* r, float angle)
{
    float sn = sinf(angle);
    float cs = cosf(angle);
    r[0] = cs;
    r[1] = 0.0f;
    r[2] = -sn;
    r[3] = 0.0f;
    r[4] = 1.0f;
    r[5] = 0.0f;
    r[6] = sn;
    r[7] = 0.0f;
    r[8] = cs;
}
static inline void SetVec(F32* v, float x, float y, float z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}
// Render/world start-up: constant matrices and vectors, then the subsystems configured from the
// settings record; 0 if a prerequisite fails.
extern "C" int fn_80272128(void)
{
    Settings* s = &lbl_803A8C78;
    s->magic = 0x87654321;
    SetIdentity(lbl_803D5F38);
    SetRotationY(lbl_803D60B8, lbl_80406F88 * 90.0f);
    SetVec(lbl_803D613C, 0.0f, 0.0f, 0.0f);
    SetVec(lbl_803D6148, 0.0f, 1.0f, 0.0f);
    if (!App__InitializeRuntime()) return 0;
    if (!Gfx__Initialize()) return 0;
    fn_8029901C();
    fn_802B7678(s->w50);
    fn_8029A404(s->w[0], s->w[1]);
    fn_8029D2E8(s->w[2]);
    fn_80298354(s->w[3]);
    EffectHandle__InitializeSystem(s->w[5]);
    fn_8028C19C(s->w[6], s->w[7], s->w[8]);
    SceneLights__Initialize(s->w[4]);
    OscillatorPool__Initialize(s->w[9]);
    WindMgr__Initialize(s->w[10]);
    DBFileMgr__Initialize(s->w[17]);
    fn_80272D24(s->w[18], s->w[19]);
    fn_80284200(s->w[11]);
    fn_802A0504(s->w[12], s->w[13]);
    MatrixPool__Initialize(s->w[14]);
    fn_8028BA6C(s->w[15]);
    fn_8028BC3C(s->w[16]);
    return 1;
}
