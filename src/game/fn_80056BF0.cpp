#include "port/types.h"
// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
// Pad state returned by the pad manager (connected flag +0xdc, sticks +0x9c..+0xa8, buttons).
struct PadState { char p0[0x2c]; S32 b2c; char p1[4]; S32 b34; char p2[0xc]; S32 b44; char p3[4];
                  S32 b4c; char p4[4]; S32 b54; char p5[0x44]; F32 ly; F32 lx; F32 ry; F32 rx;
                  char p6[0x30]; S32 connected; };
struct PadMgr {
    virtual void s0();
    virtual void Update();                 // +0x10
    virtual void Update2();                // +0x18
    virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual PadState* Pad();               // +0x68
};
extern "C" {
extern GP(PadMgr) lbl_804055C4;
extern char lbl_804048C0[], lbl_804048B0[];
extern char lbl_803D525C[];              // game clock
extern unsigned char lbl_803D6C40;       // fixed frame length (1/60 s units)
extern char lbl_803C5544[];              // scene (sound bank at +0xc)
extern GP(char) lbl_803C56B8;               // animated model
extern char lbl_803C564C[];              // music stream
extern Vec3f lbl_803C5710;               // camera path point
extern F32 lbl_803C5554[16];           // camera matrix
extern Vec3f lbl_803C578C;               // camera eye
extern Vec3f lbl_803C5798, lbl_803C57A4; // light pair
extern F32 lbl_803C57BC[];             // fade colour
extern Vec3f lbl_803D6148;               // eye offset
extern S32 lbl_80404F44, lbl_80404F40;
extern S32 lbl_80404F1C, lbl_80404F20, lbl_80404F24, lbl_80404F28, lbl_80404F2C;   // sound handles
extern unsigned char lbl_80404F30, lbl_80404F31;   // sound ids
extern S32 lbl_80404F0C, lbl_80404F10;
extern F32 lbl_80404F34, lbl_80404F38, lbl_80404F3C;
extern U32 lbl_804063A8;
extern F32 lbl_804063B0, lbl_804063AC;
extern S32 lbl_804063B4, lbl_804063B8, lbl_804063BC, lbl_804063C0, lbl_804063C4, lbl_804063DC;
extern F32 lbl_804063C8, lbl_804063CC, lbl_804063D4, lbl_804063D8;
extern F32 lbl_80405BB4, lbl_80405BB8;
extern F32 lbl_80406F68;               // pi
extern F32 lbl_80406F88;
extern GP(char) lbl_804063A0;
extern GP(char) lbl_804063A4;
extern GP(void) lbl_80406400;
extern char lbl_80350008[], lbl_80350010[], lbl_8035001C[], lbl_80350028[], lbl_80350034[],
    lbl_80350040[];
char* fn_8019C594(void);                 // current game state; returns &lbl_804048C0
unsigned fn_801BC6C4(void);              // milliseconds
void fn_802AF10C(char*, S32*, const char*);
void fn_802AF19C(char*, unsigned char*, const char*);
Vec3f fn_80057E20(float);                // point on the camera path
float fn_8018CF54(float);                // sqrtf
float fn_8018C24C(float, float);         // atan2f
float fn_8018D424(float);                // sinf
float fn_8018D25C(float);                // cosf
int fn_802AFFB4(char*);
void fn_802AF658(char*, int, Vec3f*);    // out a3=3
void fn_8028C858(int);
void fn_8028D774(const char*, Vec3f*, int, int, int, int, int, int, int, int, float, float, float, float);
void fn_8000FBA0(F32*, const F32*);  // 4x4 matrix copy
void fn_802AD470(int, float);
void fn_802935D0(int);
void fn_80293654(int);
void fn_802A6700(char*, int, int, int, int);
void fn_802B0D6C(char*, int, int);
void fn_8028AE7C(char*, Vec3f*);
void fn_8029F9D8(int);
void fn_80057DDC(void);
void fn_80299138(int, void (*)(void), int);
void fn_802D24B4(void);
void fn_802D2A60(void*);
void fn_802D2420(void);
void fn_8028DC5C(void);
void fn_80299188(void);
void fn_80299160(int);
}
static inline float Atan2(float y, float x)
{
    float z = 0.0f;
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(y, x);
}

// Front-end scene tick (only while the front-end state is current): advance the game clock,
// load the scene's sounds once, move the camera along its path (speed 0.05/0.1 or the set rate,
// pitch/yaw from the path tangent into lbl_803C5554), switch the music bed when the stream
// reaches the next loop point, orbit the eye with the left stick (wobbling), trim sound pitches
// with the right stick / buttons, move the light pair while held, toggle the music variant,
// set the model's animation rate, update the listeners, run the fade, then render.
extern "C" void fn_80056BF0(void)
{
    if (fn_8019C594() != lbl_804048C0) return;
    lbl_804055C4->Update();
    lbl_804055C4->Update2();
    float dt = 0.0f;
    if (lbl_80404F44) {
        if (!lbl_80404F40) {
            dt = (float)(fn_801BC6C4() - lbl_804063A8) * 0.001f;
            char* k = lbl_803D525C;
            unsigned now = fn_801BC6C4();
            F(U32, k, 4) = now;
            if (now < F(U32, k, 8)) F(U32, k, 8) = now;
            unsigned d = F(U32, k, 4) - F(U32, k, 8);
            F(U32, k, 8) = F(U32, k, 4);
            F(U32, k, 0xc) = d;
            if (d > F(U32, k, 0x48)) F(U32, k, 0xc) = F(U32, k, 0x48);
            switch (F(S32, k, 0x3c)) {
            case 0:
                F(U32, k, 0x10) = 0;
                if (F(S32, k, 0x44)) {
                    F(U32, k, 0x10) = (unsigned)((float)(int)lbl_803D6C40 * 16.666667f);
                    F(S32, k, 0x44) = 0;
                }
                break;
            case 1: F(U32, k, 0x10) = F(U32, k, 0xc) >> F(S32, k, 0x40); break;
            case 2: F(U32, k, 0x10) = F(U32, k, 0xc) << F(S32, k, 0x40); break;
            default: F(U32, k, 0x10) = F(U32, k, 0xc); break;
            }
            unsigned st = F(U32, k, 0x10);
            float fs = (float)st * 0.001f;
            float r = F(F32, k, 0x34) * fs + F(F32, k, 0x38) * F(F32, k, 0x28);
            int t18 = F(S32, k, 0x18);
            float t24 = F(F32, k, 0x24), t30 = F(F32, k, 0x30);
            F(S32, k, 0) += 1;
            F(S32, k, 0x18) = t18 + st;
            F(F32, k, 0x24) = t24 + fs;
            F(F32, k, 0x30) = t30 + r;
            lbl_804063B0 += dt;
            F(S32, k, 0x14) = t18;
            F(F32, k, 0x1c) = fs;
            F(F32, k, 0x20) = t24;
            F(F32, k, 0x28) = r;
            F(F32, k, 0x2c) = t30;
        }
        if (!lbl_80404F1C) {
            fn_802AF10C(F(GP(char), lbl_803C5544, 0xc), &lbl_80404F1C, lbl_80350008);
            fn_802AF10C(F(GP(char), lbl_803C5544, 0xc), &lbl_80404F20, lbl_80350010);
            fn_802AF10C(F(GP(char), lbl_803C5544, 0xc), &lbl_80404F24, lbl_8035001C);
            fn_802AF10C(F(GP(char), lbl_803C5544, 0xc), &lbl_80404F28, lbl_80350028);
            fn_802AF10C(F(GP(char), lbl_803C5544, 0xc), &lbl_80404F2C, lbl_80350034);
            fn_802AF19C(F(GP(char), lbl_803C5544, 0xc), &lbl_80404F30, lbl_80350010);
            fn_802AF19C(F(GP(char), lbl_803C5544, 0xc), &lbl_80404F31, lbl_8035001C);
        }
        // camera along the path
        if (lbl_804063C4) lbl_804063CC = lbl_804063C0 ? 0.1f : 0.05f;
        else lbl_804063CC = lbl_804063D4;
        float t = lbl_804063CC * dt + lbl_804063C8;
        lbl_804063C8 = t;
        if (t > 1.0f) t = 1.0f;
        lbl_804063C8 = t;
        Vec3f p = fn_80057E20(t);
        lbl_803C5710 = p;
        p = fn_80057E20(lbl_804063C8 + 0.01f);
        Vec3f d(p.x - lbl_803C5710.x, p.y - lbl_803C5710.y, p.z - lbl_803C5710.z);
        float pitch = Atan2(-d.y, fn_8018CF54(d.x * d.x + d.z * d.z));
        float yaw = Atan2(d.x, d.z);
        lbl_803C5710.z *= 0.3f;
        // music bed loop points
        int pos = fn_802AFFB4(lbl_803C564C);
        Vec3f v;
        if (lbl_804063B4) {
            if (pos < lbl_804063B8) lbl_804063B4 = 0;
        } else if (pos >= lbl_804063BC) {
            unsigned char id;
            if (lbl_804063BC == 7) {
                lbl_804063BC = 15;
                id = lbl_80404F31;
            } else {
                lbl_804063BC = 7;
                lbl_804063B4 = 1;
                id = lbl_80404F30;
            }
            fn_802AF658(F(GP(char), lbl_803C5544, 0xc), id, &v);
            v = Vec3f(v.x + lbl_803C5710.x, v.y + lbl_803C5710.y, v.z + lbl_803C5710.z);
            v.y -= 0.14f;
            fn_8028C858(0);
            fn_8028D774(lbl_80350040, &v, 0, 0, 0, 0, 0, -1, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f);
            fn_8028C858(1);
        }
        lbl_804063B8 = pos;
        // camera matrix: rotate about x by pitch, then about y by yaw, at the path point
        float s = fn_8018D424(pitch), c = fn_8018D25C(pitch);
        F32* M = lbl_803C5554;
        M[0] = 1.0f; M[1] = 0.0f; M[2] = 0.0f; M[3] = 0.0f;
        M[4] = 0.0f; M[5] = c; M[6] = s; M[7] = 0.0f;
        M[8] = 0.0f; M[9] = -s; M[10] = c; M[11] = 0.0f;
        M[12] = 0.0f; M[13] = 0.0f; M[14] = 0.0f; M[15] = 1.0f;
        float sy = fn_8018D424(yaw), cy = fn_8018D25C(yaw);
        float R[16];
        for (int i = 0; i < 4; i++) {
            R[i * 4 + 0] = M[i * 4 + 0] * cy + M[i * 4 + 2] * sy;
            R[i * 4 + 1] = M[i * 4 + 1];
            R[i * 4 + 2] = M[i * 4 + 0] * -sy + M[i * 4 + 2] * cy;
            R[i * 4 + 3] = i == 3 ? 1.0f : 0.0f;
        }
        fn_8000FBA0(M, R);
        M[12] = lbl_803C5710.x;
        M[13] = lbl_803C5710.y;
        M[14] = lbl_803C5710.z;
        if (lbl_803C5710.x < -2.6f) lbl_803C5710.x = -2.6f;
        if (lbl_803C5710.x > 2.6f) lbl_803C5710.x = 2.6f;
        v = lbl_803C5710;
        v.y += 0.5f;
        // pads
        float lx, ly, rx, ry;
        int b34, b2c, b44, b4c, b54;
        if (lbl_804055C4->Pad()) {
            PadState* q;
            q = lbl_804055C4->Pad(); lx = q->connected ? (float)q->lx : 0.0f;
            q = lbl_804055C4->Pad(); ly = q->connected ? (float)q->ly : 0.0f;
            q = lbl_804055C4->Pad(); rx = q->connected ? (float)q->rx : 0.0f;
            q = lbl_804055C4->Pad(); ry = q->connected ? (float)q->ry : 0.0f;
            b34 = lbl_804055C4->Pad()->b34;
            b2c = lbl_804055C4->Pad()->b2c;
            b44 = lbl_804055C4->Pad()->b44;
            lbl_804055C4->Pad();
            b4c = lbl_804055C4->Pad()->b4c;
            b54 = lbl_804055C4->Pad()->b54;
        } else {
            lx = ly = rx = ry = 0.0f;
            b34 = b2c = b44 = b4c = b54 = 0;
        }
        // eye orbit
        float vx = -lx * 1.2f;   // stick x 1.2 rounded first (the original never forms dt * 1.2)
        lbl_80405BB4 = dt * vx + lbl_80405BB4;
        if (lbl_80405BB4 < 0.0f) lbl_80405BB4 = 0.0f;
        else if (lbl_80405BB4 > lbl_80406F68) lbl_80405BB4 = lbl_80406F68;
        float vy = ly * 1.2f;
        lbl_80405BB8 = dt * vy + lbl_80405BB8;
        float wk = lbl_80406F88 * 5.0f;   // rounded before the product, as in the original
        float wob = wk * fn_8018D25C(lbl_804063B0 + lbl_804063B0);
        float a1 = lbl_80405BB4 + wob;
        float s1 = fn_8018D424(a1), c1 = fn_8018D25C(a1);
        float a2 = lbl_80405BB8 + wob;
        float A[9] = { 1.0f, 0.0f, 0.0f, 0.0f, c1, s1, 0.0f, -s1, c1 };
        float s2 = fn_8018D424(a2), c2 = fn_8018D25C(a2);
        float B[9] = { c2, 0.0f, -s2, 0.0f, 1.0f, 0.0f, s2, 0.0f, c2 };
        float C[9];
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                C[i * 3 + j] = A[i * 3 + 0] * B[j] + A[i * 3 + 1] * B[3 + j] + A[i * 3 + 2] * B[6 + j];
        Vec3f& o = lbl_803D6148;
        Vec3f w(o.x * C[0] + o.y * C[3] + o.z * C[6],
                o.x * C[1] + o.y * C[4] + o.z * C[7],
                o.x * C[2] + o.y * C[5] + o.z * C[8]);
        lbl_803C578C = w;
        lbl_803C578C = Vec3f(lbl_803C578C.x * 1.2f, lbl_803C578C.y * 1.2f, lbl_803C578C.z * 1.2f);
        lbl_803C578C = Vec3f(lbl_803C578C.x + v.x, lbl_803C578C.y + v.y, lbl_803C578C.z + v.z);
        // sound trims
        lbl_80404F34 = dt * rx + lbl_80404F34;
        if (lbl_80404F34 < 0.7f) lbl_80404F34 = 0.7f;
        else if (lbl_80404F34 > 1.5f) lbl_80404F34 = 1.5f;
        fn_802AD470(lbl_80404F1C, lbl_80404F34);
        lbl_80404F38 = dt * ry + lbl_80404F38;
        if (lbl_80404F38 < 1.0f) lbl_80404F38 = 1.0f;
        else if (lbl_80404F38 > 1.6f) lbl_80404F38 = 1.6f;
        fn_802AD470(lbl_80404F20, lbl_80404F38);
        fn_802AD470(lbl_80404F24, lbl_80404F38);
        if (b54) lbl_80404F3C = lbl_80404F3C + dt;
        else if (b4c) lbl_80404F3C = lbl_80404F3C - dt;
        if (lbl_80404F3C > 1.4f) lbl_80404F3C = 1.4f;
        if (lbl_80404F3C < 0.8f) lbl_80404F3C = 0.8f;
        fn_802AD470(lbl_80404F28, lbl_80404F3C);
        fn_802AD470(lbl_80404F2C, lbl_80404F3C);
        // light pair
        if (b44) {
            float u = dt * 0.5f + lbl_804063D8;
            lbl_804063D8 = u;
            if (!(u < 1.0f)) {
                lbl_804063DC = 0;
                lbl_804063D8 = 0.0f;
            }
            Vec3f lp = fn_80057E20(lbl_804063D8);
            lbl_803C57A4 = lp;
            lbl_803C5798 = lp;
            lbl_803C5798.z -= 0.3f;
            lbl_803C57A4.z += 0.3f;
            lbl_803C5798.y += 0.1f;
            lbl_803C57A4.y -= 0.1f;
            if (!lbl_804063DC) {
                if (lbl_80404F0C) fn_802935D0(lbl_80404F0C);
                if (lbl_80404F10) fn_802935D0(lbl_80404F10);
                lbl_804063DC = 1;
            }
        } else if (lbl_804063DC) {
            if (lbl_80404F0C) fn_80293654(lbl_80404F0C);
            if (lbl_80404F10) fn_80293654(lbl_80404F10);
            lbl_804063DC = 0;
        }
        // music variant
        int alt = b2c ^ 1;
        int on = alt != 0;
        if (lbl_804063C0 ? !on : on) {
            fn_802A6700(lbl_803C5544, alt ? 0x3e8000b : 0x3e80001, pos, 0xc0, -1);
            lbl_804063C0 = alt;
        }
        lbl_804063C4 = b34;
        short rate = (short)(int)(dt * 300.0f + 0.5f);
        if (b34) rate = (short)(int)(dt * 75.0f + 0.5f);
        fn_802B0D6C(lbl_803C56B8, rate, 1);
        // listeners
        Vec3f e(lbl_803C578C.x - v.x, lbl_803C578C.y - v.y, lbl_803C578C.z - v.z);
        fn_8028AE7C(lbl_804063A0, &e);
        e = Vec3f(-e.x, -e.y, -e.z);
        fn_8028AE7C(lbl_804063A4, &e);
    }
    lbl_804063A8 = fn_801BC6C4();
    char* fade = lbl_804048B0;
    if (F(S32, fade, 4)) {
        if (!(lbl_804063B0 < lbl_804063AC)) {
            fn_8029F9D8(F(S32, fade, 4));
            F(S32, fade, 4) = 0;
        } else {
            float f = lbl_804063B0 / lbl_804063AC * 0.4f + 0.3f;
            lbl_803C57BC[9] = f;
            lbl_803C57BC[0] = f;
        }
    }
    fn_80299138(2, fn_80057DDC, 0);
    fn_802D24B4();
    fn_802D2A60(lbl_80406400);
    fn_802D2420();
    fn_8028DC5C();
    fn_80299188();
    fn_80299160(2);
}
