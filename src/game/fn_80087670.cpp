#include "port/types.h"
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
extern Flags kLayer1FBFFFFF, kLayer00400000;
extern GP(char) gConsole;
extern char lbl_80355004[];
extern Name5 lbl_80355058[];
extern char lbl_803BF66C[];
Rec* FindActorTypeInfo(const char*);
void CmdCon__PrintNotify(char*, char*, ...);
int strlen(const char*);
void strncat(char*, const char*, int);
void fn_8020206C(char*, const char*);
void CSimple_UpdateCollisionMask(char*);
char* CSimple__ctor(void*);
char* CFloater__ctor(void*);
char* CMover__ctor(void*);
char* CTeeter__ctor(void*);
char* CTrampoline__ctor(void*);
char* CPickup__ctor(void*);
char* CRope__ctor(void*);
char* CPlant__ctor(void*);
char* CFighter__ctor(void*);
char* CDevice__ctor(void*);
char* CTriggerBox__ctor(void*);
char* CExploder__ctor(void*);
char* CVolTrigger__ctor(void*);
char* CZipline__ctor(void*);
char* CSuspensionBridge__ctor(void*);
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
extern "C" char* CreateActorByTypeName(const char* name)
{
    Rec* r = FindActorTypeInfo(name);
    if (!r) {
        CmdCon__PrintNotify(gConsole, lbl_80355004, name);
        return 0;
    }
    *(Name5*)lbl_803BF66C = lbl_80355058[0];
    char* o = 0;
    strncat(lbl_803BF66C, name, 15 - strlen(lbl_803BF66C));
    switch (r->kind) {
    case 0:
        o = CSimple__ctor(::operator new(0x40c));
        break;
    case 1:
        o = CFloater__ctor(::operator new(0x4ec));
        break;
    case 2:
        o = CMover__ctor(::operator new(0x5cc));
        break;
    case 3:
        o = CTeeter__ctor(::operator new(0x564));
        break;
    case 4:
        o = CTrampoline__ctor(::operator new(0x500));
        break;
    case 5:
        o = CPickup__ctor(::operator new(0x648));
        break;
    case 6:
        o = CRope__ctor(::operator new(0x648));
        break;
    case 7:
        o = CPlant__ctor(::operator new(0x45c));
        break;
    case 8:
        o = CFighter__ctor(::operator new(0x7c8));
        break;
    case 9:
        o = CDevice__ctor(::operator new(0x598));
        break;
    case 10:
        o = CTriggerBox__ctor(::operator new(0x548));
        break;
    case 11:
        o = CExploder__ctor(::operator new(0x7b8));
        break;
    case 12:
        o = CVolTrigger__ctor(::operator new(0x484));
        break;
    case 13:
        o = CZipline__ctor(::operator new(0x508));
        break;
    case 14:
        o = CSuspensionBridge__ctor(::operator new(0x76c));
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
        F(Flags, o, 0x37c) = f & (kLayer1FBFFFFF | kLayer00400000);
        CSimple_UpdateCollisionMask(o);
    }
    return o;
}
