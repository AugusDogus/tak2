#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; VS8(a) VS8(b) VS8(c) VS2(d) virtual void F(char*, int); };
extern "C" int fn_80152B88(char*);
extern "C" void fn_80152BE0(char*, int);
extern "C" int fn_80152A78(char*);
extern "C" void fn_80152A80(char*);
extern "C" void fn_80152AD0(char* p, char* d, int save) { if (save) { PORT_F(S32, d, 0) = fn_80152B88(p); PORT_F(F32, d, 4) = PORT_F(F32, p, 0x684); PORT_F(F32, d, 8) = PORT_F(F32, p, 0x688); PORT_F(F32, d, 0xc) = PORT_F(F32, p, 0x68c); } else { fn_80152BE0(p, PORT_F(S32, d, 0)); PORT_F(F32, p, 0x684) = PORT_F(F32, d, 4); PORT_F(F32, p, 0x688) = PORT_F(F32, d, 8); PORT_F(F32, p, 0x68c) = PORT_F(F32, d, 0xc); } V* o = PORT_F(GP(V), p, 8); o->F(d + fn_80152A78(p), save); fn_80152A80(p); }
