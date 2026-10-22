#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
#include "game/fcmp.h"
extern "C" {
extern char* lbl_80404F64;
extern char* lbl_80404EDC;
extern S32 lbl_80405BD8, lbl_80405BDC;
extern char* lbl_8040596C;
extern char* lbl_80405788;
extern char* lbl_80405780;
extern S32 lbl_803D525C[];
extern char lbl_803D53E4[];
extern char lbl_8035D79C[], lbl_8035D7B4[], lbl_8035D7C8[], lbl_8035D7D8[], lbl_8035D7E8[], lbl_8035D7F0[], lbl_8035D7F8[], lbl_8035D800[];
extern char lbl_8035D808[], lbl_8035D818[], lbl_8035D830[], lbl_8035D838[], lbl_8035D844[], lbl_8035D854[], lbl_80354DC8[];
extern char lbl_8035D860[], lbl_8035D868[], lbl_8035D870[], lbl_8035D878[], lbl_8035D880[], lbl_8035D888[], lbl_8035D88C[];
void* fn_801CB364(void*, const char*, int, int);
int fn_802503A4(char*, void*);
int fn_8023B764(void* g, char* a, char* b, char* c, int v, int z, int w);
int fn_800862D4(char*, int);
void fn_80086358(char*, int);
int fn_8023B8C8(char*, int, int, int, int);
Vec3f fn_8023BAB8(char* o, int a);
int fn_802AF10C(char* tbl, char* out, char* name);
void* fn_801E18B4(void* mem, const char* name, char* node);   // object constructor
char* fn_802AF104(char*);
int fn_8020CD84(char* src, float* dst);   // in a1=9 out a2=9
void fn_802AF75C(char* o, Vec3f* out);    // out a2=3
void fn_802AF730(char* o, Vec3f* out);    // out a2=3
float fn_8018C020(float);
void fn_800EC160(char*);
void fn_800E86E0(char*);
void fn_800E88D0(char*, int);
void fn_800E930C(char*);
void fn_800E37E8(char*);
int fn_802F6EB4(char*, char*, float);
int fn_800EA674(char*);
void fn_800EA434(char*, int);
void fn_800EA494(char*, char*);
void fn_800EA584(char*, char*);
char* fn_8025D44C(char*, const char*);
int fn_801C0BD0(char*, char*, char*, float, float);
void fn_8008BA90(char*, char*);
int fn_801CE3A8(void*, const char*, int);
void fn_800E301C(char*);
float fn_8018CF54(float);          // sqrtf
float fn_8018D424(float);          // sinf
float fn_8018D25C(float);          // cosf
}
struct Ob { char pad[0x30]; VS8(a) VS8(b) VS1(c) virtual void V17(); VS2(d) virtual void V20(); };
struct M3 { F32 m[9]; };
static inline int Level() { return F(S32, F(char*, lbl_80404F64, 0x3a0), 4); }
static inline char* Player(unsigned i)
{
    char* G = lbl_80404F64;
    return i < F(U32, G, 0x3e4) ? F(char*, G, 0x3dc + i * 4) : 0;
}
static inline void Zero3(char* v)
{
    F(F32, v, 0) = 0.0f;
    F(F32, v, 8) = 0.0f;
    F(F32, v, 4) = 0.0f;
}
static inline void StV(char* p, const Vec3f& v)
{
    F(F32, p, 0) = v.x;
    F(F32, p, 4) = v.y;
    F(F32, p, 8) = v.z;
}
// rotation about Y into the 3x3 at m
static inline void RotY(char* m, float s, float c)
{
    F(F32, m, 0x00) = c;
    F(F32, m, 0x08) = -s;
    F(F32, m, 0x10) = 1.0f;
    F(F32, m, 0x18) = s;
    F(F32, m, 0x1c) = 0.0f;
    F(F32, m, 0x20) = c;
    F(F32, m, 0x04) = 0.0f;
    F(F32, m, 0x0c) = 0.0f;
    F(F32, m, 0x14) = 0.0f;
}
// x*a + y*b + z*c with the middle product rounded on its own, as the original does
static inline float Row3(float x, float a, float y, float b, float z, float c)
{
    volatile float t = y * b;
    float r = x * a + t;
    return z * c + r;
}
// m = m * t (3x3)
static inline void MulTo(char* m, const M3& t)
{
    M3 p;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            p.m[i * 3 + j] = F(F32, m, (i * 3 + 1) * 4) * t.m[3 + j] + F(F32, m, (i * 3) * 4) * t.m[j] + F(F32, m, (i * 3 + 2) * 4) * t.m[6 + j];
    for (int k = 0; k < 9; k++)
        F(F32, m, k * 4) = p.m[k];
}
// Glider/cart set-up: resources and script names, start transform (given, at the player, or origin), the four runner
// attachments (two sides x two ends: mount points, lengths and angles from the model nodes), suspension defaults, sounds.
struct Vec3f2 { Vec3f v[2]; };   // two points passed by address (guest temp)
extern "C" void fn_800E1F78(char* o, int unused, int cfg, int owner, F32* pos, int rider, float yaw)
{
    F(S32, o, 0x2c00) = 0;
    F(S32, o, 0x434) = 0;
    F(S32, o, 0x2c08) = 0;
    F(S32, o, 0x2bfc) = 0;
    F(S32, o, 0x10) = F(S32, o, 0x10) | (lbl_80405BDC | lbl_80405BD8);
    fn_802503A4(o, fn_801CB364(lbl_803D53E4, lbl_8035D79C, 0, 0));
    fn_8023B764(o, lbl_8035D7B4, lbl_8035D7C8, lbl_8035D7D8, 0xffff, 0, 0xffff);
    if (rider != 0) {
        F(S32, o, 0x2908) = rider;
        char* w = o + 0x2908;
        fn_800862D4(w, 0x3d);
        fn_800862D4(w, 0x4f);
        fn_800862D4(w, 0x50);
        if (Level() == 0x25)
            fn_80086358(w, 0x4f);
        else
            fn_80086358(w, 0x3d);
    }
    fn_8023B8C8(o, 0, 1, 1, 0);
    F(S32, o, 0x2ab8) = 1;
    F(S32, o, 0x2ae4) = 0;
    Zero3(o + 0x2abc);
    F(S32, o, 0x2ad4) = 0;
    F(F32, o, 0x2ac8) = 1.0f;
    F(S32, o, 0x420) = lbl_803D525C[0];
    F(S32, o, 0x42c) = owner;
    F(S32, o, 0x430) = owner != 0;
    char* M = o + 0x40;
    if (pos != 0) {
        F(F32, o, 0x34) = pos[0];
        F(F32, o, 0x38) = pos[1];
        F(F32, o, 0x3c) = pos[2];
        float s = fn_8018D424(yaw);
        float c = fn_8018D25C(yaw);
        RotY(M, s, c);
    } else if (F(U32, o, 0x2adc) <= 1) {
        Vec3f p = fn_8023BAB8(Player(F(U32, o, 0x2adc)), 0);
        StV(o + 0x34, p);
        float a = F(F32, Player(F(U32, o, 0x2adc)), 0x36c);
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        RotY(M, s, c);
    } else {
        Zero3(o + 0x34);
        float s = fn_8018D424(0.0f);
        float c = fn_8018D25C(0.0f);
        RotY(M, s, c);
    }
    Zero3(o + 0x64);
    Zero3(o + 0x70);
    ((Ob*)o)->V20();
    ((Ob*)o)->V17();
    for (int k = 0; k < 3; k++)
        F(F32, o, 0x28c8 + k * 4) = F(F32, o, 0x34 + k * 4);
    for (int k = 0; k < 9; k++)
        F(F32, o, 0x28d4 + k * 4) = F(F32, M, k * 4);
    char* node = F(char*, F(char*, o, 0x80), 0xc);
    fn_802AF10C(node, o + 0x5c8, lbl_8035D7E8);
    fn_802AF10C(node, o + 0xe74, lbl_8035D7F0);
    fn_802AF10C(node, o + 0x1728, lbl_8035D7F8);
    fn_802AF10C(node, o + 0x1fd4, lbl_8035D800);
    F(void*, o, 0x28f8) = fn_801E18B4(operator new(0x44), lbl_80354DC8, node);
    F(F32, o, 0x28fc) = 0.0f;
    F(F32, o, 0x2900) = 1.0f;
    F(F32, o, 0x2904) = 0.0f;
    char* body = F(char*, F(char*, o, 0x5c8), 0xc0);
    if (body == 0) {
        for (int k = 0; k < 9; k++)
            F(F32, o, 0x590 + k * 4) = (k % 4 == 0) ? 1.0f : 0.0f;
        Zero3(o + 0x5b4);
    } else {
        char* m = fn_802AF104(body);
        float tx = F(F32, m, 0x30), ty = F(F32, m, 0x34), tz = F(F32, m, 0x38);
        F(F32, o, 0x5b4) = tx;
        F(F32, o, 0x5b8) = ty;
        F(F32, o, 0x5bc) = tz;
        m = fn_802AF104(body);
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                F(F32, o, 0x590 + (i * 3 + j) * 4) = F(F32, m, i * 0x10 + j * 4);
        PORT_TEMP0(M3, inv);
        if (fn_8020CD84(o + 0x590, inv.m)) {
            for (int k = 0; k < 9; k++)
                F(F32, o, 0x590 + k * 4) = inv.m[k];
        }
    }
    for (int side = 0; side < 2; side++) {
        int off = side * 0x1160;
        PORT_TEMP0(Vec3f2, P);
        float ang[2];
        for (int j = 0; j < 2; j++) {
            PORT_TEMP0(Vec3f, Q);
            fn_802AF75C(F(char*, o, 0x5c8 + off + j * 0x8ac), &P.v[j]);
            fn_802AF730(F(char*, o, 0x5c8 + off + j * 0x8ac), &Q);
            float dx = Q.x - P.v[j].x, dy = Q.y - P.v[j].y, dz = Q.z - P.v[j].z;
            float inv = 1.0f / fn_8018CF54(dx * dx + dy * dy + dz * dz);
            ang[j] = fn_8018C020(dy * inv);
        }
        P.v[0].x = (P.v[0].x - P.v[1].x) * 0.5f;
        P.v[0].y = (P.v[0].y + P.v[1].y) * 0.5f;
        P.v[0].z = (P.v[0].z + P.v[1].z) * 0.5f;
        ang[0] = (ang[0] + ang[1]) * 0.5f;
        P.v[1].x = -P.v[0].x;
        P.v[1].y = P.v[0].y;
        P.v[1].z = P.v[0].z;
        ang[1] = -ang[0];
        float h = P.v[0].y;
        F(F32, o, 0x5c0 + off) = h / fn_8018D25C(ang[0]);
        for (int k = 0; k < 2; k++) {
            float a = ang[k];
            float s = fn_8018D424(a);
            float c = fn_8018D25C(a);
            float len = -F(F32, o, 0x5c0 + off);
            M3 r;
            r.m[0] = c; r.m[1] = s; r.m[2] = 0.0f;
            r.m[3] = -s; r.m[4] = c; r.m[5] = 0.0f;
            r.m[6] = 0.0f; r.m[7] = 0.0f; r.m[8] = 1.0f;
            float vx = 0.0f, vz = 0.0f;
            float tx = Row3(vx, r.m[0], len, r.m[3], vz, r.m[6]);
            float ty = Row3(vx, r.m[1], len, r.m[4], vz, r.m[7]);
            float tz = Row3(vx, r.m[2], len, r.m[5], vz, r.m[8]);
            char* e = o + 0x5cc + off + k * 0x8ac;
            float wx = P.v[k].x + tx, wy = P.v[k].y + ty, wz = P.v[k].z + tz;
            F(F32, e, 0x4c) = wx;
            F(F32, e, 0x50) = wy;
            F(F32, e, 0x54) = wz;
            for (int q = 0; q < 9; q++)
                F(F32, e, 0x58 + q * 4) = r.m[q];
            fn_800EC160(e);
            if (side == 0) {
                for (int q = 0; q < 9; q++)
                    F(F32, o, 0x2880 + k * 0x24 + q * 4) = r.m[q];
            }
        }
        char* a0 = o + 0xe50 + off;
        F(F32, a0, 0x00) = 0.0f; F(F32, a0, 0x04) = 0.0f; F(F32, a0, 0x08) = -1.0f;
        F(F32, a0, 0x0c) = 0.0f; F(F32, a0, 0x10) = 1.0f; F(F32, a0, 0x14) = 0.0f;
        F(F32, a0, 0x18) = 1.0f; F(F32, a0, 0x1c) = 0.0f; F(F32, a0, 0x20) = 0.0f;
        char* a1 = o + 0x16fc + off;
        F(F32, a1, 0x00) = 0.0f; F(F32, a1, 0x04) = 0.0f; F(F32, a1, 0x08) = 1.0f;
        F(F32, a1, 0x0c) = 0.0f; F(F32, a1, 0x10) = 1.0f; F(F32, a1, 0x14) = 0.0f;
        F(F32, a1, 0x18) = -1.0f; F(F32, a1, 0x1c) = 0.0f; F(F32, a1, 0x20) = 0.0f;
    }
    char* w = o + 0x438;
    fn_800E86E0(w);
    fn_800E88D0(w, cfg);
    fn_800E930C(w);
    if (F(S32, lbl_80404EDC, 0x118) == 7) {
        F(F32, o, 0x440) = 1.8f;
        F(F32, o, 0x444) = 1.6f;
        F(F32, o, 0x43c) = 2.2f;
    }
    fn_800E37E8(o);
    F(F32, o, 0x58c) = 0.0f;
    F(F32, o, 0x578) = 0.0f;
    F(F32, o, 0x57c) = 0.0f;
    F(F32, o, 0x580) = 0.0f;
    F(F32, o, 0x584) = 0.0f;
    F(F32, o, 0x588) = 0.0f;
    if (F(U8, o, 0x550) != 0)
        fn_802F6EB4(lbl_8040596C, o + 0x550, 0.5f);
    for (int side = 0; side < 2; side++) {
        for (int j = 0; j < 2; j++) {
            char* e = o + 0x5cc + side * 0x1160 + j * 0x8ac;
            F(F32, e, 0x3c) = 1.0f;
            F(F32, e, 0x34) = 10.0f;
            F(F32, e, 0x38) = 690.0f;
            float t = 0.0f;
            if (!OLe(t, 1.0f))
                t = 1.0f;
            float v = t * 690.0f + 10.0f;
            F(F32, e, 0x9c) = v;
            F(F32, e, 0xa0) = 1.0f * v;
            fn_800EA674(e);
            fn_800EA434(e, 0);
            fn_800EA494(e, lbl_8035D808);
            fn_800EA584(e, lbl_8035D818);
        }
    }
    F(S32, o, 0x2ad0) = 0;
    Zero3(o + 0x2ae8);
    Zero3(o + 0x2b1c);
    Zero3(o + 0x2b28);
    Zero3(o + 0x2b34);
    {
        float s = fn_8018D424(1.5f);
        float c = fn_8018D25C(1.5f);
        M3 t;
        t.m[0] = c; t.m[1] = 0.0f; t.m[2] = -s;
        t.m[3] = 0.0f; t.m[4] = 1.0f; t.m[5] = 0.0f;
        t.m[6] = s; t.m[7] = 0.0f; t.m[8] = c;
        MulTo(M, t);
    }
    F(char*, o, 0x2af8) = fn_8025D44C(lbl_80405788, lbl_8035D830);
    fn_801C0BD0(lbl_8035D838, o, o + 0x2afc, 0.0f, 0.0f);
    F(S32, o, 0x2b00) = 0;
    F(S32, o, 0x2b14) = -1;
    for (int k = 3; k >= 0; k--)
        F(S32, o, 0x2b04 + k * 4) = -1;
    fn_8008BA90(lbl_8035D844, o + 0x2b40);
    if (F(S32, o, 0x2b40) == 0)
        fn_8008BA90(lbl_8035D854, o + 0x2b40);
    if (F(S32, o, 0x2adc) == 1) {
        char* G = lbl_80404F64;
        Vec3f A = fn_8023BAB8(F(S32, G, 0x3e4) != 0 ? F(char*, G, 0x3dc) : 0, 0);
        G = lbl_80404F64;
        Vec3f B = fn_8023BAB8(1u < F(U32, G, 0x3e4) ? F(char*, G, 0x3e0) : 0, 0);
        Vec3f mid((A.x - B.x) * 0.5f + B.x, (A.y - B.y) * 0.5f + B.y, (A.z - B.z) * 0.5f + B.z);
        StV(lbl_80404F64 + 0x26d4, mid);
    }
    F(S32, o, 0x2b58) = fn_801CE3A8(lbl_80405780, lbl_8035D860, -1);
    F(S32, o, 0x2b5c) = fn_801CE3A8(lbl_80405780, lbl_8035D868, -1);
    F(S32, o, 0x2b60) = fn_801CE3A8(lbl_80405780, lbl_8035D870, -1);
    F(S32, o, 0x2b64) = fn_801CE3A8(lbl_80405780, lbl_8035D878, -1);
    F(S32, o, 0x2b68) = fn_801CE3A8(lbl_80405780, lbl_8035D880, -1);
    F(S32, o, 0x2b70) = fn_801CE3A8(lbl_80405780, lbl_8035D888, -1);
    F(S32, o, 0x2b6c) = fn_801CE3A8(lbl_80405780, lbl_8035D88C, -1);
    F(S32, o, 0x2bc0) = 0;
    F(S32, o, 0x2bc4) = 1;
    F(S32, o, 0x2bc8) = 0;
    fn_800E301C(o);
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a5=0,a6=0,a4=0 PPC_RET=fn_8020CD84=1,fn_802AF104=0x926c0000 PPC_POKE=a1+0x2adc=1,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=3,0x926303e4=0,0x926303dc=0x92650000,0x926303e0=0x92660000,0x80404EDC=0x92680000,0x92680118=7,a1+0x5c8=0x92690000,0x926900c0=0x926a0000,a1+0x550=0x41000000,a1+0x2b40=0,a1+0x80=0x926b0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a5=0x92700000,a6=0x92710000,a4=0 PPC_RET=fn_8020CD84=1,fn_802AF104=0x926c0000 PPC_POKE=a1+0x2adc=1,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=37,0x926303e4=1,0x926303dc=0x92650000,0x926303e0=0x92660000,0x80404EDC=0x92680000,0x92680118=2,a1+0x5c8=0x92690000,0x926900c0=0,a1+0x550=0,a1+0x2b40=0,a1+0x80=0x926b0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a5=0,a6=0x92710000,a4=0 PPC_RET=fn_8020CD84=0,fn_802AF104=0x926c0000 PPC_POKE=a1+0x2adc=5,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=3,0x926303e4=2,0x926303dc=0x92650000,0x926303e0=0x92660000,0x80404EDC=0x92680000,0x92680118=2,a1+0x5c8=0x92690000,0x926900c0=0x926a0000,a1+0x550=0,a1+0x2b40=1,a1+0x80=0x926b0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a5=0,a6=0x92710000,a4=7 PPC_RET=fn_8020CD84=0,fn_802AF104=0x926c0000 PPC_POKE=a1+0x2adc=1,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=3,0x926303e4=2,0x926303dc=0x92650000,0x926303e0=0x92660000,0x80404EDC=0x92680000,0x92680118=2,a1+0x5c8=0x92690000,0x926900c0=0x926a0000,a1+0x550=0x41000000,a1+0x2b40=1,a1+0x80=0x926b0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a5=0x92700000,a6=0,a4=0 PPC_RET=fn_8020CD84=0,fn_802AF104=0x926c0000 PPC_POKE=a1+0x2adc=1,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=37,0x926303e4=2,0x926303dc=0x92650000,0x926303e0=0x92660000,0x80404EDC=0x92680000,0x92680118=7,a1+0x5c8=0x92690000,0x926900c0=0,a1+0x550=0x41000000,a1+0x2b40=1,a1+0x80=0x926b0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a5=0x92700000,a6=0x92710000,a4=7 PPC_RET=fn_8020CD84=1,fn_802AF104=0x926c0000 PPC_POKE=a1+0x2adc=0,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=3,0x926303e4=0,0x926303dc=0x92650000,0x926303e0=0x92660000,0x80404EDC=0x92680000,0x92680118=2,a1+0x5c8=0x92690000,0x926900c0=0,a1+0x550=0,a1+0x2b40=1,a1+0x80=0x926b0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a5=0,a6=0,a4=0 PPC_RET=fn_8020CD84=0,fn_802AF104=0x926c0000 PPC_POKE=a1+0x2adc=0,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=3,0x926303e4=2,0x926303dc=0x92650000,0x926303e0=0x92660000,0x80404EDC=0x92680000,0x92680118=2,a1+0x5c8=0x92690000,0x926900c0=0,a1+0x550=0,a1+0x2b40=1,a1+0x80=0x926b0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a5=0,a6=0,a4=7 PPC_RET=fn_8020CD84=1,fn_802AF104=0x926c0000 PPC_POKE=a1+0x2adc=1,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=3,0x926303e4=2,0x926303dc=0x92650000,0x926303e0=0x92660000,0x80404EDC=0x92680000,0x92680118=2,a1+0x5c8=0x92690000,0x926900c0=0,a1+0x550=0,a1+0x2b40=1,a1+0x80=0x926b0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a5=0,a6=0x92710000,a4=7 PPC_RET=fn_8020CD84=1,fn_802AF104=0x926c0000 PPC_POKE=a1+0x2adc=5,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=3,0x926303e4=2,0x926303dc=0x92650000,0x926303e0=0x92660000,0x80404EDC=0x92680000,0x92680118=7,a1+0x5c8=0x92690000,0x926900c0=0x926a0000,a1+0x550=0x41000000,a1+0x2b40=0,a1+0x80=0x926b0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a5=0x92700000,a6=0x92710000,a4=0 PPC_RET=fn_8020CD84=1,fn_802AF104=0x926c0000 PPC_POKE=a1+0x2adc=1,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=37,0x926303e4=2,0x926303dc=0x92650000,0x926303e0=0x92660000,0x80404EDC=0x92680000,0x92680118=2,a1+0x5c8=0x92690000,0x926900c0=0,a1+0x550=0x41000000,a1+0x2b40=0,a1+0x80=0x926b0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a5=0x92700000,a6=0x92710000,a4=7 PPC_RET=fn_8020CD84=1,fn_802AF104=0x926c0000 PPC_POKE=a1+0x2adc=1,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=3,0x926303e4=2,0x926303dc=0x92650000,0x926303e0=0x92660000,0x80404EDC=0x92680000,0x92680118=7,a1+0x5c8=0x92690000,0x926900c0=0,a1+0x550=0,a1+0x2b40=1,a1+0x80=0x926b0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a5=0x92700000,a6=0x92710000,a4=7 PPC_RET=fn_8020CD84=0,fn_802AF104=0x926c0000 PPC_POKE=a1+0x2adc=1,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=3,0x926303e4=1,0x926303dc=0x92650000,0x926303e0=0x92660000,0x80404EDC=0x92680000,0x92680118=2,a1+0x5c8=0x92690000,0x926900c0=0x926a0000,a1+0x550=0x41000000,a1+0x2b40=1,a1+0x80=0x926b0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a5=0,a6=0,a4=0 PPC_RET=fn_8020CD84=0,fn_802AF104=0x926c0000 PPC_POKE=a1+0x2adc=1,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=37,0x926303e4=2,0x926303dc=0x92650000,0x926303e0=0x92660000,0x80404EDC=0x92680000,0x92680118=7,a1+0x5c8=0x92690000,0x926900c0=0x926a0000,a1+0x550=0,a1+0x2b40=1,a1+0x80=0x926b0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a5=0x92700000,a6=0x92710000,a4=7 PPC_RET=fn_8020CD84=0,fn_802AF104=0x926c0000 PPC_POKE=a1+0x2adc=1,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=3,0x926303e4=1,0x926303dc=0x92650000,0x926303e0=0x92660000,0x80404EDC=0x92680000,0x92680118=7,a1+0x5c8=0x92690000,0x926900c0=0x926a0000,a1+0x550=0,a1+0x2b40=1,a1+0x80=0x926b0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a5=0,a6=0,a4=0 PPC_RET=fn_8020CD84=1,fn_802AF104=0x926c0000 PPC_POKE=a1+0x2adc=1,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=3,0x926303e4=1,0x926303dc=0x92650000,0x926303e0=0x92660000,0x80404EDC=0x92680000,0x92680118=2,a1+0x5c8=0x92690000,0x926900c0=0x926a0000,a1+0x550=0,a1+0x2b40=1,a1+0x80=0x926b0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a5=0x92700000,a6=0x92710000,a4=7 PPC_RET=fn_8020CD84=0,fn_802AF104=0x926c0000 PPC_POKE=a1+0x2adc=5,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=3,0x926303e4=2,0x926303dc=0x92650000,0x926303e0=0x92660000,0x80404EDC=0x92680000,0x92680118=2,a1+0x5c8=0x92690000,0x926900c0=0x926a0000,a1+0x550=0x41000000,a1+0x2b40=0,a1+0x80=0x926b0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a5=0,a6=0,a4=0 PPC_RET=fn_8020CD84=0,fn_802AF104=0x926c0000 PPC_POKE=a1+0x2adc=5,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=3,0x926303e4=1,0x926303dc=0x92650000,0x926303e0=0x92660000,0x80404EDC=0x92680000,0x92680118=7,a1+0x5c8=0x92690000,0x926900c0=0x926a0000,a1+0x550=0x41000000,a1+0x2b40=1,a1+0x80=0x926b0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a5=0x92700000,a6=0,a4=7 PPC_RET=fn_8020CD84=0,fn_802AF104=0x926c0000 PPC_POKE=a1+0x2adc=1,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=37,0x926303e4=0,0x926303dc=0x92650000,0x926303e0=0x92660000,0x80404EDC=0x92680000,0x92680118=7,a1+0x5c8=0x92690000,0x926900c0=0x926a0000,a1+0x550=0,a1+0x2b40=0,a1+0x80=0x926b0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a5=0,a6=0x92710000,a4=7 PPC_RET=fn_8020CD84=1,fn_802AF104=0x926c0000 PPC_POKE=a1+0x2adc=1,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=37,0x926303e4=2,0x926303dc=0x92650000,0x926303e0=0x92660000,0x80404EDC=0x92680000,0x92680118=7,a1+0x5c8=0x92690000,0x926900c0=0,a1+0x550=0x41000000,a1+0x2b40=0,a1+0x80=0x926b0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a5=0,a6=0x92710000,a4=0 PPC_RET=fn_8020CD84=0,fn_802AF104=0x926c0000 PPC_POKE=a1+0x2adc=1,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=37,0x926303e4=0,0x926303dc=0x92650000,0x926303e0=0x92660000,0x80404EDC=0x92680000,0x92680118=7,a1+0x5c8=0x92690000,0x926900c0=0,a1+0x550=0,a1+0x2b40=1,a1+0x80=0x926b0000
