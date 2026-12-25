// ppcdiff-plain: off the class ids are set by the runs
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x803C5C8C=0x10,0x803C5C90=0xf0,0x803C5D1C=0x11,0x803C5D20=0xff,0x803C5D4C=0x111,0x803C5D50=0xfff,0x803C5D8C=0x12,0x803C5D90=0xff,0x80405C00=0x100,0x92100010=0,0x92100000=0x20,0x9210008c=0,0x92100090=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x803C5C8C=0x10,0x803C5C90=0xf0,0x803C5D1C=0x11,0x803C5D20=0xff,0x803C5D4C=0x111,0x803C5D50=0xfff,0x803C5D8C=0x12,0x803C5D90=0xff,0x80405C00=0x100,0x92100010=0x100,0x92100000=0x10,0x9210008c=1,0x92100090=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x803C5C8C=0x10,0x803C5C90=0xf0,0x803C5D1C=0x11,0x803C5D20=0xff,0x803C5D4C=0x111,0x803C5D50=0xfff,0x803C5D8C=0x12,0x803C5D90=0xff,0x80405C00=0x100,0x92100010=0x100,0x92100000=0x11,0x9210008c=1,0x92100090=5
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x803C5C8C=0x10,0x803C5C90=0xf0,0x803C5D1C=0x11,0x803C5D20=0xff,0x803C5D4C=0x111,0x803C5D50=0xfff,0x803C5D8C=0x12,0x803C5D90=0xff,0x80405C00=0x100,0x92100010=0,0x92100000=0x111,0x9210008c=0,0x92100090=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x803C5C8C=0x10,0x803C5C90=0xf0,0x803C5D1C=0x11,0x803C5D20=0xff,0x803C5D4C=0x111,0x803C5D50=0xfff,0x803C5D8C=0x12,0x803C5D90=0xff,0x80405C00=0x100,0x92100010=0,0x92100000=0x12,0x9210008c=0,0x92100090=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x803C5C8C=0x10,0x803C5C90=0xf0,0x803C5D1C=0x11,0x803C5D20=0xff,0x803C5D4C=0x111,0x803C5D50=0xfff,0x803C5D8C=0x12,0x803C5D90=0xff,0x80405C00=0x100,0x92100010=0x100,0x92100000=0x13,0x9210008c=0,0x92100090=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x803C5C8C=0x10,0x803C5C90=0xf0,0x803C5D1C=0x11,0x803C5D20=0xff,0x803C5D4C=0x111,0x803C5D50=0xfff,0x803C5D8C=0x12,0x803C5D90=0xff,0x80405C00=0x100,0x92100010=0x100,0x92100000=0x211,0x9210008c=0,0x92100090=0
// ppcdiff: vfill=1 vstk=1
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
extern TypeId lbl_803C5C8C[], lbl_803C5D1C[], lbl_803C5D4C[], lbl_803C5D8C[];
extern char lbl_803D5340[];              // message hub
void fn_801150F4(void*, const char*, int, int);
int fn_8018E650(char*, const char*, ...);   // sprintf
void fn_801CA6EC(void*, int, void*, void*, void*);  // send a message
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
    if ((o->flags & lbl_80405C00).v == 0) fn_801150F4(s->player, "rollHitWall", 1, 0);
    if (!o->Is(lbl_803C5C8C[0])) return;
    if (o->Dying()) {
        char buf[0x100];
        fn_8018E650(buf, "Reject %s who is dying", o->Name());
        return;
    }
    if (o->Is(lbl_803C5D1C[0])) {
        fn_801CA6EC(lbl_803D5340, 0x20014, s->player, s, o ? (char*)o + 0x194 : 0);
        if (o->Is(lbl_803C5D4C[0])) s->player->Touch(o);
    } else if (o->Is(lbl_803C5D8C[0])) {
        fn_801CA6EC(lbl_803D5340, 0x20014, s->player, s, o ? (char*)o + 0x348 : 0);
        s->player->Touch(o);
    }
    char buf[0x100];
    fn_8018E650(buf, "Accept %s", o->Name());
}
