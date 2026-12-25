#include "port/types.h"
struct Flag { S32 bits; };   // flag constants are one-member structs
struct Floater {
    char pad0[0x30]; GP(char) vt;
    char pad34[0x128 - 0x34]; S32 flags;
    char pad12c[0x190 - 0x12c]; GP(char) vtActor;
    char pad194[0x1ac - 0x194]; GP(char) vtEvent;
    char pad1b0[0x4ac - 0x1b0]; GP(char) vtPath;
    char pad4b0[4]; S32 unk4b4;
    char pad4b8[0x4d8 - 0x4b8]; S32 unk4d8;
};
extern "C" {
extern char lbl_8037E558[], lbl_8037E538[], lbl_8037E468[], CFloater__vtable[];
extern const Flag lbl_80407070;
extern char kClass_Floater[];
int fn_80201DFC(void* p, void* t);
int fn_801FCE74(void* p);
}
// Constructor: base init with the table, member init, then the sub-object tables and zeroed fields.
extern "C" Floater* CFloater__ctor(Floater* o)
{
    fn_80201DFC(o, kClass_Floater);
    fn_801FCE74((char*)o + 0x40c);
    o->vtActor = lbl_8037E558;
    o->vtEvent = lbl_8037E538;
    o->vtPath = lbl_8037E468;
    o->vt = CFloater__vtable;
    o->flags = lbl_80407070.bits;
    o->unk4b4 = 0;
    o->unk4d8 = 0;
    return o;
}
