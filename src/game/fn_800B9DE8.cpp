#include "port/types.h"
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
#define F(T, p, off) PORT_F(T, p, off)
#include "game/fcmp.h"
extern "C" {
void fn_800B5F04(char* p);
void fn_800B65C8(char*, int);            // set state
void fn_800B6808(char*, int);            // set action
void fn_800B6830(char*, char*);          // set +0x94c
void fn_800D3024(char*);                 // release the last helper
char* fn_800DA7AC(char*, int);           // group: a free member
int fn_8023B8C8(char*, int, int, int, int);   // play animation
}
// Phase step of a creature's leader idle (not while busy). Phase 0 clears +0x870, stops, plays 0x100 (action 1).
// Phase 1, with +0x870 set and a group (+0xa7c): if any of its helpers (+0x89c, count +0x894) is not in state
// 0x10/0x11 all helpers are released; with at most two helpers a free group member in state 1 within 10 is
// recruited (both go to state 0x10, the member targets the leader) - one further away just ends the step.
// Otherwise the creature wakes (state 2) when its target comes within +0x838.
extern "C" void fn_800B9DE8(char* s)
{
    if (F(S32, s, 0x960) != 0) return;
    S32 ph = F(S32, s, 0x934);
    if (ph == 0) {
        F(S32, s, 0x870) = 0;
        fn_800B5F04(s);
        fn_8023B8C8(s, 0x100, 1, 0, 0);
        fn_800B6808(s, 1);
        return;
    }
    if (ph != 1) return;
    if (F(S32, s, 0x870) != 0 && F(GP(char), s, 0xa7c) != 0) {
        S32 n = F(S32, s, 0x894);
        if (n != 0) {
            bool stray = false;
            for (S32 i = 0; i < n; i++) {
                S32 st = F(S32, F(GP(char), s, 0x89c + i * 4), 0x928);
                if (st != 0x10 && st != 0x11) stray = true;
            }
            if (stray && n > 0) {
                do fn_800D3024(s); while (F(S32, s, 0x894) > 0);
            }
        }
        if (F(S32, s, 0x894) <= 2) {
            char* m = fn_800DA7AC(F(GP(char), s, 0xa7c), 0);
            if (m != 0 && F(S32, m, 0x928) == 1) {
                float dx = F(F32, s, 0x34) - F(F32, m, 0x34);
                float dy = F(F32, s, 0x38) - F(F32, m, 0x38);
                float dz = F(F32, s, 0x3c) - F(F32, m, 0x3c);
                if (OGe(dx * dx + dy * dy + dz * dz, 100.0f)) return;
                F(GP(char), s, 0x94c) = m;
                fn_800B65C8(m, 0x10);
                fn_800B6830(m, s);
                fn_800B65C8(s, 0x10);
                return;
            }
        }
    }
    if (!OGe(F(F32, s, 0x918), F(F32, s, 0x838))) fn_800B65C8(s, 2);
}
