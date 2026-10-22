#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; VS1(a) virtual void F(S32*); };
extern "C" F32 lbl_8035F4D8[];
extern "C" void fn_801550F8(char*, float);
extern "C" void fn_80130734(char*);
extern "C" void fn_80109888(char*);
extern "C" void fn_80130B38(char*);
extern "C" void fn_80136478(char*);
extern "C" void fn_8010988C(char* p) { fn_801550F8(p + 0x14c, lbl_8035F4D8[0]); if (PORT_F(S32, PORT_F(GP(char), p, 0xf0), 0x2824)) { S32 r; PORT_F(GP(V), PORT_F(GP(char), p, 0), 0x3e0)->F(&r); if (r) fn_80130734(PORT_F(GP(char), p, 0xf0)); else { fn_80109888(p); fn_80130B38(PORT_F(GP(char), p, 0xf0)); } } fn_80136478(PORT_F(GP(char), p, 0xf0)); }
