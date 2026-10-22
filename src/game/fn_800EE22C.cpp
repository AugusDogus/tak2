#include "port/types.h"
#include "game/vtab.h"
struct O { char d[0x198]; virtual ~O(); VS5(a) virtual void F6(); VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS7(g) virtual void F54(); };
extern "C" char lbl_8036A2F0[];
extern "C" char lbl_8036A328[];
extern "C" void fn_800EE22C(char* p, int f) { PORT_F(GP(char), p, 0xc) = lbl_8036A2F0; PORT_F(GP(O), p, 0x18)->F54(); PORT_F(GP(O), p, 0x18)->F6(); delete PORT_F(GP(O), p, 0x18); PORT_F(GP(O), p, 0x18) = 0; PORT_F(GP(char), p, 0xc) = lbl_8036A328; if (f & 1) operator delete(p); }
