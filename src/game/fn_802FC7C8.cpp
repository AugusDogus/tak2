#include "port/types.h"
struct O { char pad[0x3ec]; S32 a; S32 b; S32 c; S32 d; char pad2[4]; S32 f; };
extern "C" void fn_802FC7C8(O* o) {
o->a = 0;
o->c = 0;
o->b = 0;
o->d = 0;
o->f = 0;
}
