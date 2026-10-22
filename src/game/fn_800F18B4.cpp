#include "port/types.h"
extern "C" GP(char) lbl_80404F64;
extern "C" char lbl_8035E360[];
extern "C" char lbl_8035E370[];
extern "C" void fn_800688C0(char*, int);
extern "C" char* fn_802D6284(char*, ...);
extern "C" void fn_802D7018(char*, char*);
extern "C" void fn_802D3DC0(char*);
extern "C" void fn_802D2A60(char*);
extern "C" void fn_800F18B4(char* p, int n) { char* t = p + 0x678; fn_800688C0(lbl_80404F64, n - 1); fn_802D7018(t, fn_802D6284(lbl_8035E360, n)); int c = PORT_F(S32, lbl_80404F64, 0x50); if (c > 1) { char* u = p + 0x864; fn_802D7018(u, fn_802D6284(lbl_8035E370, n, c)); fn_802D3DC0(u); fn_802D2A60(u); } fn_802D3DC0(t); fn_802D2A60(t); }
