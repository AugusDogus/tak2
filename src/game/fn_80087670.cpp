#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
#define F(T, p, off) PORT_F(T, p, off)
// Bit-flag value type (user copy ctor => results go through stack temporaries).
struct Flags {
    U32 v;
    Flags(unsigned x) : v(x) {}
    Flags(const Flags& o) : v(o.v) {}
    Flags operator|(const Flags& o) const { Flags r(*this); r.v |= o.v; return r; }
    Flags operator&(const Flags& o) const { Flags r(*this); r.v &= o.v; return r; }
};
struct Name5 { char c[5]; };
struct Rec { GP(char) name; S32 id; S32 kind; S32 padc; U32 flags; };
extern "C" {
extern Flags lbl_80405BF0, lbl_80405BE4;
extern GP(char) lbl_804056A0;
extern char lbl_80355004[];
extern Name5 lbl_80355058[];
extern char lbl_803BF66C[];
Rec* fn_80087434(const char*);
void fn_801C1B80(char*, char*, ...);
int fn_80190E70(const char*);
void fn_80190F98(char*, const char*, int);
void fn_8020206C(char*, const char*);
void fn_8020B34C(char*);
char* fn_80201C88(void*);
char* fn_801E200C(void*);
char* fn_801E4310(void*);
char* fn_800A5E60(void*);
char* fn_800A70F8(void*);
char* fn_80099A54(void*);
char* fn_801FF9B0(void*);
char* fn_8009C584(void*);
char* fn_80092A8C(void*);
char* fn_80086B0C(void*);
char* fn_800A98D8(void*);
char* fn_800898EC(void*);
char* fn_800AC0BC(void*);
char* fn_800AD730(void*);
char* fn_800A1D18(void*);
char* fn_800B2608(void*);
char* fn_800B162C(void*);
char* fn_800E1A5C(void*);
char* fn_800DF6B8(void*);
char* fn_800DF2D0(void*);
char* fn_800DDDD4(void*);
char* fn_800F3330(void*);
}
// Create an object by type name: look the type up, construct its class, name it, set its id and
// type flags and register it; 0 (with a warning) for unknown names.
extern "C" char* fn_80087670(const char* name)
{
    Rec* r = fn_80087434(name);
    if (!r) {
        fn_801C1B80(lbl_804056A0, lbl_80355004, name);
        return 0;
    }
    *(Name5*)lbl_803BF66C = lbl_80355058[0];
    char* o = 0;
    fn_80190F98(lbl_803BF66C, name, 15 - fn_80190E70(lbl_803BF66C));
    switch (r->kind) {
    case 0:
        o = fn_80201C88(::operator new(0x40c));
        break;
    case 1:
        o = fn_801E200C(::operator new(0x4ec));
        break;
    case 2:
        o = fn_801E4310(::operator new(0x5cc));
        break;
    case 3:
        o = fn_800A5E60(::operator new(0x564));
        break;
    case 4:
        o = fn_800A70F8(::operator new(0x500));
        break;
    case 5:
        o = fn_80099A54(::operator new(0x648));
        break;
    case 6:
        o = fn_801FF9B0(::operator new(0x648));
        break;
    case 7:
        o = fn_8009C584(::operator new(0x45c));
        break;
    case 8:
        o = fn_80092A8C(::operator new(0x7c8));
        break;
    case 9:
        o = fn_80086B0C(::operator new(0x598));
        break;
    case 10:
        o = fn_800A98D8(::operator new(0x548));
        break;
    case 11:
        o = fn_800898EC(::operator new(0x7b8));
        break;
    case 12:
        o = fn_800AC0BC(::operator new(0x484));
        break;
    case 13:
        o = fn_800AD730(::operator new(0x508));
        break;
    case 14:
        o = fn_800A1D18(::operator new(0x76c));
        break;
    case 15:
        o = fn_800B2608(::operator new(0xae0));
        break;
    case 16:
        o = fn_800B162C(::operator new(0x610));
        break;
    case 17:
        o = fn_800E1A5C(::operator new(0x4ec));
        break;
    case 18:
        o = fn_800DF6B8(::operator new(0x9d0));
        break;
    case 19:
        o = fn_800DF2D0(::operator new(0x5f4));
        break;
    case 20:
        o = fn_800DDDD4(::operator new(0x8d0));
        break;
    case 21:
        o = fn_800F3330(::operator new(0x714));
        break;
    case 22:
        break;
    default:
        break;
    }
    if (o) {
        fn_8020206C(o, name);
        F(S32, o, 0x1fc) = r->id;
        Flags f = (unsigned)r->flags;
        F(Flags, o, 0x37c) = f & (lbl_80405BF0 | lbl_80405BE4);
        fn_8020B34C(o);
    }
    return o;
}
// ppcdiff-sweep: poke=0x92600008 PPC_RET=fn_80087434=0x92600000 PPC_POKE=0x92600004=7 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_80087434=0
