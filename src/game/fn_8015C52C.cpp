// ppcdiff-run: --sane PPC_POKE=a1+0x148=0 PPC_RET=fn_80293088=0x92000000
// ppcdiff-run: --sane PPC_POKE=a1+0x148=0 PPC_RET=fn_80293088=0
// ppcdiff-run: --sane PPC_POKE=a1+0x148=1,a1+0x164=1,a1+0x180=0 PPC_RET=fn_80293088=0x92000000
// ppcdiff-run: --sane PPC_ARGS=a2=1 PPC_RET=fn_80293088=0x92000000
// ppcdiff-run: --sane PPC_ARGS=a2=0 PPC_RET=fn_80293088=0x92000000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92100000 PPC_POKE=0x92100148=0,0x92100000=0x92200000,0x92200080=0x92300000,0x923000f0=0x92400000,0x92400008=0x00006600 PPC_RET=fn_80293088=0x92000000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92100000 PPC_POKE=0x92100148=0,0x92100000=0x92200000,0x92200080=0x92300000,0x923000f0=0x92400000,0x92400008=0x00006601 PPC_RET=fn_80293088=0x92000000
#include "port/types.h"
#include "math/vec.h"
struct Clip { char pad[8]; S16 w8; S16 id; };
struct Model { char pad[0xf0]; GP(Clip) clip; };
struct Player {
    char pad[0x34];
    Vec3f pos;                           // +0x34
    Mtx33 rot;                           // +0x40
    char pad64[0x80 - 0x64];
    GP(Model) model;                     // +0x80
    Vec3f Row(int i) const { return Vec3f(rot.m[i * 3], rot.m[i * 3 + 1], rot.m[i * 3 + 2]); }
};
struct Puff { S32 fx; F32 life; F32 height; Vec3f vel; GP(char) model; };   // 0x1c bytes
struct Flight {
    GP(Player) owner;
    char pad4[0x120 - 4];
    GP(char) model;                      // +0x120
    char pad124[8];
    U8 bone;                             // +0x12c
    char pad12d[0x148 - 0x12d];
    Puff puffs[32];                      // +0x148
    S32 active;                          // +0x4c8
    S32 w4cc;
    F32 life;                            // +0x4d0
};
inline void SetY(Vec3f& v, float y) { v.y = y; }
extern "C" {
Vec3f fn_8023BE98(char*, int);           // node position
int fn_80293088(const char* name, Vec3f* pos, int, int, int, int, int, int, int);
int fn_80294BF0(int);
}
// Spawns a trail puff of the player state (s; owner at +0) in the first free of its 32 slots (+0x148); when all
// are used it only proceeds if forced, replacing slot 0. The effect starts at node +0x12c of the model +0x120;
// the slot keeps the model, the lifetime +0x4d0, a velocity along the owner's forward axis (matrix +0x40 row 2)
// times -0.1 (or 1 during animation 0x6600) with y = -0.2, and the owner's height (+0x38). Sets +0x4c8.
extern "C" void fn_8015C52C(Flight* s, int force)
{
    int i = 0;
    while (i < 32 && s->puffs[i].fx != 0) i++;
    if (i == 32) {
        if (force == 0) return;
        fn_80294BF0(s->puffs[0].fx);
        s->puffs[0].fx = 0;
        i = 0;
    }
    Vec3f p = fn_8023BE98(s->model, s->bone);
    s->puffs[i].fx = fn_80293088("BoomDustTrail", &p, 0, 0, 0, 0, 1, 0, -1);
    if (s->puffs[i].fx != 0) {
        s->puffs[i].model = s->model;
        s->puffs[i].life = s->life;
        float k = -0.1f;
        s->puffs[i].vel = s->owner->Row(2);
        if (s->owner->model->clip->id == 0x6600) k = 1.0f;
        s->puffs[i].vel *= k;
        SetY(s->puffs[i].vel, -0.2f);
        s->puffs[i].height = s->owner->pos.y;
        s->active = 1;
    }
}
