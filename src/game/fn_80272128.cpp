#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
extern "C" {
extern const F32 lbl_80406F88;         // pi / 180
extern F32 lbl_803D5F38[16];           // identity 4x4
extern F32 lbl_803D60B8[9];            // 90 degree rotation about y
extern F32 lbl_803D613C[3];            // origin
extern F32 lbl_803D6148[3];            // up (0, 1, 0)
float fn_8018D424(float);                // sinf
float fn_8018D25C(float);                // cosf
int fn_801B8628(void);
int fn_802B3EA0(void);
void fn_8029901C(void);
void fn_802B7678(int);
void fn_8029A404(int, int);
void fn_8029D2E8(int);
void fn_80298354(int);
void fn_8029E9D4(int);
void fn_8028C19C(int, int, int);
void fn_8028AA0C(int);
void fn_80287798(int);
void fn_80287AF8(int);
void fn_8027389C(int);
void fn_80272D24(int, int);
void fn_80284200(int);
void fn_802A0504(int, int);
void fn_8028B854(int);
void fn_8028BA6C(int);
void fn_8028BC3C(int);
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
    float sn = fn_8018D424(angle);
    float cs = fn_8018D25C(angle);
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
    if (!fn_801B8628()) return 0;
    if (!fn_802B3EA0()) return 0;
    fn_8029901C();
    fn_802B7678(s->w50);
    fn_8029A404(s->w[0], s->w[1]);
    fn_8029D2E8(s->w[2]);
    fn_80298354(s->w[3]);
    fn_8029E9D4(s->w[5]);
    fn_8028C19C(s->w[6], s->w[7], s->w[8]);
    fn_8028AA0C(s->w[4]);
    fn_80287798(s->w[9]);
    fn_80287AF8(s->w[10]);
    fn_8027389C(s->w[17]);
    fn_80272D24(s->w[18], s->w[19]);
    fn_80284200(s->w[11]);
    fn_802A0504(s->w[12], s->w[13]);
    fn_8028B854(s->w[14]);
    fn_8028BA6C(s->w[15]);
    fn_8028BC3C(s->w[16]);
    return 1;
}
