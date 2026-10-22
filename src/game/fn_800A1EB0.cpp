#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_80202138=0
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
#include "game/vtab.h"
#include "game/fcmp.h"
struct Bridge {
    char pad[0x30];
    VS8(a) VS8(b)
    virtual void Refresh();          // slot 16
    VS3(c)
    virtual void Place();            // slot 20
    VS8(d) VS8(e)
    virtual void Enable(int on);     // slot 37
};
extern "C" {
extern const F32 lbl_80406F68;     // pi
extern const F32 lbl_80406F88;     // pi / 180
extern GP(char) lbl_8040507C;        // per-size bridge tables (0x608 bytes each)
extern char lbl_803D55F4[];          // parameter file
extern const F32 lbl_803D60B8[];           // camera/world matrix
extern char lbl_8035A474[];          // "Bridge"
extern char lbl_8035A47C[];          // "Board%d"
extern char lbl_8035A484[];          // "MissingBoard%d"
extern char lbl_8035A494[];          // "suspension_bridge_info"
extern char lbl_803552A0[];          // "unsupported_key"
extern char lbl_8035A4AC[];          // "y_rotation"
extern char lbl_8035A4B8[];          // "suspension_bridge_sag"
extern char lbl_8035A4D0[];          // "sag"
extern char lbl_8035A4D4[];          // "railb"
extern char lbl_8035A4DC[];          // "raila"
int fn_80202138(char*);
void fn_80207D58(char*, const char*, int);
int fn_8018E650(char*, const char*, ...);                 // sprintf
int fn_8023B958(char*, const char*, unsigned char*);     // in a2=1 ign a2=0 out a3=1
void* fn_8023B9D0(char*, int);                            // bone matrix
void fn_802AE4D8(void*, void*);
Vec3f fn_8023BAB8(char* o, int a);
void fn_8020B34C(char*);
void fn_801E1DFC(void*);
void fn_801E1E00(void*, const char*);                     // select section
float fn_801E1E30(char*, const char*, const char*);
float fn_8018D424(float);                                 // sin
float fn_8018D25C(float);                                 // cos
float fn_8018C24C(float, float);                          // atan2
float fn_8018CF54(float);                                 // sqrt
float fn_800A43A0(char*, int);
void fn_8025145C(char*, int);
int fn_8025155C(char*, void*, F32* box);                // in a3=6
void fn_80251C28(char*);
int fn_800A2B4C(char*, int, const char*);
void fn_800A2D9C(char*);
void* memset(void*, int, unsigned long);
}
static inline float Mulf(float a, float b)
{
    volatile float t = a * b;
    return t;
}
static inline void Ident(char* m)
{
    for (int i = 0; i < 16; i++)
        F(F32, m, i * 4) = (i % 5 == 0) ? 1.0f : 0.0f;
}
// Suspension bridge: find the board bones (Board1.. or MissingBoard1.., up to 15), fill the shared per-size table on first
// use, read rotation and sag from the parameter file, lay out the two cables, build the collision boxes and the rails.
// ppcdiff-run: PPC_POKE=0x8040507C=0x92100000,0x92100000=0,0x92100608=0
// ppcdiff-run: PPC_POKE=0x8040507C=0x92100000,0x92100000=0,0x92100608=0,a1+0x264=1,a1+0x404=0,a1+0x24c=0
extern "C" int fn_800A1EB0(char* o)
{
    if (!fn_80202138(o))
        return 0;
    fn_80207D58(o, lbl_8035A474, 0);
    int missing = 0;
    // bone indices directly followed by the missing flags, as in the original frame
    struct Found { U8 bones[16]; S32 gone[15]; };
    PORT_TEMP0(Found, fd);
    U8* bones = fd.bones;
    S32* gone = fd.gone;
    char name[24];
    F(S32, o, 0x440) = 0;
    do {
        fn_8018E650(name, lbl_8035A47C, F(S32, o, 0x440) + 1);
        fn_8023B958(o, name, &bones[F(S32, o, 0x440)]);
        int i = F(S32, o, 0x440);
        gone[i] = 0;
        if (bones[i] == 0xff) {
            fn_8018E650(name, lbl_8035A484, i + 1);
            fn_8023B958(o, name, &bones[F(S32, o, 0x440)]);
            i = F(S32, o, 0x440);
            if (bones[i] == 0xff)
                break;
            missing++;
            gone[i] = 1;
        }
        F(S32, o, 0x440) = F(S32, o, 0x440) + 1;
    } while (F(S32, o, 0x440) <= 14);
    int n = F(S32, o, 0x440);
    if (n == 0)
        return 0;
    F(S32, o, 0x578) = 0;
    if (n == 15)
        F(S32, o, 0x578) = 1;
    char* tab = lbl_8040507C + F(S32, o, 0x578) * 0x608;
    F(GP(char), o, 0x57c) = tab;
    if (F(S32, tab, 0) == 0) {
        F(S32, tab, 0) = 1;
        for (int i = 0; i < F(S32, o, 0x440); i++) {
            F(U8, F(GP(char), o, 0x57c), 4 + i) = bones[i];
            void* m = fn_8023B9D0(o, F(U8, F(GP(char), o, 0x57c), 4 + i));
            fn_802AE4D8(m, F(GP(char), o, 0x57c) + 0x14 + i * 0x40);
            char* t = F(GP(char), o, 0x57c);
            Vec3f v = fn_8023BAB8(o, F(U8, t, 4 + i));
            F(F32, t, 0x3d4 + i * 0xc) = v.x;
            F(F32, t, 0x3d8 + i * 0xc) = v.y;
            F(F32, t, 0x3dc + i * 0xc) = v.z;
        }
    }
    if (F(S32, o, 0x24c) == 0) {
        F(S32, o, 0x250) = 1;
        fn_8020B34C(o);
    }
    F(F32, o, 0x64) = 0.0f;
    F(F32, o, 0x68) = 0.0f;
    F(F32, o, 0x6c) = 0.0f;
    F(F32, o, 0x70) = 0.0f;
    F(F32, o, 0x74) = 0.0f;
    F(F32, o, 0x78) = 0.0f;
    F(S32, o, 0x414) = 0;
    F(S32, o, 0x410) = 0;
    F(F32, o, 0x40c) = 0.0f;
    F(F32, o, 0x584) = 1.0f;
    F(F32, o, 0x580) = 0.0f;
    if (F(S32, o, 0x264) != 0) {
        fn_801E1DFC(lbl_803D55F4);
        fn_801E1E00(lbl_803D55F4, lbl_8035A494);
        if (F(S32, o, 0x404) == 0) {
            float v = fn_801E1E30(lbl_803D55F4, lbl_803552A0, lbl_8035A4AC);
            if (v != 3.39e38f) {
                float a = v * lbl_80406F88;
                F(F32, o, 0x2a4) = a;
                float s = fn_8018D424(a);
                float c = fn_8018D25C(a);
                F(F32, o, 0x40) = c;
                F(F32, o, 0x60) = c;
                F(F32, o, 0x48) = -s;
                F(F32, o, 0x50) = 1.0f;
                F(F32, o, 0x58) = s;
                F(F32, o, 0x5c) = 0.0f;
                F(F32, o, 0x44) = 0.0f;
                F(F32, o, 0x4c) = 0.0f;
                F(F32, o, 0x54) = 0.0f;
            }
        }
        float sag = fn_801E1E30(lbl_803D55F4, lbl_8035A4B8, lbl_8035A4D0);
        if (sag != 3.39e38f) {
            F(F32, o, 0x584) = sag;
            F(F32, o, 0x580) = (sag - 1.0f) * 20.0f;
        }
    }
    F(F32, o, 0x444) = F(S32, o, 0x578) == 1 ? 21.0f : 15.0f;
    float sx = fn_8018D424(F(F32, o, 0x2a4)) * F(F32, o, 0x444);
    float cz = fn_8018D25C(F(F32, o, 0x2a4));
    F(F32, o, 0x418) = F(F32, o, 0x34);
    F(F32, o, 0x41c) = F(F32, o, 0x38);
    F(F32, o, 0x420) = F(F32, o, 0x3c);
    cz = cz * F(F32, o, 0x444);
    F(F32, o, 0x424) = F(F32, o, 0x34) + sx;
    F(F32, o, 0x428) = F(F32, o, 0x38) + 0.0f;
    F(F32, o, 0x42c) = F(F32, o, 0x3c) + cz;
    float dx = F(F32, o, 0x424) - F(F32, o, 0x418);
    float dz = F(F32, o, 0x42c) - F(F32, o, 0x420);
    // the span in the frame of lbl_803D60B8 (height dropped)
    F(F32, o, 0x430) = dx * lbl_803D60B8[0] + Mulf(dz, lbl_803D60B8[6]);
    F(F32, o, 0x434) = dx * lbl_803D60B8[1] + Mulf(dz, lbl_803D60B8[7]);
    F(F32, o, 0x438) = dx * lbl_803D60B8[2] + Mulf(dz, lbl_803D60B8[8]);
    float az = F(F32, o, 0x42c) - F(F32, o, 0x420);
    float ax = F(F32, o, 0x424) - F(F32, o, 0x418);
    float yaw;
    if (az == 0.0f) {
        if (ax == 0.0f)
            yaw = 0.0f;
        else if (OLe(ax, 0.0f))
            yaw = -lbl_80406F68 * 0.5f;
        else
            yaw = lbl_80406F68 * 0.5f;
    } else
        yaw = fn_8018C24C(ax, az);
    F(F32, o, 0x43c) = yaw;
    for (int k = 0; k < 2; k++) {
        char* e = o + 0x448 + k * 0x90;
        float len = F(F32, o, 0x444);
        F(F32, e, 0x00) = 0.0f;
        F(F32, e, 0x04) = 0.0f;
        F(F32, e, 0x08) = 0.0f;
        F(F32, e, 0x24) = 0.0f;
        F(F32, e, 0x2c) = len;
        F(F32, e, 0x28) = 0.0f;
        // quarter points of the cable, lowered by 2
        F(F32, e, 0x0c) = 0.0f;
        F(F32, e, 0x10) = 0.0f;
        F(F32, e, 0x14) = 0.0f + Mulf(len, 0.25f);
        F(F32, e, 0x18) = 0.0f;
        F(F32, e, 0x1c) = 0.0f;
        F(F32, e, 0x20) = len + Mulf(0.0f - len, 0.25f);
        F(F32, e, 0x10) = F(F32, e, 0x10) - 2.0f;
        F(F32, e, 0x1c) = F(F32, e, 0x1c) - 2.0f;
        for (int j = 0; j < 2; j++) {
            F(F32, e, 0x30 + j * 4) = fn_800A43A0(o, j);
            float x, y, z;
            if (j == 0) {
                x = F(F32, e, 0x0c) - F(F32, e, 0x00);
                y = F(F32, e, 0x10) - F(F32, e, 0x04);
                z = F(F32, e, 0x14) - F(F32, e, 0x08);
            } else {
                x = F(F32, e, 0x18) - F(F32, e, 0x24);
                y = F(F32, e, 0x1c) - F(F32, e, 0x28);
                z = F(F32, e, 0x20) - F(F32, e, 0x2c);
            }
            F(F32, e, 0x38 + j * 4) = fn_8018CF54(Mulf(x, x) + Mulf(y, y) + Mulf(z, z));
            float w = F(F32, e, 0x30 + j * 4);
            F(F32, e, 0x48 + j * 4) = 0.0f;
            F(F32, e, 0x60 + j * 4) = w;
            F(F32, e, 0x40 + j * 4) = w;
            F(F32, e, 0x50 + j * 4) = F(F32, e, 0x38 + j * 4);
            F(F32, e, 0x68 + j * 4) = F(F32, e, 0x38 + j * 4);
            F(F32, e, 0x58 + j * 4) = 0.0f;
        }
    }
    F(F32, o, 0x568) = 0.0f;
    F(F32, o, 0x56c) = 0.0f;
    memset(o + 0x594, 0, 0xe0);
    memset(o + 0x674, 0, 0xf0);
    F(GP(char), o, 0x66c) = o + 0x674;
    Ident(o + 0x594);
    Ident(o + 0x674);
    float whole[6], board[6];
    whole[0] = -0.1f; whole[1] = -1.5f; whole[2] = -1.0f;
    whole[3] = 0.1f;  whole[4] = 1.5f;  whole[5] = 1.0f;
    board[0] = -0.1f; board[1] = -0.75f; board[2] = 0.5f;
    board[3] = 0.1f;  board[4] = 0.75f;  board[5] = 3.5f;
    fn_8025145C(o, F(S32, o, 0x440) - missing + 1);
    for (int i = 0; i < F(S32, o, 0x440); i++) {
        if (gone[i] == 0)
            fn_8025155C(o, fn_8023B9D0(o, F(U8, F(GP(char), o, 0x57c), 4 + i)), board);
    }
    fn_8025155C(o, o + 0x594, whole);
    fn_80251C28(o);
    ((Bridge*)o)->Enable(1);
    fn_800A2B4C(o, 0, lbl_8035A4D4);
    fn_800A2B4C(o, 1, lbl_8035A4DC);
    F(S32, o, 0x590) = 0;
    for (int r = 0; r < 2; r++) {
        char* rail = F(GP(char), o, 0x588 + r * 4);
        if (rail)
            F(S32, o, 0x590) = F(S32, rail, 8);
    }
    if (F(S32, o, 0x590) != 0)
        fn_800A2D9C(o);
    F(U32, o, 0x768) = F(U32, o, 0x768) | 0xa0000000u;
    ((Bridge*)o)->Place();
    ((Bridge*)o)->Refresh();
    F(U32, o, 0x768) = F(U32, o, 0x768) & 0x7fffffffu;
    return 1;
}
