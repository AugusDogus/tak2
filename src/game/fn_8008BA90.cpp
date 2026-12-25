#include "port/types.h"
#include "math/vec.h"
extern "C" void* fn_801BA0CC(int, int);
struct SPos { char pad[0x30]; F32 x, y, z; Vec3f Pos() const { return Vec3f(x, y, z); } };
struct Ob { U8 a, b; U16 flags; char pad[0xc]; SPos m; Vec3f Pos() const { return m.Pos(); } void SetFlag(int f) { flags |= f; } };
struct N { GP(Ob) o; S32 a; Vec3f p; GP(N) next; void Link(GP(N)* l) { next = *l; *l = this; } void* operator new(unsigned int n) { return fn_801BA0CC(n, 8); }  };
extern "C" char lbl_803558BC[]; extern "C" char lbl_803D53E4[];
extern "C" int fn_8018E650(char*, const char*, ...);   // sprintf
extern "C" char* fn_801CBA50(char*, const char*, const char*, int);
extern "C" void fn_8008BA90(char* name, GP(N)* list) { int done = 0; int i = 0; char buf[56]; do { fn_8018E650(buf, lbl_803558BC, name, i++); Ob* o = (Ob*)fn_801CBA50(lbl_803D53E4, buf, 0, 0); if (!o) { fn_8018E650(buf, lbl_803558BC, name, i++); o = (Ob*)fn_801CBA50(lbl_803D53E4, buf, 0, 0); if (!o) done = 1; } if (o) { N* n = new N; if (n) { n->o = o; n->next = *list; n->a = 0; *list = n; n->p = o->Pos(); o->SetFlag(1); } } } while (!done); }
