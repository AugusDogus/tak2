#include "port/types.h"
#include "math/vec.h"
struct SPos { char pad[0x30]; F32 x, y, z; Vec3f Pos() const { return Vec3f(x, y, z); } };
struct N { GP(char) o; S32 a; Vec3f p; GP(N) next; };
extern "C" char lbl_803558BC[]; extern "C" char lbl_803D53E4[];
extern "C" int fn_8018E650(char*, const char*, ...);   // sprintf
extern "C" char* fn_801CBA50(char*, char*, int, int);
extern "C" void* fn_801BA0CC(int, int);
extern "C" void fn_8008BA90(char* name, GP(N)* list) { int done = 0; int i = 0; do { char buf[56]; fn_8018E650(buf, lbl_803558BC, name, i++); char* o = fn_801CBA50(lbl_803D53E4, buf, 0, 0); if (!o) { fn_8018E650(buf, lbl_803558BC, name, i++); o = fn_801CBA50(lbl_803D53E4, buf, 0, 0); if (!o) { done = 1; continue; } } { N* n = (N*)fn_801BA0CC(0x18, 8); if (n) { n->o = o; n->a = 0; n->next = *list; *list = n; n->p = ((SPos*)(o + 0x10))->Pos(); PORT_F(U16, o, 2) |= 1; } } } while (!done); }
