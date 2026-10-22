#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; VS8(a) VS3(b) virtual void Call(int, int, int, int, int, float, float); };
struct WA { GP(V) v[13]; }; struct O { char pad[0x40c]; WA w; };
extern "C" F32 lbl_8035FA7C[]; extern "C" char lbl_803D5340[];
extern "C" void fn_801CA81C(char*, int, int, char*, char*); extern "C" void fn_801CA6EC(char*, int, int, char*, int);
extern "C" int fn_801148DC(char* p, char* o, int a, int b, int c, int u, int d, float x, float y) { PORT_F(F32, p, 0x6754) = lbl_8035FA7C[0]; bool busy = false; if (PORT_F(S32, o, 0x8c) && PORT_F(S32, o, 0x90) <= 0) busy = true; if (!busy) fn_801CA81C(lbl_803D5340, 0x30037, 0, p, o); fn_801CA6EC(lbl_803D5340, 0x80037, 0, p, 0); if (PORT_F(F32, p, 0x224) == lbl_8035FA7C[0] && PORT_F(S32, p, 0x32c) != 12) ((O*)p)->w.v[PORT_F(S32, p, 0x32c)]->Call(b, c, a, -1, d, y, x); return 1; }
