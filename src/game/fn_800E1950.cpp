#include "port/types.h"
struct A { GP(char) v[1]; GP(char)& operator[](int i) { return v[i]; } };
struct L { GP(A) data; S32 n; };
extern "C" L lbl_803C6098[];
extern "C" void fn_800E16F4(char*);
extern "C" void fn_800E1950(void) { for (int i = 0; i < lbl_803C6098[0].n; i++) { char* o = (*lbl_803C6098[0].data)[i]; if (PORT_F(S32, o, 0x9a4)) fn_800E16F4(o); } }
