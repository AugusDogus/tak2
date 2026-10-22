#include "port/types.h"
// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_POKE=a1+0xf0=0x92000000,0x920005bc=1 PPC_RET=fn_8010F1A8=0
// ppcdiff-run: --sane PPC_POKE=a1+0xf0=0x92000000,0x920005bc=1 PPC_RET=fn_8010F1A8=7
// ppcdiff-run: --sane PPC_POKE=a1+0xf0=0x92000000,0x920005bc=0 PPC_RET=fn_8010F1A8=0
// ppcdiff-run: --sane PPC_POKE=a1+0xf0=0x92000000,0x920005bc=0 PPC_RET=fn_8010F1A8=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0xf0=0x92000000,0x920005bc=1 PPC_RET=fn_8010F1A8=1
#define F(T, p, off) PORT_F(T, p, off)
#include "game/vtab.h"
extern "C" {
void fn_8015124C(char*, char*);                       // copy transform
void fn_8010F194(char*, char*);                       // bind a command's path to the player
void fn_8010F210(char*, F32*, F32*);              // out a2=1 a3=1   stick
void fn_80123E18(char*, float, float);                // steer the swim from the stick
int fn_8010F1A8(char*, int);                          // player action flag
void fn_801150F4(char*, const char*, int, int);       // play an animation by name
void fn_801187FC(char*, int, int, int, int, int);     // set the move mode
void fn_80124038(char*);                              // start the dive
void fn_80124098(char*);                              // start the surface swim
extern const F32 lbl_80360A58[];                    // 0.0
extern const char lbl_80360A4C[];                     // "swimCommand"
}
struct Actor { char pad[4]; VS1(a) virtual void Refresh(); };
// Swim command start: copies the actor's transform, rebinds the path, steers from the stick, then either starts
// the scripted swim (actor +0x5bc set: phase 3, swimCommand animation, mode 0x1e00) or the free swim / dive
// (mode 0x1f00) depending on the action button.
extern "C" void fn_80123CB8(char* c)
{
    char* b = c + 8;
    fn_8015124C(F(GP(char), c, 0xf0) + 8, F(GP(char), c, 0xf0) + 0x88);
    F(GP(Actor), c, 0xf0)->Refresh();
    fn_8010F194(F(GP(char), c, 0), b);
    float sx;
    float sy;
    fn_8010F210(F(GP(char), c, 0), &sx, &sy);
    fn_80123E18(c, sx, sy);
    if (F(S32, F(GP(char), c, 0xf0), 0x5bc) != 0) {
        F(GP(char), b, 0x30) = c + 0x134;
        F(GP(char), b, 0x34) = c + 0x114;
        S32 r = fn_8010F1A8(F(GP(char), c, 0), 4);
        if (r) F(S32, c, 0x1a8) = 1; else F(S32, c, 0x1a8) = r;
        F(F32, c, 0x1ac) = F(F32, c, 0x1bc);
        F(F32, c, 0x1e0) = lbl_80360A58[0];
        F(S32, c, 0x1a4) = 3;
        fn_801150F4(F(GP(char), c, 0), lbl_80360A4C, 2, 0);
        fn_801187FC(F(GP(char), c, 0), 0x1e00, 1, 1, 0, 1);
    } else {
        if (fn_8010F1A8(F(GP(char), c, 0), 4)) fn_80124038(c);
        else fn_80124098(c);
        fn_801187FC(F(GP(char), c, 0), 0x1f00, 1, 1, 0, 1);
    }
}
