#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0x30]; VS8(a) VS3(b) virtual void F(int); };
extern "C" char lbl_803D5340[];
extern "C" int fn_801150AC(char*, int);
extern "C" void fn_801CA6EC(char*, int, GP(V)*, char*, int);
extern "C" void fn_801486A4(char* p, int pa4) { if (fn_801150AC(PORT_F(GP(char), p, 0), pa4)) { PORT_F(GP(V), PORT_F(GP(char), p, 0), 0x64d8)->F(0); PORT_F(S32, PORT_F(GP(char), p, 0), 0x64d8) = 0; } else { char* g = PORT_F(GP(char), p, 0); GP(V) t = PORT_F(GP(V), g, 0x64d8); fn_801CA6EC(lbl_803D5340, 0xa0006, &t, g, 0); PORT_F(GP(V), PORT_F(GP(char), p, 0), 0x64d8)->F(1); } }
