#include "port/types.h"
// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
#include "math/vec.h"
struct M4;
extern "C" {
float fn_8018D424(float);              // sinf
float fn_8018D25C(float);              // cosf
float fn_8018C24C(float, float);       // atan2f
int fn_8000FBA0(M4*, const M4*);       // out-of-line copy of operator=
extern U8 lbl_803D6C40[];              // frames per 1/60 s of the fixed step
unsigned fn_801BC6C4(void);            // milliseconds
}
struct M4 {
    F32 m[4][4];
    M4() {}
    M4& operator=(const M4& o)
    {
        m[0][0] = o.m[0][0];
        m[0][1] = o.m[0][1];
        m[0][2] = o.m[0][2];
        m[0][3] = o.m[0][3];
        m[1][0] = o.m[1][0];
        m[1][1] = o.m[1][1];
        m[1][2] = o.m[1][2];
        m[1][3] = o.m[1][3];
        m[2][0] = o.m[2][0];
        m[2][1] = o.m[2][1];
        m[2][2] = o.m[2][2];
        m[2][3] = o.m[2][3];
        m[3][0] = o.m[3][0];
        m[3][1] = o.m[3][1];
        m[3][2] = o.m[3][2];
        m[3][3] = o.m[3][3];
        return *this;
    }
    // *this = a * b for affine matrices
    void Mul(const M4& a, const M4& b)
    {
        PORT_TEMP0(M4, t);
        float b00 = b.m[0][0];
        float b10 = b.m[1][0];
        float b20 = b.m[2][0];
        float b30 = b.m[3][0];
        float b01 = b.m[0][1];
        float b11 = b.m[1][1];
        float b21 = b.m[2][1];
        float b31 = b.m[3][1];
        float b02 = b.m[0][2];
        float b12 = b.m[1][2];
        float b22 = b.m[2][2];
        float b32 = b.m[3][2];
        float x, y, z;
        x = a.m[0][0];
        y = a.m[0][1];
        z = a.m[0][2];
        t.m[0][0] = x * b00 + y * b10 + z * b20;
        t.m[0][1] = x * b01 + y * b11 + z * b21;
        t.m[0][2] = x * b02 + y * b12 + z * b22;
        t.m[0][3] = 0.0f;
        x = a.m[1][0];
        y = a.m[1][1];
        z = a.m[1][2];
        t.m[1][0] = x * b00 + y * b10 + z * b20;
        t.m[1][1] = x * b01 + y * b11 + z * b21;
        t.m[1][2] = x * b02 + y * b12 + z * b22;
        t.m[1][3] = 0.0f;
        x = a.m[2][0];
        y = a.m[2][1];
        z = a.m[2][2];
        t.m[2][0] = x * b00 + y * b10 + z * b20;
        t.m[2][1] = x * b01 + y * b11 + z * b21;
        t.m[2][2] = x * b02 + y * b12 + z * b22;
        t.m[2][3] = 0.0f;
        x = a.m[3][0];
        y = a.m[3][1];
        z = a.m[3][2];
        t.m[3][0] = x * b00 + y * b10 + z * b20 + b30;
        t.m[3][1] = x * b01 + y * b11 + z * b21 + b31;
        t.m[3][2] = x * b02 + y * b12 + z * b22 + b32;
        t.m[3][3] = 1.0f;
        fn_8000FBA0(this, &t);
    }
    void SetRotX(float a)
    {
        float s = fn_8018D424(a), c = fn_8018D25C(a);
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = c; m[1][2] = s; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = -s; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetRotY(float a)
    {
        float s = fn_8018D424(a), c = fn_8018D25C(a);
        m[0][0] = c; m[0][1] = 0.0f; m[0][2] = -s; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = s; m[2][1] = 0.0f; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetPos(const Vec3f& p)
    {
        m[3][0] = p.x;
        m[3][1] = p.y;
        m[3][2] = p.z;
    }
};

struct M33 {
    F32 m[9];
    M33() {}
    M33& operator=(const M33& b) {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2];
        m[3] = b.m[3]; m[4] = b.m[4]; m[5] = b.m[5];
        m[6] = b.m[6]; m[7] = b.m[7]; m[8] = b.m[8];
        return *this;
    }
    void SetRotX(float a) {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = c; m[5] = s;
        m[6] = 0.0f; m[7] = -s; m[8] = c;
    }
    void SetRotY(float a) {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0] = c; m[1] = 0.0f; m[2] = -s;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = s; m[7] = 0.0f; m[8] = c;
    }
    // *this = *this * r
    void Mul(const M33& r) {
        M33 t;
        t.m[0] = m[0] * r.m[0] + m[1] * r.m[3] + m[2] * r.m[6];
        t.m[1] = m[0] * r.m[1] + m[1] * r.m[4] + m[2] * r.m[7];
        t.m[2] = m[0] * r.m[2] + m[1] * r.m[5] + m[2] * r.m[8];
        t.m[3] = m[3] * r.m[0] + m[4] * r.m[3] + m[5] * r.m[6];
        t.m[4] = m[3] * r.m[1] + m[4] * r.m[4] + m[5] * r.m[7];
        t.m[5] = m[3] * r.m[2] + m[4] * r.m[5] + m[5] * r.m[8];
        t.m[6] = m[6] * r.m[0] + m[7] * r.m[3] + m[8] * r.m[6];
        t.m[7] = m[6] * r.m[1] + m[7] * r.m[4] + m[8] * r.m[7];
        t.m[8] = m[6] * r.m[2] + m[7] * r.m[5] + m[8] * r.m[8];
        *this = t;
    }
};
inline Vec3f operator*(const Vec3f& v, const M33& M) {
    return Vec3f(v.x * M.m[0] + v.y * M.m[3] + v.z * M.m[6],
                 v.x * M.m[1] + v.y * M.m[4] + v.z * M.m[7],
                 v.x * M.m[2] + v.y * M.m[5] + v.z * M.m[8]);
}
// Frame clock.
struct Clock {
    S32 frame;            // +0
    U32 now, last, delta; // +4
    U32 stepMs;           // +0x10
    U32 prevMs, ms;
    F32 dt;               // +0x1c
    F32 prevTime, time;
    F32 scaledDt;         // +0x28
    F32 prevScaled, scaled;
    F32 gain, keep;       // +0x34
    S32 mode, shift;      // +0x3c: 0 single step, 1 slow motion, 2 fast motion, 3 normal
    S32 single;           // +0x44 step requested
    U32 maxDelta;         // +0x48
    void Tick()
    {
        now = fn_801BC6C4();
        if (now < last) last = now;
        delta = now - last;
        last = now;
        if (delta > maxDelta) delta = maxDelta;
        switch (mode) {
        case 0:
            stepMs = 0;
            if (single) {
                stepMs = (U32)(lbl_803D6C40[0] * 16.666668f);
                single = 0;
            }
            break;
        case 1: stepMs = delta >> shift; break;
        case 2: stepMs = delta << shift; break;
        default: stepMs = delta; break;
        }
        prevMs = ms;
        ms += stepMs;
        dt = stepMs * 0.001f;
        prevTime = time;
        time += dt;
        scaledDt = gain * dt + keep * scaledDt;
        prevScaled = scaled;
        scaled += scaledDt;
        frame++;
    }
};
// Pad with the sticks and buttons (0 when it is not connected).
struct Pad {
    char p0[0x2c]; S32 b2c; char p30[4]; S32 b34; char p38[0xc]; S32 b44; char p48[4];
    S32 b4c; char p50[4]; S32 b54; char p58[0x9c - 0x58]; F32 axes[4]; char pac[0xdc - 0xac]; S32 on;
    float Axis(int i) { if (on) return axes[i]; return 0.0f; }
};
struct PadMgr {
    virtual void s0();
    virtual void Update();                 // +0x10
    virtual void Update2();                // +0x18
    virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual Pad* GetPad();                 // +0x68
};
struct Track { S32 w; };
struct Skel { char p0[0x10]; GP(char) root; };
struct Actor { char p0[0xc]; GP(Skel) skel; char p10[0x108 - 0x10]; Track track; char p10c[0x174 - 0x10c]; GP(char) anim; };
struct Icons { S32 a, b, c, d; };
struct QuadCol { F32 a; char p4[0x20]; F32 b; };
struct Quad { Vec3f v[4]; };
extern "C" {
extern GP(PadMgr) lbl_804055C4;
extern char lbl_804048C0[];
extern Icons lbl_804048B0;
extern Clock lbl_803D525C;
extern Actor lbl_803C5544;
extern M4 lbl_803C5554;                // camera matrix
extern Vec3f lbl_803C5710, lbl_803C578C, lbl_803C5798, lbl_803C57A4, lbl_803D6148;
extern Quad lbl_803C57BC;
extern S32 lbl_80404F44, lbl_80404F40;
extern S32 lbl_80404F1C, lbl_80404F20, lbl_80404F24, lbl_80404F28, lbl_80404F2C;
extern U8 lbl_80404F30, lbl_80404F31;
extern S32 lbl_80404F0C, lbl_80404F10;
extern F32 lbl_80404F34, lbl_80404F38, lbl_80404F3C;
extern U32 lbl_804063A8;
extern F32 lbl_804063B0, lbl_804063AC;
extern S32 lbl_804063B4, lbl_804063B8, lbl_804063BC, lbl_804063C0, lbl_804063C4, lbl_804063DC;
extern F32 lbl_804063C8, lbl_804063CC, lbl_804063D4, lbl_804063D8;
extern F32 lbl_80405BB4, lbl_80405BB8;             // eye orbit angles
extern F32 lbl_80406F68;               // pi
extern F32 lbl_80406F88;               // degrees -> radians
extern S32 lbl_804063A0, lbl_804063A4;
extern GP(void) lbl_80406400;
char* fn_8019C594(void);               // current game state
int fn_802AF10C(Skel*, S32*, const char*);
int fn_802AF19C(Skel*, U8*, const char*);
Vec3f fn_80057E20(float);              // point on the camera path
int fn_802AFFB4(Track*);
int fn_802AF658(Skel*, int, Vec3f*);   // out a3=3
void fn_8028C858(int);
int fn_8028D774(const char*, Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);
void fn_802AD470(int, float);
int fn_802935D0(int);
int fn_80293654(int);
void fn_802A6700(Actor*, int, int, int, int);
int fn_802B0D6C(char*, int, int);
int fn_8028AE7C(int, Vec3f*);
int fn_8029F9D8(int);
int fn_80057DDC(void);
void fn_80299138(int, int (*)(void), char*);
void fn_802D24B4(void);
void fn_802D2A60(void*);
void fn_802D2420(void);
void fn_8028DC5C(void);
void fn_80299188(void);
void fn_80299160(int);
}
static inline float Atan2(float y, float x)
{
    if (x == 0.0f) {
        if (y == 0.0f) return 0.0f;
        if (y > 0.0f) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(y, x);
}
static inline float Min(float a, float b) { if (a < b) return a; return b; }
static inline void Negate(Vec3f& v) { v = Vec3f(-v.x, -v.y, -v.z); }
static inline float LenXZ(const Vec3f& v) { return fn_8018CF54(v.x * v.x + v.z * v.z); }

// Front-end scene tick (only while the front-end state is current): advance the game clock,
// load the scene's sounds once, move the camera along its path (speed 0.05/0.1 or the set rate,
// pitch/yaw from the path tangent into lbl_803C5554), switch the music bed when the stream
// reaches the next loop point, orbit the eye with the left stick (wobbling), trim sound pitches
// with the right stick / buttons, move the light pair while held, toggle the music variant,
// set the model's animation rate, update the listeners, run the fade, then render.
extern "C" void fn_80056BF0(void)
{
    if (fn_8019C594() != lbl_804048C0) return;
    PadMgr* mgr = lbl_804055C4;
    mgr->Update();
    mgr->Update2();
    float dt = 0.0f;
    if (lbl_80404F44) {
        if (!lbl_80404F40) {
            dt = (fn_801BC6C4() - lbl_804063A8) * 0.001f;
            lbl_803D525C.Tick();
            lbl_804063B0 += dt;
        }
        if (!lbl_80404F1C) {
            fn_802AF10C(lbl_803C5544.skel, &lbl_80404F1C, "neck");
            fn_802AF10C(lbl_803C5544.skel, &lbl_80404F20, "footleft");
            fn_802AF10C(lbl_803C5544.skel, &lbl_80404F24, "footright");
            fn_802AF10C(lbl_803C5544.skel, &lbl_80404F28, "handleft");
            fn_802AF10C(lbl_803C5544.skel, &lbl_80404F2C, "handright");
            fn_802AF19C(lbl_803C5544.skel, &lbl_80404F30, "footleft");
            fn_802AF19C(lbl_803C5544.skel, &lbl_80404F31, "footright");
        }
        // camera along the path
        if (lbl_804063C4) {
            if (lbl_804063C0) lbl_804063CC = 0.1f;
            else lbl_804063CC = 0.05f;
        } else {
            lbl_804063CC = lbl_804063D4;
        }
        lbl_804063C8 += lbl_804063CC * dt;
        lbl_804063C8 = Min(1.0f, lbl_804063C8);
        lbl_803C5710 = fn_80057E20(lbl_804063C8);
        Vec3f next = fn_80057E20(lbl_804063C8 + 0.01f);
        Vec3f d = next - lbl_803C5710;
        float pitch = Atan2(-d.y, LenXZ(d));
        float yaw = Atan2(d.x, d.z);
        lbl_803C5710.z *= 0.3f;
        // music bed loop points
        int pos = fn_802AFFB4(&lbl_803C5544.track);
        Vec3f v;
        if (lbl_804063B4) {
            if (pos < lbl_804063B8) lbl_804063B4 = 0;
        } else if (pos >= lbl_804063BC) {
            int id;
            if (lbl_804063BC == 7) {
                lbl_804063BC = 15;
                id = lbl_80404F31;
            } else {
                lbl_804063BC = 7;
                lbl_804063B4 = 1;
                id = lbl_80404F30;
            }
            fn_802AF658(lbl_803C5544.skel, id, &v);
            v += lbl_803C5710;
            v.y -= 0.14f;
            fn_8028C858(0);
            fn_8028D774("foot_grass", &v, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            fn_8028C858(1);
        }
        lbl_804063B8 = pos;
        // camera matrix: rotate about x by pitch, then about y by yaw, at the path point
        lbl_803C5554.SetRotX(pitch);
        {
            PORT_TEMP0(M4, turn);
            M4& r = turn;
            r.SetRotY(yaw);
            lbl_803C5554.Mul(lbl_803C5554, r);
        }
        lbl_803C5554.SetPos(lbl_803C5710);
        if (lbl_803C5710.x < -2.6000001f) lbl_803C5710.x = -2.6000001f;
        if (lbl_803C5710.x > 2.6000001f) lbl_803C5710.x = 2.6000001f;
        v = lbl_803C5710;
        v.y += 0.5f;
        // pads
        float x, y, rx, ry;
        int b34, b2c, b44, b4c, b54;
        if (lbl_804055C4->GetPad()) {
            y = lbl_804055C4->GetPad()->Axis(1);
            x = lbl_804055C4->GetPad()->Axis(0);
            rx = lbl_804055C4->GetPad()->Axis(3);
            ry = lbl_804055C4->GetPad()->Axis(2);
            b34 = lbl_804055C4->GetPad()->b34;
            b2c = lbl_804055C4->GetPad()->b2c;
            b44 = lbl_804055C4->GetPad()->b44;
            lbl_804055C4->GetPad();
            b4c = lbl_804055C4->GetPad()->b4c;
            b54 = lbl_804055C4->GetPad()->b54;
        } else {
            y = x = 0.0f;
            rx = ry = 0.0f;
            b34 = 0;
            b2c = 0;
            b44 = 0;
            b4c = 0;
            b54 = 0;
        }
        // eye orbit
        { float k = -y * 1.2f; lbl_80405BB4 += dt * k; }
        if (lbl_80405BB4 < 0.0f) lbl_80405BB4 = 0.0f;
        else if (lbl_80405BB4 > lbl_80406F68) lbl_80405BB4 = lbl_80406F68;
        { float k = x * 1.2f; lbl_80405BB8 += dt * k; }
        float wob = lbl_80406F88 * 5.0f;
        wob *= fn_8018D25C(lbl_804063B0 * 2.0f);
        M33 m;
        m.SetRotX(lbl_80405BB4 + wob);
        {
            M33 turn;
            M33& r = turn;
            r.SetRotY(lbl_80405BB8 + wob);
            m.Mul(r);
        }
        lbl_803C578C = lbl_803D6148 * m;
        lbl_803C578C *= 1.2f;
        lbl_803C578C += v;
        // sound trims
        lbl_80404F34 += dt * rx;
        if (lbl_80404F34 < 0.7f) lbl_80404F34 = 0.7f;
        else if (lbl_80404F34 > 1.5f) lbl_80404F34 = 1.5f;
        fn_802AD470(lbl_80404F1C, lbl_80404F34);
        lbl_80404F38 += dt * ry;
        if (lbl_80404F38 >= 1.0f) {
            if (lbl_80404F38 > 1.6f) lbl_80404F38 = 1.6f;
        } else {
            lbl_80404F38 = 1.0f;
        }
        fn_802AD470(lbl_80404F20, lbl_80404F38);
        fn_802AD470(lbl_80404F24, lbl_80404F38);
        if (b54) lbl_80404F3C += dt;
        else if (b4c) lbl_80404F3C -= dt;
        if (lbl_80404F3C > 1.4f) lbl_80404F3C = 1.4f;
        if (lbl_80404F3C < 0.8f) lbl_80404F3C = 0.8f;
        fn_802AD470(lbl_80404F28, lbl_80404F3C);
        fn_802AD470(lbl_80404F2C, lbl_80404F3C);
        // light pair
        if (b44) {
            lbl_804063D8 += dt * 0.5f;
            if (lbl_804063D8 >= 1.0f) {
                lbl_804063D8 = 0.0f;
                lbl_804063DC = 0;
            }
            lbl_803C5798 = fn_80057E20(lbl_804063D8);
            lbl_803C57A4 = lbl_803C5798;
            lbl_803C5798.y += 0.1f;
            lbl_803C5798.z -= 0.3f;
            lbl_803C57A4.y -= 0.1f;
            lbl_803C57A4.z += 0.3f;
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
        bool on = alt != 0;
        if ((lbl_804063C0 && !on) || (!lbl_804063C0 && on)) {
            fn_802A6700(&lbl_803C5544, alt ? 0x3e8000b : 0x3e80001, pos, 0xc0, -1);
            lbl_804063C0 = alt;
        }
        lbl_804063C4 = b34;
        S16 rate = (S16)(dt * 300.0f + 0.5f);
        if (b34) rate = (S16)(dt * 75.0f + 0.5f);
        fn_802B0D6C(lbl_803C5544.anim, rate, 1);
        // listeners
        Vec3f e = lbl_803C578C - v;
        fn_8028AE7C(lbl_804063A0, &e);
        Negate(e);
        fn_8028AE7C(lbl_804063A4, &e);
    }
    lbl_804063A8 = fn_801BC6C4();
    if (lbl_804048B0.b) {
        if (lbl_804063B0 >= lbl_804063AC) {
            fn_8029F9D8(lbl_804048B0.b);
            lbl_804048B0.b = 0;
        } else {
            lbl_803C57BC.v[3].x = lbl_803C57BC.v[0].x = lbl_804063B0 / lbl_804063AC * 0.39999998f + 0.3f;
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
