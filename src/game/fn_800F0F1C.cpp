#include "port/types.h"
extern "C" GP(char) lbl_80404EDC;
struct A { S32 v[1]; S32& operator[](int i) { return v[i]; } };
extern "C" int fn_800F0F1C(int i) { switch ((*(A*)(lbl_80404EDC + 0xf4))[i]) { case 1: return 4; case 2: return 8; case 5: return 5; case 3: return 7; case 4: return 6; case 6: return 10; case 7: return 9; case 8: return 11; } return 4; }
