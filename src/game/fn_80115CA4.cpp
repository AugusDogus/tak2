#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0xe8]; VS6(a) virtual void F(int, int, int); };
extern "C" F32 lbl_8035FAE4[];
extern "C" F32 lbl_8035FAE8[];
extern "C" F32 lbl_8035FAEC[];
extern "C" F32 lbl_8035FAF0[];
extern "C" S32 lbl_803D5298[];
extern "C" GP(V)* fn_8010F250(char*);
extern "C" void fn_80115CA4(char* p, float s) { int b = 0; int a = 0x3e8; if (!(s >= lbl_8035FAE4[0])) b = 0x1c8; else if (!(s >= lbl_8035FAE8[0])) b = 0x196; else if (!(s >= lbl_8035FAEC[0])) b = 0x150; else if (!(s >= lbl_8035FAF0[0])) { b = 0x150; a = 10; } if (lbl_803D5298[0] && *fn_8010F250(p)) (*fn_8010F250(p))->F(a, b, 0); }
