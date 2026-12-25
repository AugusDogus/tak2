#include "port/types.h"
extern "C" GP(char) gWorld;
extern "C" char lbl_8035E360[];
extern "C" char lbl_8035E370[];
extern "C" void fn_800688C0(char*, int);
extern "C" char* CMenuItem_Printf(char*, ...);
extern "C" void CTextItem_SetText(char*, char*);
extern "C" void fn_802D3DC0(char*);
extern "C" void CMenuItem_Draw(char*);
extern "C" void fn_800F18B4(char* p, int n) { char* t = p + 0x678; fn_800688C0(gWorld, n - 1); CTextItem_SetText(t, CMenuItem_Printf(lbl_8035E360, n)); int c = PORT_F(S32, gWorld, 0x50); if (c > 1) { char* u = p + 0x864; CTextItem_SetText(u, CMenuItem_Printf(lbl_8035E370, n, c)); fn_802D3DC0(u); CMenuItem_Draw(u); } fn_802D3DC0(t); CMenuItem_Draw(t); }
