// ppcdiff-run: --sane PPC_VRET=3
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92005bc4=0x92100000,0x92100080=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=1 PPC_VRET=10 PPC_POKE=0x92005bc4=0x92100000,0x92100080=0x92110000,0x920060fc=1,0x8040572C=0x92200000,0x92005bdc=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0 PPC_VRET=10 PPC_POKE=0x92005bc4=0x92100000,0x92100080=0x92110000,0x920060fc=1,0x8040572C=0x92200000,0x92005bdc=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0 PPC_VRET=10 PPC_POKE=0x92005bc4=0x92100000,0x92100080=0x92110000,0x920060fc=1,0x8040572C=0x92200000,0x92005bdc=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=1 PPC_VRET=10 PPC_POKE=0x92005bc4=0x92100000,0x92100080=0x92110000,0x920060fc=1,0x8040572C=0x92200000,0x92005bdc=0,0x92005be4=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=1 PPC_VRET=10 PPC_POKE=0x92005bc4=0x92100000,0x92100080=0x92110000,0x920060fc=1,0x8040572C=0x92200000,0x92005bdc=0,0x92005be4=0,0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0x28
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=1 PPC_VRET=10 PPC_POKE=0x92005bc4=0x92100000,0x92100080=0x92110000,0x920060fc=1,0x8040572C=0x92200000,0x92005bdc=0,0x92005be4=2,0x92005be0=0x92400000,0x92400004=0x92410000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=1 PPC_VRET=10 PPC_POKE=0x92005bc4=0x92100000,0x92100080=0x92110000,0x920060fc=1,0x8040572C=0x92200000,0x92005bdc=0,0x92005be4=2,0x92005be0=0x92400000,0x92400004=0x92410000,0x92410000=0,0x92410004=0,0x92410008=0
// ppcdiff: vfill=0 vstk=0
#include "port/types.h"
#include "game/vtab.h"
struct FollowCam {
    char p0[0xfc];
    F32 yaw;                             // +0xfc
    char p100[4];
    F32 height;                          // +0x104
    char p108[0x14c - 0x108];
    F32 dist;                            // +0x14c
};
extern "C" {
void fn_800FE714(FollowCam*, int, float, float);
void fn_800FE834(FollowCam*, int, float);
void fn_800FE91C(FollowCam*, int, float);
FollowCam* fn_8021467C(void*, int);      // camera mode object by id
}
struct CamMode { char pad[0xc]; VS4(a) virtual int Id(); };
struct CamCtl {
    char p0[0x70];
    char modes[0x10];                    // +0x70
    GP(CamMode) cur;                     // +0x80
    int Mode() { if (!cur) return 0; return cur->Id(); }
};
struct Entry { F32 back, height, dist; GP(void) owner; };
struct Stack {
    GP(GP(Entry)) data;
    S32 count;
    GP(Entry)& operator[](int i) { return data[i]; }
};
struct Player {
    char p0[0x5bc4];
    GP(CamCtl) cam;                      // +0x5bc4
    char p5bc8[8];
    F32 back, height, dist;              // +0x5bd0
    S32 active;                          // +0x5bdc
    Stack stack;                         // +0x5be0
    char p5be8[0x60fc - 0x5be8];
    S32 index;                           // +0x60fc
};
struct CamRec { char p0[0x84]; S32 snap; char p88[0xe0 - 0x88]; };
struct Level { char p0[4]; S32 id; };
struct Game { char p0[0x3a0]; GP(Level) level; };
extern "C" GP(Game) lbl_80404F64;
extern "C" GP(CamRec) lbl_8040572C;
// Overrides (on) or restores the settings of the player's follow camera (mode 10): the top entry of the override
// stack applies (components near 0 are left alone), else the defaults of the level.
extern "C" void fn_8010F7AC(Player* p, int on)
{
    CamCtl* ctl = p->cam;
    if (ctl->Mode() != 10) return;
    FollowCam* c = fn_8021467C(ctl->modes, 10);
    if (on && !p->active) {
        p->back = c->yaw;
        p->height = c->height;
        p->dist = c->dist;
        lbl_8040572C[p->index].snap = 1;
        int i = p->stack.count - 1;
        if (i >= 0) {
            if (__builtin_fabsf(p->stack[i]->dist) >= 1e-7f) fn_800FE91C(c, 1, p->stack[i]->dist);
            if (__builtin_fabsf(p->stack[i]->height) >= 1e-7f) fn_800FE834(c, 1, p->stack[i]->height);
            if (__builtin_fabsf(p->stack[i]->back) >= 1e-7f) fn_800FE714(c, 1, p->stack[i]->back, 1.0f);
        } else {
            fn_800FE91C(c, 1, 2.0f);
            if (lbl_80404F64->level->id == 40) fn_800FE834(c, 1, 1.0f);
            else fn_800FE834(c, 1, 3.0f);
            fn_800FE714(c, 1, -3.0f, 1.0f);
        }
        lbl_8040572C[p->index].snap = 0;
        p->active = 1;
    } else if (p->active && !on) {
        lbl_8040572C[p->index].snap = 1;
        fn_800FE714(c, 2, p->back, 1.0f);
        fn_800FE834(c, 2, p->height);
        fn_800FE91C(c, 2, p->dist);
        lbl_8040572C[p->index].snap = 0;
        p->active = 0;
    }
}
