#include "port/types.h"
struct Globals { char pad[0x3dc]; GP(char) players[2]; U32 count; char* Get(U32 i) { return i < count ? players[i] : 0; } };
extern "C" Globals* lbl_80404F64;
extern "C" char lbl_803BF0E0[];
extern "C" char lbl_80358680[];
extern "C" int fn_802AB650(char*, int);
extern "C" char* fn_802AB73C(char*, int, S32*);
extern "C" void fn_8003371C(char*, char*, int);
extern "C" int fn_80190C20(char*, char*);
extern "C" void fn_80146D00(char*, int);
extern "C" void fn_80096D50(char* p, int i) { int k = fn_802AB650(p, i); S32 own; char* h = fn_802AB73C(p, i, &own); fn_8003371C(lbl_803BF0E0, h, k); if (!fn_80190C20(h, lbl_80358680)) fn_80146D00(lbl_80404F64->Get(0) + 0x115c, 0x16); if (own && h) delete[] h; }
