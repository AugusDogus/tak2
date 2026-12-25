// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
float fn_8018D424(float);            // sinf
float fn_8018D25C(float);            // cosf
extern F32 lbl_80406F68;             // pi
extern F32 lbl_80406F6C;             // 2 * pi
extern F32 lbl_80406F88;             // degrees to radians
extern F32 lbl_80406F8C;             // radians to degrees
}
struct M4;
extern "C" int fn_8000FBA0(M4*, M4*);     // copy (out, in)
struct M4 {
    F32 m[4][4];
    M4() {}
    void SetRotX(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = c; m[1][2] = s; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = -s; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetRotZ(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0][0] = c; m[0][1] = s; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = -s; m[1][1] = c; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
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
    void SetRotY(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0][0] = c; m[0][1] = 0.0f; m[0][2] = -s; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = s; m[2][1] = 0.0f; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    // rotation by Euler angles: Y * (X * Z)
    void SetEuler(const Vec3f& a)
    {
        PORT_TEMP0(M4, tx);
        M4& x = tx;
        PORT_TEMP0(M4, y);
        PORT_TEMP0(M4, z);
        PORT_TEMP0(M4, t);
        x.SetRotX(a.x);
        y.SetRotY(a.y);
        z.SetRotZ(a.z);
        t.Mul(x, z);
        Mul(y, t);
    }
    Vec3f Transform(const Vec3f& v) const
    {
        return Vec3f(v.x * m[0][0] + v.y * m[1][0] + v.z * m[2][0] + m[3][0],
                     v.x * m[0][1] + v.y * m[1][1] + v.z * m[2][1] + m[3][1],
                     v.x * m[0][2] + v.y * m[1][2] + v.z * m[2][2] + m[3][2]);
    }
};
struct Pad {
    char p0[0x9c];
    F32 lx, ly;
    char pa4[4];
    F32 ry;
    char pac[0xdc - 0xac];
    S32 active;
    float LX() const { if (active) return lx; return 0.0f; }
    float LY() const { if (active) return ly; return 0.0f; }
    float RY() const { if (active) return ry; return 0.0f; }
};
// Controller manager: slot 6 = port connected, slot 10 = pad of a port.
struct PadMgr { VS6(a) virtual int Connected(int port); VS3(b) virtual Pad* Get(int port); };
struct Rider { S32 f0; VS1(a) virtual void Query(S32* attached); };
struct Target {
    char p0[0x34];
    Vec3f pos;
    char p40[0x64 - 0x40];
    Vec3f vel;
    char p70[0x32c - 0x70];
    S32 state;
    char p330[0x36c - 0x330];
    F32 yaw;
    char p370[0x3bc - 0x370];
    GP(Rider) rider;
    char p3c0[0x60fc - 0x3c0];
    S32 port;
};
struct Rot { F32 x, y, z; void SetY(float a) { y = a; } float Y() const { return y; } };
struct Cam {
    char p0[0x10];
    GP(Target) target;
    S32 flags;
    char p18[0x24 - 0x18];
    Rot rot;
    Vec3f look;              // +0x30
    Vec3f camPos;
    char p48[0x54 - 0x48];
    Vec3f anchor;            // +0x54
    F32 anchorYaw;
    char p64[0x88 - 0x64];
    Vec3f cell;              // +0x88
    Vec3f cellRaw;           // +0x94
    Vec3f ridePos;           // +0xa0
    S32 cellIdx;             // +0xac
    F32 cellYaw;             // +0xb0
    char pb4[0xbc - 0xb4];
    F32 blocked;             // +0xbc
    char pc0[0xcc - 0xc0];
    F32 fcc, fd0;
    char pd4[0xd8 - 0xd4];
    F32 lookYaw;             // +0xd8
    char pdc[0xe0 - 0xdc];
    F32 bank, lift, speed;   // +0xe0
    char pec[0xfc - 0xec];
    F32 dist;                // +0xfc
    char p100[4];
    F32 height;              // +0x104
    char p108[0x12c - 0x108];
    F32 distRate, distCur;   // +0x12c
    char p134[4];
    S32 distMoving;          // +0x138
    S32 riding;              // +0x13c
    char p140[0x14c - 0x140];
    F32 focusY;              // +0x14c
    F32 radius;              // +0x150
    char p154[0x16c - 0x154];
    S32 mode;                // +0x16c
    Vec3f freeRot;           // +0x170
    Vec3f freePos;           // +0x17c
    F32 freeDist;            // +0x188
    char p18c[0x258 - 0x18c];
    S32 f258;
    F32 len;                 // +0x25c
};
struct Clock { F32 dt; S32 f4, f8, fc; };
extern "C" {
extern GP(PadMgr) lbl_804055C4;
extern GP(char) lbl_8040572C;                                    // active camera
extern Clock lbl_803D5278;                                       // frame time
void fn_800FA600(Cam*, Vec3f*, float dt, int);                    // out a2=3
void fn_800F6634(Cam*, Vec3f*, float, F32*, float);               // in a2=3 out a3=1
void fn_800F6C7C(Cam*, float, float, float, Vec3f*, Vec3f*, float, int);   // in a2=3 out a3=3
void fn_800FC83C(Cam*, Vec3f*, Vec3f*, float, float);             // in a2=3 a3=3 out a2=3
void fn_800FF4B0(Cam*, Vec3f*, float);                            // in a2=3 out a2=3
void fn_800FC7D0(Vec3f*);                                        // in a1=3 out a1=3
void fn_800F7288(Cam*, Vec3f*);                                   // in a2=3 out a2=3
void fn_800FCD7C(Cam*, Vec3f*, Vec3f*, float, int);              // in a2=3 a3=3 out a3=3
int fn_800F74F0(Cam*, Vec3f*, Vec3f*, Vec3f*, S32*);             // in a2=3 a3=3 out a4=3 a5=1
int fn_800F647C(Vec3f*, float, float, F32*);                     // in a1=3 out a2=1
void fn_800FED0C(Cam*, int);
void fn_800FED44(Cam*, float);
void fn_800FC294(Cam*, Vec3f*, Vec3f*, float);                   // in a2=3 a3=3 out a3=3
void fn_800FF068(Cam*, Vec3f*, Vec3f*);                          // in a2=3 out a3=3
int fn_800F905C(Cam*, Vec3f*, float, float, Vec3f*);             // in a2=3 out a3=3
void fn_800FED5C(Cam*, float, int, Vec3f*, Vec3f*);              // in a3=3 a4=3
Vec3f fn_80215160(char*, Vec3f*);                                // in a3=3 out a1=3
void fn_8021428C(Vec3f*, Vec3f*, Vec3f*, void*);                  // in a1=3 a2=3 a3=3
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void SetZ(Vec3f& v, float z) { v.z = z; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline bool operator==(const Vec3f& a, const Vec3f& b) { return a.x == b.x && a.y == b.y && a.z == b.z; }
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline float Len(const Vec3f& v) { return fn_8018CF54((v * v).Ref().Ref().Sum()); }
static inline float WrapPi(float a)
{
    if (a > 1000.0f || !(a >= -1000.0f)) a = 0.0f;    // not a usable angle
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
// Heading from the eye towards p (yaw + 180 degrees), as the camera stores it.
static inline void Heading(Vec3f* p, const Vec3f& eye, F32* out) { fn_800F647C(p, eye.x, Z(eye), out); }
static inline void AddY(Vec3f& v, float d) { v.y += d; }
// Advances done by one step; the last step is cut to end exactly at the frame time.
static inline void Advance(float& done, float& step, const float& frame)
{
    if (!(done + step <= frame)) {
        step = frame - done;
        done = frame;
    } else done += step;
}
// Per-frame update of the follow camera p. The frame time is split into steps (1/30 s when the camera is far from its
// target). Mode bit 1: chase the target, bit 2: free look with the pad, bit 4: keep the free-look point.
extern "C" void fn_800F4D2C(Cam* p, void* out)
{
    Vec3f eye;
    Vec3f up;
    Vec3f u1, u2, u3, u4;    // not used, but they are in the retail frame
    Vec3f look;
    Vec3f goal;
    Vec3f push;
    Vec3f vel;
    Vec3f cell;
    F32 yaw;
    S32 idx;
    F32 newYaw;
    if (!p->target) return;
    if (!lbl_804055C4->Connected(p->target->port)) return;
    Pad* pad = lbl_804055C4->Get(p->target->port);
    p->target->rider->Query(&p->riding);
    if (p->target->state == 10) p->riding = 1;
    if (p->riding) p->flags |= 0x200000;
    float maxStep = 1.0f / 30.0f;
    float frame = lbl_803D5278.dt;
    up.Set(0.0f, 1.0f, 0.0f);
    fn_800FA600(p, &eye, frame, 0);
    if (p->target->state == 5) AddY(eye, 1.5f);
    float a0 = WrapPi(p->target->yaw) * lbl_80406F8C;
    fn_800F6634(p, &eye, a0, &yaw, frame);
    yaw = WrapPi(yaw * lbl_80406F88) * lbl_80406F8C;
    fn_800F6C7C(p, p->dist, yaw, p->height, &eye, &goal, frame, 1);
    fn_800FC83C(p, &goal, &eye, frame, 1.0f);
    Vec3f d;
    d = goal - p->look;
    float step;
    if (!(p->radius * 0.25f * p->radius >= LenSq(d)) && !(frame <= maxStep)) step = maxStep;
    else step = frame;
    float done = 0.0f;
    p->speed = Len(p->target->vel);
    do {
        Advance(done, step, frame);
        if (p->riding) p->ridePos = p->target->pos;
        p->fd0 = p->fcc;
        float heading = WrapPi(p->target->yaw) * lbl_80406F8C;
        int moving = 0;
        fn_800FA600(p, &eye, step, 0);
        fn_800FF4B0(p, &eye, step);
        vel = p->target->vel;
        fn_800FC7D0(&vel);
        if (vel.x != 0.0f || vel.z != 0.0f || vel.y != 0.0f) moving = 1;
        if (p->mode & 1) {
            fn_800F7288(p, &eye);
            fn_800F6634(p, &eye, heading, &yaw, step);
            yaw = WrapPi(yaw * lbl_80406F88) * lbl_80406F8C;
            if (p->distMoving) {
                float dv = p->distRate * step;
                float df = p->dist - p->distCur;
                if (!(df <= dv)) p->distCur += dv;
                else if (!(df >= -dv)) p->distCur -= dv;
                else {
                    p->distCur = p->dist;
                    p->distMoving = 0;
                }
                fn_800F6C7C(p, p->distCur, yaw, p->height, &eye, &goal, step, 0);
            } else fn_800F6C7C(p, p->dist, yaw, p->height, &eye, &goal, step, 0);
            Vec3f focus = p->target->pos;
            Vec3f off;
            focus.y += p->focusY;
            fn_800FCD7C(p, &focus, &goal, step, 0x20000);
            if ((p->flags & 0x1a0000) || ((p->flags & 0x400000) && !(p->speed >= 2.0f))) fn_800FC83C(p, &goal, &eye, step, 0.55f);
            else if (p->flags & 0x40) fn_800FC83C(p, &goal, &eye, step, 0.75f);
            else fn_800FC83C(p, &goal, &eye, step, 1.0f);
            if (!(p->flags & 0x80000) || moving) fn_800FCD7C(p, &focus, &goal, step, 0x40000);
            if (p->flags & 0x100000) {
                off = eye - p->anchor;
                float dist = Len(off);
                float turn = WrapPi((heading - p->anchorYaw) * lbl_80406F88) * lbl_80406F8C;
                if (!(p->flags & 0x60000)) {
                    if ((!(dist <= 0.2f) && p->fd0 < p->dist) || !(__builtin_fabsf(turn) <= 5.0f)) p->flags &= ~0x100000;
                }
            }
            if ((p->flags & 0x40) && !(__builtin_fabsf(p->fcc) <= p->len + 2.5f)) p->blocked = 4.5f;
            if (!(p->blocked <= 0.33f) && !(p->flags & 0x200) && p->bank == 0.0f) {
                if (!(p->blocked >= 3.5f) && fn_800F74F0(p, &focus, &p->look, &cell, &idx) == 1) {
                    p->flags |= 0x80000;
                    p->anchor = eye;
                    p->anchorYaw = heading;
                    p->flags &= ~0x4000000;
                    if (idx != p->cellIdx) p->blocked = 1.0f;
                    p->cellIdx = idx;
                    if (cell == p->cellRaw) cell = p->cell;
                    else {
                        p->cell = cell;
                        p->cellRaw = p->cell;
                    }
                    goal = cell;
                    Heading(&goal, eye, &yaw);
                    p->cellYaw = yaw;
                    p->rot.SetY(yaw);
                    fn_800FED0C(p, 1);
                    float sp = p->speed;
                    if (!(sp >= 2.0f)) sp = 2.0f;
                    fn_800FED44(p, sp * 1.1f);
                    fn_800FC83C(p, &goal, &eye, step, 1.0f);
                    fn_800FC294(p, &eye, &goal, step);
                    Vec3f diff;
                    diff = goal - cell;
                    if (!(Len(diff) >= 0.1f)) {
                        p->flags &= ~0x80000;
                        p->flags |= 0x100000;
                        Zero(p->cellRaw);
                        fn_800FCD7C(p, &eye, &goal, step, 0x20);
                        if (!(p->flags & 0x20)) p->blocked = 0.0f;
                    }
                } else if (!(p->blocked <= 3.5f)) {
                    fn_800FF068(p, &eye, &goal);
                    p->look = goal;
                    p->blocked = 0.0f;
                    p->flags &= ~0x180000;
                    F32 a = p->rot.Y();
                    Heading(&goal, eye, &a);
                    p->rot.SetY(a);
                    yaw = a;
                }
            } else if (!(p->blocked <= 3.5f)) {
                fn_800FF068(p, &eye, &goal);
                p->look = goal;
                p->blocked = 0.0f;
                F32 a = p->rot.Y();
                Heading(&goal, eye, &a);
                p->rot.SetY(a);
                yaw = a;
                p->flags &= ~0x180000;
            } else if (p->flags & 0x200) {
                p->flags &= ~0x180000;
            } else if (p->flags & 0x180000) {
                if (p->flags & 0x160000) {
                    goal = p->look;
                    yaw = p->rot.Y();
                    fn_800FC294(p, &eye, &p->look, step);
                    if (!(p->fcc >= p->dist) && (p->flags & 0x100000)) p->flags &= ~0x100000;
                } else if (p->flags & 0x80000) {
                    p->flags |= 0x100000;
                    p->flags &= ~0x80000;
                }
            } else {
                if (p->flags & 0x80000) p->flags |= 0x100000;
                p->flags &= ~0x80000;
            }
            if (fn_800F905C(p, &goal, p->radius, 5.0f, &push) == 1) {
                goal += push;
                if (p->flags & 0x80000) p->cell += push;
                if (p->f258) fn_800FED5C(p, step, 1, &goal, &eye);
                fn_800FED0C(p, 1);
                fn_800FED44(p, 4.0f);
                fn_800FC83C(p, &goal, &eye, step, 1.0f);
                look = goal;
                Heading(&look, eye, &newYaw);
                p->bank = 0.0f;
                p->flags |= 0x40;
                p->flags &= ~0x4000000;
            } else {
                look = goal;
                newYaw = yaw;
                p->flags &= ~0xc;
                p->flags &= ~0x40;
            }
            p->fd0 = p->fcc;
            p->look = look;
            if (p->flags & 0x200) {
                F32 a = p->rot.Y();
                Heading(&look, eye, &a);
                p->rot.SetY(a);
            } else p->rot.SetY(newYaw);
            p->bank = 0.0f;
            if (!(p->flags & 0x80000)) fn_800FC294(p, &eye, &look, step);
        }
        if (p->mode & 2) {
            Vec3f stick;
            Vec3f arm;
            M4 rot;
            stick.y = pad->LX();
            stick.x = pad->LY();
            SetZ(stick, 0.0f);
            stick *= 0.08f;
            p->freeDist += -pad->RY() * 0.2f;
            arm.x = 0.0f;
            arm.y = 0.0f;
            arm.z = -p->freeDist;
            p->freeRot += stick;
            rot.SetEuler(p->freeRot);
            arm = rot.Transform(arm);
            look = eye + arm;
            p->freePos = look;
            if (!(frame - done >= step)) step = frame - done;
        }
        if (p->mode & 4) look = p->freePos;
        fn_800F647C(&look, eye.x, Z(eye), &p->lookYaw);
        p->camPos = eye;
    } while (done < frame);
    AddY(eye, p->lift);
    if (look.x == eye.x && look.z == Z(eye)) {
        look.x += 0.001f;
        look.z += 0.001f;
    }
    Vec3f r = fn_80215160(lbl_8040572C, &look);
    fn_8021428C(&look, &eye, &up, out);
}
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=0,fn_800F905C=0 PPC_POKE=a1+0x16c=1,a1+0x14=0x80040,a1+0xbc=0x3f800000,a1+0xe0=0x3f800000,a1+0x138=1,0x803D5278=0x3ca3d70a,0x913000dc=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=1,fn_800F905C=0 PPC_POKE=a1+0x16c=1,a1+0x14=0,a1+0xbc=0x40800000,a1+0xe0=0,a1+0x138=0,0x803D5278=0x3dcccccd,0x913000dc=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=0,fn_800F905C=0 PPC_POKE=a1+0x16c=3,a1+0x14=0x80000,a1+0xbc=0x3e4ccccd,a1+0xe0=0,a1+0x138=1,0x803D5278=0x3dcccccd,0x913000dc=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=1,fn_800F905C=0 PPC_POKE=a1+0x16c=7,a1+0x14=0x40,a1+0xbc=0x3e4ccccd,a1+0xe0=0,a1+0x138=1,0x803D5278=0x3dcccccd,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=0,fn_800F905C=0 PPC_POKE=a1+0x16c=1,a1+0x14=0x160000,a1+0xbc=0x3e4ccccd,a1+0xe0=0,a1+0x138=1,0x803D5278=0x3dcccccd,0x913000dc=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=1,fn_800F905C=1 PPC_POKE=a1+0x16c=1,a1+0x14=0x80040,a1+0xbc=0x40800000,a1+0xe0=0x3f800000,a1+0x138=0,0x803D5278=0x3dcccccd,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=0,fn_800F905C=1 PPC_POKE=a1+0x16c=1,a1+0x14=0x400000,a1+0xbc=0x40800000,a1+0xe0=0,a1+0x138=1,0x803D5278=0x3ca3d70a,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=0,fn_800F905C=0 PPC_POKE=a1+0x16c=7,a1+0x14=0x20000,a1+0xbc=0x3e4ccccd,a1+0xe0=0,a1+0x138=1,0x803D5278=0x3dcccccd,0x913000dc=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=1,fn_800F905C=0 PPC_POKE=a1+0x16c=1,a1+0x14=0x100000,a1+0xbc=0x3e4ccccd,a1+0xe0=0x3f800000,a1+0x138=1,0x803D5278=0x3dcccccd,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=1,fn_800F905C=0 PPC_POKE=a1+0x16c=1,a1+0x14=0x20000,a1+0xbc=0x3f800000,a1+0xe0=0,a1+0x138=0,0x803D5278=0x3dcccccd,0x913000dc=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=1,fn_800F905C=1 PPC_POKE=a1+0x16c=3,a1+0x14=0x4000000,a1+0xbc=0x3e4ccccd,a1+0xe0=0,a1+0x138=1,0x803D5278=0x3dcccccd,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=1,fn_800F905C=0 PPC_POKE=a1+0x16c=1,a1+0x14=0x160000,a1+0xbc=0x3e4ccccd,a1+0xe0=0,a1+0x138=1,0x803D5278=0x3dcccccd,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=0,fn_800F905C=0 PPC_POKE=a1+0x16c=5,a1+0x14=0x200,a1+0xbc=0x3e4ccccd,a1+0xe0=0,a1+0x138=0,0x803D5278=0x3dcccccd,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=1,fn_800F905C=1 PPC_POKE=a1+0x16c=1,a1+0x14=0,a1+0xbc=0x40800000,a1+0xe0=0x3f800000,a1+0x138=0,0x803D5278=0x3dcccccd,0x913000dc=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=1,fn_800F905C=0 PPC_POKE=a1+0x16c=1,a1+0x14=0x80040,a1+0xbc=0x40800000,a1+0xe0=0,a1+0x138=1,0x803D5278=0x3dcccccd,0x913000dc=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=1,fn_800F905C=1 PPC_POKE=a1+0x16c=5,a1+0x14=0x20000,a1+0xbc=0x40800000,a1+0xe0=0,a1+0x138=1,0x803D5278=0x3dcccccd,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=0,fn_800F905C=0 PPC_POKE=a1+0x16c=7,a1+0x14=0x40,a1+0xbc=0x3e4ccccd,a1+0xe0=0x3f800000,a1+0x138=0,0x803D5278=0x3dcccccd,0x913000dc=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=1,fn_800F905C=1 PPC_POKE=a1+0x16c=1,a1+0x14=0x100040,a1+0xbc=0x40800000,a1+0xe0=0x3f800000,a1+0x138=0,0x803D5278=0x3dcccccd,0x913000dc=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=0,fn_800F905C=0 PPC_POKE=a1+0x16c=5,a1+0x14=0x80000,a1+0xbc=0x40800000,a1+0xe0=0x3f800000,a1+0x138=0,0x803D5278=0x3ca3d70a,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=0,fn_800F905C=0 PPC_POKE=a1+0x16c=1,a1+0x14=0x180000,a1+0xbc=0x40800000,a1+0xe0=0,a1+0x138=0,0x803D5278=0x3ca3d70a,0x913000dc=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=1,fn_800F905C=0 PPC_POKE=a1+0x16c=1,a1+0x14=0x20000,a1+0xbc=0x3e4ccccd,a1+0xe0=0,a1+0x138=0,0x803D5278=0x3ca3d70a,0x913000dc=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=0,fn_800F905C=1 PPC_POKE=a1+0x16c=3,a1+0x14=0x20000,a1+0xbc=0x40800000,a1+0xe0=0,a1+0x138=1,0x803D5278=0x3dcccccd,0x913000dc=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=1,fn_800F905C=0 PPC_POKE=a1+0x16c=7,a1+0x14=0x200,a1+0xbc=0x3f800000,a1+0xe0=0,a1+0x138=1,0x803D5278=0x3ca3d70a,0x913000dc=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=1,fn_800F905C=0 PPC_POKE=a1+0x16c=1,a1+0x14=0x80040,a1+0xbc=0x3f800000,a1+0xe0=0,a1+0x138=1,0x803D5278=0x3dcccccd,0x913000dc=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=0,fn_800F905C=0 PPC_POKE=a1+0x16c=5,a1+0x14=0x1a0000,a1+0xbc=0x3e4ccccd,a1+0xe0=0,a1+0x138=1,0x803D5278=0x3dcccccd,0x913000dc=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=0,fn_800F905C=0 PPC_POKE=a1+0x16c=1,a1+0x14=0,a1+0xbc=0x3f800000,a1+0xe0=0x3f800000,a1+0x138=1,0x803D5278=0x3dcccccd,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=1,fn_800F905C=1 PPC_POKE=a1+0x16c=1,a1+0x14=0x200,a1+0xbc=0x3f800000,a1+0xe0=0,a1+0x138=1,0x803D5278=0x3dcccccd,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=1,fn_800F905C=0 PPC_POKE=a1+0x16c=1,a1+0x14=0x400000,a1+0xbc=0x40800000,a1+0xe0=0x3f800000,a1+0x138=1,0x803D5278=0x3ca3d70a,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=0,fn_800F905C=0 PPC_POKE=a1+0x16c=1,a1+0x14=0x180000,a1+0xbc=0x3f800000,a1+0xe0=0x3f800000,a1+0x138=0,0x803D5278=0x3ca3d70a,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=1,fn_800F905C=0 PPC_POKE=a1+0x16c=5,a1+0x14=0x100000,a1+0xbc=0x3f800000,a1+0xe0=0,a1+0x138=0,0x803D5278=0x3ca3d70a,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=1,fn_800F905C=1 PPC_POKE=a1+0x16c=7,a1+0x14=0x4000000,a1+0xbc=0x3f800000,a1+0xe0=0,a1+0x138=1,0x803D5278=0x3ca3d70a,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=0,fn_800F905C=0 PPC_POKE=a1+0x16c=3,a1+0x14=0x40,a1+0xbc=0x40800000,a1+0xe0=0,a1+0x138=1,0x803D5278=0x3ca3d70a,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=1,fn_800F905C=1 PPC_POKE=a1+0x16c=5,a1+0x14=0x40,a1+0xbc=0x3f800000,a1+0xe0=0,a1+0x138=0,0x803D5278=0x3dcccccd,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=0,fn_800F905C=1 PPC_POKE=a1+0x16c=5,a1+0x14=0x400000,a1+0xbc=0x3f800000,a1+0xe0=0,a1+0x138=1,0x803D5278=0x3dcccccd,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=1,fn_800F905C=0 PPC_POKE=a1+0x16c=1,a1+0x14=0x200,a1+0xbc=0x40800000,a1+0xe0=0,a1+0x138=1,0x803D5278=0x3dcccccd,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=0,fn_800F905C=1 PPC_POKE=a1+0x16c=1,a1+0x14=0x40,a1+0xbc=0x3f800000,a1+0xe0=0,a1+0x138=0,0x803D5278=0x3dcccccd,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_POKE=a1+0x16c=2,0x803D5278=0x3ca3d70a,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_POKE=a1+0x16c=6,0x803D5278=0x3dcccccd,0x913000dc=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_POKE=a1+0x16c=0,0x803D5278=0x3dcccccd
// ppcdiff-run: PPC_VRET=0
// ppcdiff-run: PPC_POKE=a1+0x10=0
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
