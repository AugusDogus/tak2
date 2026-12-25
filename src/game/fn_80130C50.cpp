#include "port/types.h"
#include "math/vec.h"
// The virtual calls here take one-word out parameters (and a hit record): compare one word behind each stack pointer.
// ppcdiff: vfill=9 vstk=1
extern "C" {
extern F32 lbl_80406F68;                 // pi
extern F32 lbl_80406F6C;                 // 2 pi
float fn_8018D25C(float);                // cos
float fn_8018D424(float);                // sin
}
struct M33 : Mtx33 {
    void SetRotY(float a) {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0] = c; m[1] = 0.0f; m[2] = -s;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = s; m[7] = 0.0f; m[8] = c;
    }
};
// An angle limited to +-1000 (else 0) and wrapped into -pi..pi.
static inline float WrapPi(float t)
{
    if (t > 1000.0f || !(t >= -1000.0f)) t = 0.0f;
    while (t < -lbl_80406F68) t += lbl_80406F6C;
    while (t > lbl_80406F68) t -= lbl_80406F6C;
    return t;
}
static inline int Bool(int v) { int r = 0; if (v) r = 1; return r; }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
struct Player; struct State; struct Solid; struct Hit;
extern "C" {
void fn_8010F520(Player*, int);
void fn_801150F4(Player*, const char*, int, int);
void fn_8011512C(Player*, const char*, float, int);
void fn_8013C2A4(State*, int);
void fn_8013C37C(State*, Hit*);
void fn_8013C474(State* self, Solid* carrier, Vec3f* pos, Vec3f* out);   // in a3=3 out a4=3
}
struct Hit {
    S32 obj;
    S32 sub;
    Vec3f pos;
    Vec3f nrm;
    S16 mat;
    U8 surf;
    F32 t;
    S32 prim, owner, hasCol;
    F32 shade;
    Vec3f col;
    void Clear() { sub = 0; }
};
struct Event { S32 w[3]; S32 id; S32 w4[2]; };
struct GroundProbe { char pad[4]; virtual void P0(); virtual void Probe(Hit* h); };
struct HeightFix { char pad[4]; virtual void Set(const F32& y); };        // may change y
struct Prop { char pad[4]; virtual void Set(const S32& v); };
struct EventProp { char pad[4]; virtual void Set(const Event* e); void Send(const Event& e) { Set(&e); } };
struct Mover { char pad[4]; virtual void M0(); virtual void M1(); virtual void Place(Vec3f* p, float yaw); };   // slot 2
struct Solid { char p0[0x40]; Mtx33 rot; char p64[0xc]; Vec3f spin; };
struct Player {
    char p0[0x34];
    Vec3f pos;
    M33 rot;
    Vec3f vel;
    Vec3f spin;
    char p7c[0x2f0];
    F32 yaw;
    char p370[0x4c];
    GP(Prop) onGround;
    GP(GroundProbe) probe;
    GP(HeightFix) height;
    char p3c8[0x18];
    GP(Prop) control;
    GP(EventProp) event;
    void SetControl(int x) { S32 v = x; control->Set(v); }
    void SetYaw(float t) { yaw = t; }
};
struct State {
    GP(Player) pl;
    char p4[0x638];
    GP(Mover) next;
    Mover move;
    char p648[0x27ec - 0x648];
    F32 goal;
    char p27f0[0x34];
    S32 onGround;
    GP(Solid) solid;
    char p282c[4];
    F32 height;
    Vec3f n;
    char p2840[4];
    Vec3f pos;
    char p2850[0x60];
    Vec3f push;
    char p28bc[0x18];
    S32 f28d4;
    F32 f28d8;
    char p28dc[0xc];
    F32 fallSpeed;
};
// Place the player at `pos` facing `yaw`: heading and body matrix, zero velocities, ground probe under the new spot
// (snapping the height and taking over the ground / carrier when the surface is walkable), reset of the movement
// flags and animation variables, and the same placement for the movement sub-object (s+0x640).
extern "C" void fn_80130C50(State* s, Vec3f* pos, float yaw)
{
    s->pl->yaw = WrapPi(yaw);
    s->pl->rot.SetRotY(s->pl->yaw);
    s->pl->pos = *pos;
    Zero(s->pl->vel);
    Zero(s->pl->spin);
    Zero(s->push);
    s->goal = s->pl->yaw;
    PORT_TEMP0(Hit, h);
    h.Clear();
    s->pl->probe->Probe(&h);
    if (h.surf != 0xff) {
        s->pl->pos.y = Y(h.pos);
        PORT_TEMP(F32, y) = Y(h.pos);
        s->pl->height->Set(y);
        SetY(h.pos, y);
    }
    s->pos = s->pl->pos;
    s->f28d4 = 0;
    s->f28d8 = 0.0f;
    if (h.surf != 0xff && !(h.nrm.y < 1e-6f)) {
        fn_8013C2A4(s, h.sub);
        fn_8013C37C(s, &h);
        if (s->solid) {
            Vec3f w = s->solid->spin * s->solid->rot;
            s->pl->spin.Set(0.0f, w.y, 0.0f);
            fn_8013C474(s, s->solid, &s->pos, &s->pl->vel);
        }
        s->onGround = 1;
    } else {
        fn_8013C2A4(s, 0);
        s->onGround = 0;
        s->height = 0.0f;
    }
    s->fallSpeed = s->pl->vel.y;
    s->pl->onGround->Set(s->onGround);
    s->pl->SetControl(1);
    fn_8010F520(s->pl, 0);
    PORT_TEMP0(Event, e);
    e.id = 0;
    s->pl->event->Send(e);
    fn_801150F4(s->pl, "onGround", Bool(s->onGround), 0);
    fn_8011512C(s->pl, "turnRate", 0.0f, 0);
    fn_8011512C(s->pl, "longitudinalSpeed", 0.0f, 0);
    fn_8011512C(s->pl, "verticalSpeed", 0.0f, 0);
    fn_801150F4(s->pl, "underControl", 1, 0);
    s->next = &s->move;
    s->next->Place(pos, yaw);
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000,f1=7.0 PPC_POKE=a1+0=0x92600000,a1+0x2828=0x92610000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000,f1=-2.0 PPC_POKE=a1+0=0x92600000,a1+0x2828=0x92610000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000,f1=-9.0 PPC_POKE=a1+0=0x92600000,a1+0x2828=0x92610000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000,f1=0.5 PPC_POKE=a1+0=0x92600000,a1+0x2828=0x92610000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000,f1=2000.0 PPC_POKE=a1+0=0x92600000,a1+0x2828=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000,f1=2000.0 PPC_POKE=a1+0=0x92600000,a1+0x2828=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000,f1=7.0 PPC_POKE=a1+0=0x92600000,a1+0x2828=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000,f1=0.5 PPC_POKE=a1+0=0x92600000,a1+0x2828=0x92610000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000,f1=7.0 PPC_POKE=a1+0=0x92600000,a1+0x2828=0x92610000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000,f1=-9.0 PPC_POKE=a1+0=0x92600000,a1+0x2828=0
