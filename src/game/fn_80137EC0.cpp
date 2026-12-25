#include "port/types.h"
struct TypeId { U32 value, mask; };
struct Flags {
    U32 v;
    Flags() {}
    Flags(const Flags& o) : v(o.v) {}
    Flags operator&(const Flags& o) const { Flags r(*this); r.v &= o.v; return r; }
};
extern "C" {
extern const Flags lbl_80405C00;
extern TypeId kClass_Actor[], kClass_Simple[], kClass_Mover[], kClass_Catapult[];
extern char gEvents[];              // message hub
void CActor_SetAnimScriptVarInt(void*, const char*, int, int);
int sprintf(char*, const char*, ...);   // sprintf
void CEventDispatcher_Send(void*, int, void*, void*, void*);  // send a message
}
struct Obj;
struct Probe { char pad[4]; virtual void Set(GP(Obj)* v); };
struct Player { char p0[0x3d8]; GP(Probe) probe; void Touch(Obj* o) { PORT_TEMP0(GP(Obj), v); v = o; probe->Set(&v); } };
struct Def { char p0[0x20]; char name[1]; };
struct Model { char p0[0x94]; GP(Def) def; };
struct Obj {
    U32 type; char p4[0xc]; Flags flags; char p14[0x80 - 0x14]; GP(Model) model; char p84[8]; S32 maxHealth; S32 health;
    bool Dying() { return maxHealth != 0 && health <= 0; }
    const char* Name() { return model->def->name; }
    bool Is(const TypeId& t) const { return (type & t.mask) == t.value; }
};
struct Ability { GP(Player) player; };
// The ability of player s->player touches object o: shows the "use" prompt unless o is flagged, then messages the
// listener of a live creature (+0x194) or vehicle (+0x348) and hands it to the probe of the player.
extern "C" void fn_80137EC0(Ability* s, Obj* o)
{
    if ((o->flags & lbl_80405C00).v == 0) CActor_SetAnimScriptVarInt(s->player, "rollHitWall", 1, 0);
    if (!o->Is(kClass_Actor[0])) return;
    if (o->Dying()) {
        char buf[0x100];
        sprintf(buf, "Reject %s who is dying", o->Name());
        return;
    }
    if (o->Is(kClass_Simple[0])) {
        CEventDispatcher_Send(gEvents, 0x20014, s->player, s, o ? (char*)o + 0x194 : 0);
        if (o->Is(kClass_Mover[0])) s->player->Touch(o);
    } else if (o->Is(kClass_Catapult[0])) {
        CEventDispatcher_Send(gEvents, 0x20014, s->player, s, o ? (char*)o + 0x348 : 0);
        s->player->Touch(o);
    }
    char buf[0x100];
    sprintf(buf, "Accept %s", o->Name());
}
