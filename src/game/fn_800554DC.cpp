#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Slot { F32 t; S32 a, b; };
struct Timers { S32 a, b; Slot s[0x43]; };
extern "C" {
void CGameMgr_ShowHint(void*, int, float, int);
}

// Count down the 67 slot timers and the main timer; when the main timer runs out, reset.
extern "C" void fn_800554DC(char* p, float dt) {
    if (dt == 0.0f) return;
    Timers* q = (Timers*)p;
    for (int i = 0; i < 0x43; i++) {
        if (q->s[i].t > 0.0f) {
            q->s[i].t -= dt;
            if (q->s[i].t < 0.0f) q->s[i].t = 0.0f;
        }
    }
    if (F(float, p, 0x328) > 0.0f) {
        F(float, p, 0x328) -= dt;
        if (!(F(float, p, 0x328) > 0.0f)) {
            F(int, p, 0x32c) = 0;
            F(float, p, 0x328) = 0.0f;
            CGameMgr_ShowHint(p, 0, 0.0f, 0);
        }
    }
}
