// ppcdiff-sweep: args=a2 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x10082,a4=0x0 PPC_POKE=0x92000000=0x92100000,0x920000f0=0x92200000,0x921003e0=0x92300000,0x92300004=0x92310000,0x92310008=0,0x9231000c=0x93000008,0x92400058=0x3f800000,0x9240005c=0x40000000,0x92400060=0xc0400000,0x92200538=0x92400000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x10082,a4=0x0 PPC_POKE=0x92000000=0x92100000,0x920000f0=0x92200000,0x921003e0=0x92300000,0x92300004=0x92310000,0x92310008=0,0x9231000c=0x93000008,0x92400058=0x3f800000,0x9240005c=0x40000000,0x92400060=0xc0400000,0x92200538=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x10021,a4=0x0 PPC_POKE=0x92000000=0x92100000,0x920000f0=0x92200000,0x921003e0=0x92300000,0x92300004=0x92310000,0x92310008=0,0x9231000c=0x93000008,0x92400058=0x3f800000,0x9240005c=0x40000000,0x92400060=0xc0400000,0x92200538=0x92400000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x10021,a4=0x0 PPC_POKE=0x92000000=0x92100000,0x920000f0=0x92200000,0x921003e0=0x92300000,0x92300004=0x92310000,0x92310008=0,0x9231000c=0x93000008,0x92400058=0x3f800000,0x9240005c=0x40000000,0x92400060=0xc0400000,0x92200538=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x10077,a4=0x0 PPC_POKE=0x92000000=0x92100000,0x920000f0=0x92200000,0x921003e0=0x92300000,0x92300004=0x92310000,0x92310008=0,0x9231000c=0x93000008,0x92400058=0x3f800000,0x9240005c=0x40000000,0x92400060=0xc0400000,0x92200538=0x92400000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x10077,a4=0x0 PPC_POKE=0x92000000=0x92100000,0x920000f0=0x92200000,0x921003e0=0x92300000,0x92300004=0x92310000,0x92310008=0,0x9231000c=0x93000008,0x92400058=0x3f800000,0x9240005c=0x40000000,0x92400060=0xc0400000,0x92200538=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x1002c,a4=0x0 PPC_POKE=0x92000000=0x92100000,0x920000f0=0x92200000,0x921003e0=0x92300000,0x92300004=0x92310000,0x92310008=0,0x9231000c=0x93000008,0x92400058=0x3f800000,0x9240005c=0x40000000,0x92400060=0xc0400000,0x92200538=0x92400000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x1002c,a4=0x0 PPC_POKE=0x92000000=0x92100000,0x920000f0=0x92200000,0x921003e0=0x92300000,0x92300004=0x92310000,0x92310008=0,0x9231000c=0x93000008,0x92400058=0x3f800000,0x9240005c=0x40000000,0x92400060=0xc0400000,0x92200538=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x10023,a4=0x92400000 PPC_POKE=0x92000000=0x92100000,0x920000f0=0x92200000,0x921003e0=0x92300000,0x92300004=0x92310000,0x92310008=0,0x9231000c=0x93000008,0x92400058=0x3f800000,0x9240005c=0x40000000,0x92400060=0xc0400000,0x92200538=0x92400000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x10023,a4=0x92500000 PPC_POKE=0x92000000=0x92100000,0x920000f0=0x92200000,0x921003e0=0x92300000,0x92300004=0x92310000,0x92310008=0,0x9231000c=0x93000008,0x92400058=0x3f800000,0x9240005c=0x40000000,0x92400060=0xc0400000,0x92200538=0x92400000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x10099,a4=0x0 PPC_POKE=0x92000000=0x92100000,0x920000f0=0x92200000,0x921003e0=0x92300000,0x92300004=0x92310000,0x92310008=0,0x9231000c=0x93000008,0x92400058=0x3f800000,0x9240005c=0x40000000,0x92400060=0xc0400000,0x92200538=0x92400000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x10099,a4=0x0 PPC_POKE=0x92000000=0x92100000,0x920000f0=0x92200000,0x921003e0=0x92300000,0x92300004=0x92310000,0x92310008=0,0x9231000c=0x93000008,0x92400058=0x3f800000,0x9240005c=0x40000000,0x92400060=0xc0400000,0x92200538=0x0
#include "port/types.h"
#include "math/vec.h"
struct Player;
struct Ride;
struct Handle;
extern "C" {
extern char lbl_803D5340[];   // message dispatcher
int fn_801187FC(Player*, int, int, int, int, int);
void* fn_8012A2F0(Handle*);
void fn_801CA6EC(void*, int, void*, void*, void*);   // post event
void fn_8012A15C(Handle*, void*);
void fn_80121568(Ride*);
}
struct Rot : Mtx33 { Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); } };
struct Mount { char p0[0x40]; Rot rot; };
struct Handle { char p0[0x538]; GP(Mount) ridden; };
struct Probe { char pad[4]; virtual void Set(S32* v); };
struct Player {
    char p0[0x34];
    Vec3f pos;
    char p40[0x24];
    Vec3f vel;
    char p70[0x3e0 - 0x70];
    GP(Probe) under;
};
struct Ride {
    GP(Player) pl;
    char p4[0xec];
    GP(Handle) handle;
    char pf4[0x80];
    F32 speed;
    char p178[0x18];
    S32 f190;
};
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void AddY(Vec3f& v, float y) { v.y += y; }
// Handle the HUD button message `msg` (obj = the object it concerns).
extern "C" void fn_80121098(Ride* s, U32 msg, int, Mount* obj)
{
    Vec3f v;
    switch (msg & 0xffff) {
    case 0x82:
        s->speed = 0.0f;
        s->f190 = 0;
        fn_801187FC(s->pl, 0x2900, 1, 1, 0, 1);
        break;
    case 0x21:
        if (s->handle->ridden) fn_801CA6EC(lbl_803D5340, 0x30021, 0, s, fn_8012A2F0(s->handle));
        break;
    case 0x77:
        if (s->handle->ridden) {
            fn_801187FC(s->pl, 0x1b00, 1, 1, 0, 1);
            v = s->handle->ridden->rot.Fwd();
            v.Normalize();
            v = v * 30.0f;
            SetY(v, 3.5f);
            s->pl->vel = v;
            AddY(s->pl->pos, 1.0f);
            PORT_TEMP0(S32, off);
            off = 0;
            s->pl->under->Set(&off);
            fn_80121568(s);
        }
        break;
    case 0x2c:
        if (s->handle->ridden) {
            fn_801187FC(s->pl, 0x1b00, 1, 1, 0, 1);
            v = s->handle->ridden->rot.Fwd();
            v.Normalize();
            v = v * 7.0f;
            SetY(v, 2.0f);
            s->pl->vel = v;
            AddY(s->pl->pos, 0.5f);
            PORT_TEMP0(S32, off);
            off = 0;
            s->pl->under->Set(&off);
            fn_80121568(s);
        }
        break;
    case 0x23:
        if (obj == s->handle->ridden) fn_8012A15C(s->handle, 0);
        break;
    }
}
