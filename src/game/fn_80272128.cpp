#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
extern "C" {
extern const F32 lbl_80383188[];       // 1.0
extern const F32 lbl_8038318C[];       // 0.0
extern const F32 lbl_80383190[];       // 90.0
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
// Render/world start-up: constant matrices and vectors, then the subsystems configured from the
// settings record; 0 if a prerequisite fails.
extern "C" int fn_80272128(void)
{
    Settings* s = &lbl_803A8C78;
    float k = lbl_80383190[0];
    float zero = lbl_8038318C[0];
    float one = lbl_80383188[0];
    float a = lbl_80406F88 * k;
    s->magic = 0x87654321;
    lbl_803D5F38[0] = one;
    lbl_803D5F38[1] = zero;
    lbl_803D5F38[2] = zero;
    lbl_803D5F38[3] = zero;
    lbl_803D5F38[4] = zero;
    lbl_803D5F38[5] = one;
    lbl_803D5F38[6] = zero;
    lbl_803D5F38[7] = zero;
    lbl_803D5F38[8] = zero;
    lbl_803D5F38[9] = zero;
    lbl_803D5F38[10] = one;
    lbl_803D5F38[11] = zero;
    lbl_803D5F38[12] = zero;
    lbl_803D5F38[13] = zero;
    lbl_803D5F38[14] = zero;
    lbl_803D5F38[15] = one;
    F32* r = lbl_803D60B8;
    float sn = fn_8018D424(a);
    float cs = fn_8018D25C(a);
    r[0] = cs;
    r[1] = zero;
    r[2] = -sn;
    r[3] = zero;
    r[4] = one;
    r[5] = zero;
    r[6] = sn;
    r[7] = zero;
    r[8] = cs;
    lbl_803D613C[0] = zero;
    lbl_803D613C[1] = zero;
    lbl_803D613C[2] = zero;
    lbl_803D6148[0] = zero;
    lbl_803D6148[1] = one;
    lbl_803D6148[2] = zero;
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
