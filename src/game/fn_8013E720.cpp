#include "port/types.h"
struct St { char pad[0x1b8]; S32 state; };
struct Player { char pad[0x34]; char pos[0x5bc4]; GP(St) st; };
struct P { GP(Player) pl; char p4[0xec]; GP(char) xf0; char pf4[0x3c]; S32 state; F32 time; };
extern "C" char lbl_8035F9D0[];
extern "C" F32 lbl_803D527C[];
extern "C" int CAvatar_StartAnimation(Player*, int, int, int, int, int);
extern "C" int ParticleEffect_Spawn(char*, char*, int, int, int, float, float, int, float, float, int, int, int, int);
extern "C" int Sfx_Play3DAtPos(char*, char*, int);
extern "C" void fn_80131DD0(char*);
extern "C" void fn_8013E720(P* p)
{
    if (p->pl->st->state != p->state) {
        CAvatar_StartAnimation(p->pl, 0xf000, 1, 1, 0, 1);
        p->state = p->pl->st->state;
        p->time = lbl_803D527C[0];
        ParticleEffect_Spawn(lbl_8035F9D0, p->pl->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
        Sfx_Play3DAtPos(lbl_8035F9D0, p->pl->pos, 0);
    }
    fn_80131DD0(p->xf0);
}
