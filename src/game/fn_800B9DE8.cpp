// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000934=1,0x92000870=1,0x92000a7c=0x92100000,0x92000894=2,0x9200089c=0x92200000,0x920008a0=0x92210000,0x92200928=0x10,0x92210928=0x11,0x92200928=0x11,0x92210928=0x11 PPC_RET=fn_800DA7AC=0x92300000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000934=1,0x92000870=1,0x92000a7c=0x92100000,0x92000894=2,0x9200089c=0x92200000,0x920008a0=0x92210000,0x92200928=0x10,0x92210928=0x11,0x92200928=0x10,0x92210928=0x5 PPC_RET=fn_800DA7AC=0x92300000
// ppcdiff-run: PPC_POKE=a1+0x960=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=2
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x870=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000934=1,0x92000870=1,0x92000a7c=0x92100000,0x92000894=0 PPC_RET=fn_800DA7AC=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000934=1,0x92000870=1,0x92000a7c=0x92100000,0x92000894=2,0x9200089c=0x92200000,0x920008a0=0x92210000,0x92200928=0x10,0x92210928=0x11 PPC_RET=fn_800DA7AC=0x92300000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000934=1,0x92000870=1,0x92000a7c=0x92100000,0x92000894=2,0x9200089c=0x92200000,0x920008a0=0x92210000,0x92200928=0x10,0x92210928=0x11,0x92300928=1,0x92000034=0,0x92000038=0,0x9200003c=0,0x92300034=0x3f800000,0x92300038=0,0x9230003c=0 PPC_RET=fn_800DA7AC=0x92300000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000934=1,0x92000870=1,0x92000a7c=0x92100000,0x92000894=2,0x9200089c=0x92200000,0x920008a0=0x92210000,0x92200928=0x10,0x92210928=0x11,0x92300928=1,0x92000034=0,0x92000038=0,0x9200003c=0,0x92300034=0x42c80000,0x92300038=0,0x9230003c=0 PPC_RET=fn_800DA7AC=0x92300000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000934=1,0x92000870=1,0x92000a7c=0x92100000,0x92000894=2,0x9200089c=0x92200000,0x920008a0=0x92210000,0x92200928=0x10,0x92210928=0x11,0x92300928=2 PPC_RET=fn_800DA7AC=0x92300000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000934=1,0x92000870=1,0x92000a7c=0x92100000,0x92000894=3,0x9200089c=0x92200000,0x920008a0=0x92210000,0x920008a4=0x92220000,0x92200928=0x10,0x92210928=0x11,0x92220928=0x10
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000934=1,0x92000870=1,0x92000a7c=0x92100000,0x92000894=2,0x9200089c=0x92200000,0x920008a0=0x92210000,0x92200928=0x10,0x92210928=3 PPC_AFTER=fn_800D3024:a1+0x894=0 PPC_RET=fn_800DA7AC=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000934=1,0x92000870=1,0x92000a7c=0x92100000,0x92000894=1,0x9200089c=0x92200000,0x92200928=0x10,0x92300928=1 PPC_RET=fn_800DA7AC=0x92300000 PPC_CMPVALS=1
// ppcdiff-plain: off the helper count +0x894 is random memory; the runs set it
#include "port/types.h"
#include "math/vec.h"
struct AnimState { char p0[0xa]; S16 id; };
struct AnimCtl { char p0[0xf0]; GP(AnimState) st; };
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
struct Npc {
    char p0[0x28]; S32 f28;
    char p2c[8]; Vec3f pos;
    char p40[0x24]; Vec3f vel;
    char p70[0x10]; GP(AnimCtl) model;
    char p84[0x2a4 - 0x84]; F32 yaw;
    char p2a8[0x374 - 0x2a8]; S32 f374; S32 f378;
    char p37c[0x534 - 0x37c]; F32 f534;
    char p538[0x7e4 - 0x538]; S32 f7e4;
    char p7e8[0x838 - 0x7e8]; F32 range;
    char p83c[4]; F32 nearRange;
    char p844[0xc]; F32 f850;
    char p854[0x870 - 0x854]; S32 f870;
    char p874[0xc]; S32 armed;
    char p884[4]; F32 stopDist;
    char p88c[8]; S32 helpers; S32 carry; GP(Npc) helper[5];
    char p8b0[0x8dc - 0x8b0]; GP(void) effect;
    char p8e0[8]; S32 sound; S32 sound2;
    char p8f0[0x910 - 0x8f0]; F32 targetY;
    char p914[4]; F32 dist;
    char p91c[0xc]; S32 state;
    char p92c[8]; S32 phase;
    char p938[0xc]; S32 drop; F32 volume; GP(Npc) recruit;
    char p950[0x10]; S32 busy; F32 busyStart;
    char p968[0x10]; Vec3f aim; F32 aimYaw; F32 turn; F32 aimDistSq;
    char p990[0xa20 - 0x990]; S32 fa20;
    char pa24[0xa7c - 0xa24]; GP(void) group;
    char pa80[0x10]; Vec3f startPos;
    char pa9c[0x10]; GP(Vec3f) way[5]; S32 wayIndex;
    int Is(int v) { return state == v; }
    const Vec3f& PosR() const { return pos; }
    int Anim() { return model->st->id; }
};
extern "C" {
void fn_800B5F04(Npc*);
void fn_800B65C8(Npc*, int);            // set state
void fn_800B6808(Npc*, int);            // set action
void fn_800B6830(Npc*, Npc*);          // set +0x94c
void fn_800D3024(Npc*);                 // release the last helper
Npc* fn_800DA7AC(void*, int);           // group: a free member
int fn_8023B8C8(Npc*, int, int, int, int);   // play animation
}
extern "C" void fn_800B9DE8(Npc* s)
{
    if (s->busy != 0) return;
    switch (s->phase) {
    case 0:
        s->f870 = 0;
        fn_800B5F04(s);
        fn_8023B8C8(s, 0x100, 1, 0, 0);
        fn_800B6808(s, 1);
        break;
    case 1:
        if (s->f870 != 0 && s->group != 0) {
            if (s->helpers != 0) {
                int stray = 0;
                for (int i = 0; i < s->helpers; i++) {
                    if (!s->helper[i]->Is(0x10) && !s->helper[i]->Is(0x11)) stray = 1;
                }
                if (stray) {
                    while (s->helpers > 0) fn_800D3024(s);
                }
            }
            if (s->helpers <= 2) {
                Npc* m = fn_800DA7AC(s->group, 0);
                if (m != 0 && m->state == 1) {
                    if (!(LenSq(s->PosR() - m->PosR()) >= 100.0f)) {
                        s->recruit = m;
                        fn_800B65C8(m, 0x10);
                        fn_800B6830(m, s);
                        fn_800B65C8(s, 0x10);
                    }
                    break;
                }
            }
        }
        if (!(s->dist >= s->range)) fn_800B65C8(s, 2);
        break;
    case 2:
        break;
    }
}
