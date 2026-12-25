#include "port/types.h"
#include "game/vtab.h"
struct TypeId { U32 value, mask; };
struct Obj;
struct Player;
struct State;
extern "C" {
extern TypeId kClass_Simple[], kClass_Catapult[];
void DebugPrintf(const char*, ...);      // debug print
int ts_GetVarInt(char*, int, const char*);
int fn_8012A15C(State*, Obj*);          // attach to a mount
}
struct Model { char p0[0x104]; U32 flags; };
struct Obj {
    U32 type;
    char p4[0x7c];
    GP(Model) model;
    char p84[0x1fc - 0x84];
    S32 kind;
    char p200[0x300];
    S32 f500;
    char p504[0x74];
    S32 f578;
    char p57c[0x860 - 0x57c];
    S32 f860;
    char p864[0x2c];
    S32 f890;
    char p894[0x2bc4 - 0x894];
    S32 f2bc4;
};
struct ObjProbe { char pad[4]; VS1(a) virtual void Get(GP(Obj)* out); };
struct IntProbe { char pad[4]; VS1(a) virtual void Get(S32* out); };
struct Holder { char p0[0x1b8]; S32 item; int Busy() { int r = 1; if (item == 0) r = 0; return r; } };
struct Player {
    char p0[0x8c];
    S32 maxHealth, health;
    char p94[0x3bc - 0x94];
    GP(IntProbe) grounded;
    char p3c0[0x18];
    GP(ObjProbe) under;
    GP(ObjProbe) mount;
    char p3e0[0x5bf8 - 0x3e0];
    GP(Holder) holder;
    int Dead() { int r = 0; if (maxHealth != 0 && health <= 0) r = 1; return r; }
};
struct Ride { char p0[4]; };
struct State {
    GP(Player) pl;
    char p4[4];
    GP(Ride) cur;
    GP(Ride) next;
    char common[0x1a4];
    char hang[0x104];
    char rideDe[0x128];
    char rideDf[0x158];
    GP(Obj) mount;
    void SetRide(char* r) { cur = next = (Ride*)r; }
};
static inline bool IsType(Obj* o, TypeId* t) { return (o->type & t->mask) == t->value; }
// Looks for something to ride (s = the player's ride handler; returns whether a ride state was
// chosen in s+8 / s+0xc). Dead or item-holding players ride nothing; a ride in progress (s+0x538) stays. The object
// under the player (probe player+0x3d8) decides by class and kind: kinds 0xf, 0x1a, 0x24, 0x26 and class
// kClass_Catapult mount it in the common state s+0x10 when the player is not grounded (probe player+0x3bc) and the
// object is ready; kinds 0xde / 0xdf take their own states s+0x2b8 / s+0x3e0 and remember the object. Otherwise the
// third probe (player+0x3dc) selects the state s+0x1b4.
extern "C" int fn_80129D14(State* s)
{
    if (s->pl->Dead()) return 0;
    if (s->pl->holder->Busy()) return 0;
    if (s->mount) return 1;
    PORT_TEMP0(GP(Obj), under);
    under = 0;
    s->pl->under->Get(&under);
    if (under) {
        PORT_TEMP0(S32, ground);
        s->pl->grounded->Get(&ground);
        Obj* o = under;
        if (IsType(o, kClass_Simple)) {
            switch (o->kind) {
            case 0xf:
                if (ground) return 0;
                s->SetRide(s->common);
                fn_8012A15C(s, o);
                return 1;
            case 0x26:
                if (ground) return 0;
                if (o->f500 == 0) {
                    DebugPrintf("Mounting rhino - not on ground\n");
                    return 0;
                }
                s->SetRide(s->common);
                fn_8012A15C(s, o);
                return 1;
            case 0x24:
                if (ground) return 0;
                if (o->f578) return 0;
                if (ts_GetVarInt((char*)(Model*)o->model, 3, "controlActor")) return 0;
                s->SetRide(s->common);
                fn_8012A15C(s, o);
                return 1;
            case 0x1a:
                if (ground) return 0;
                if (!(o->model->flags & 0x10)) return 0;
                s->SetRide(s->common);
                fn_8012A15C(s, o);
                return 1;
            case 0xde:
                if (o->f890 == 1) return 0;
                if (o->f860 == 0) return 0;
                s->mount = o;
                s->SetRide(s->rideDe);
                fn_8012A15C(s, o);
                return 1;
            case 0xdf:
                s->mount = o;
                s->SetRide(s->rideDf);
                fn_8012A15C(s, o);
                return 1;
            }
        } else if (IsType(o, kClass_Catapult)) {
            if (ground) return 0;
            if (o->f2bc4 == 0) return 0;
            s->SetRide(s->common);
            fn_8012A15C(s, o);
            return 1;
        }
    }
    PORT_TEMP0(GP(Obj), other);
    other = 0;
    s->pl->mount->Get(&other);
    if (other) {
        s->SetRide(s->hang);
        return 1;
    }
    return 0;
}
