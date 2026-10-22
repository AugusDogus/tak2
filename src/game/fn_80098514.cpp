#include "port/types.h"
extern "C" GP(char) lbl_804056A0;
extern "C" const char lbl_80358710[];
extern "C" const char lbl_80358720[];
extern "C" char* fn_802AB650(char*, int);
extern "C" void fn_801C1B80(char*, const char*, ...);
struct A { S32 v[1]; S32& operator[](int i) { return v[i]; } };
extern "C" void fn_80098514(char* p, int i) { char* t = fn_802AB650(p, i); fn_801C1B80(lbl_804056A0, lbl_80358710, PORT_F(S32, t, 4)); for (int k = 0; k < PORT_F(S32, t, 4); k++) fn_801C1B80(lbl_804056A0, lbl_80358720, k, (*PORT_F(GP(A), t, 0))[k]); }
