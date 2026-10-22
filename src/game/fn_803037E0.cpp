#include "port/types.h"
extern "C" void fn_802BDE44(char*);
extern "C" void fn_802BDD70(char*, int, int, int, int, int, int, int);
extern "C" void fn_803037E0(char* p, int n) { for (int i = 0; i < PORT_F(S32, p, 0x1dc); i++) fn_802BDE44(p + 0x204 + i * 0x1c); if (PORT_F(S16, p, 0x43c)) fn_802BDE44(p + 0x41c); for (int i = 0; i < n; i++) { char* L = PORT_F(GP(char), PORT_F(GP(char), p, 0x40), 0x10); int j = i; while (j < 0) j += PORT_F(S32, L, 4); GP(char)* d = PORT_F(GP(GP(char)), L, 0); while (j >= PORT_F(S32, L, 4)) j -= PORT_F(S32, L, 4); char* e = d[j]; char* s = p + 0x294 + i * 0x1c; fn_802BDE44(s); fn_802BDD70(s, 0, PORT_F(S16, e, 0x44), 3, 0, 0, 1, PORT_F(U8, e, 0x9b)); } }
