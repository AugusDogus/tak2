#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0xc]; virtual void F(int); };
extern "C" GP(V) lbl_803A14E4[];
extern "C" void fn_800EE01C(void) { int z = 0; for (int i = 0; i < 10; i++) { V* o = lbl_803A14E4[i]; if (o) { o->F(3); lbl_803A14E4[i] = (V*)z; } } }
