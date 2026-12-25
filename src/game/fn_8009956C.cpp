#include "port/types.h"
extern "C" char lbl_8036A348[];
extern "C" void fn_8009962C(char*, int, int, int);
extern "C" void fn_802A57D4(char*, int);
extern "C" void EventListener__Destroy(char*, int);
extern "C" void fn_8009956C(char* p, int f) { PORT_F(GP(char), p, 0x18) = lbl_8036A348; if (PORT_F(S32, p, 0x118)) { fn_8009962C(p, 0xffff0054, 0, 0); fn_802A57D4(p + 0x1c, 3); } EventListener__Destroy(p, f); }
