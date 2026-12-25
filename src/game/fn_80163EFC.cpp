#include "port/types.h"
extern "C" char gEvents[];
extern "C" F32 lbl_803D527C[];
extern "C" GP(char) gGame;
extern "C" void CEventDispatcher_Send(char*, int, int, int, char*);
extern "C" void CGameMgr_ShowHint(char*, int, float, int);
struct O { char pad[0x150]; S32 state; S32 id; char p2[0xc]; GP(char) obj; char p3[0xc]; F32 time; };
extern "C" void fn_80163EFC(O* p) {
    if (p->state != 7) return;
    char* o = p->obj;
    CEventDispatcher_Send(gEvents, 0x200b9, 0, p->id, o ? o + 0x194 : 0);
    p->state = 9;
    p->time = lbl_803D527C[0] + 2.0f;
    CGameMgr_ShowHint(gGame + 0x516c, 0, 0.0f, 0);
}
