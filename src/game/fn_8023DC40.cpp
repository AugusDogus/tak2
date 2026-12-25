// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_VRET=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_RET=fn_802649BC=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_RET=fn_80264A50=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_VRET=0
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
#define F(e, t, o) (*(t)((char*)(e) + (o)))
typedef struct V3 { F32 x, y, z; } V3;
typedef struct Emitter { GP(void) actor; S32 player; S32 voice; } Emitter;
void fn_801B77D8(char*, ...);
int fn_8023B958(void*, char*, U8*);
void *fn_8023BAB8(void*, void*, int);
int fn_802649BC(int, int);
void fn_80264AB4(int, void*);
int fn_80264A50(int, int);
void fn_8026410C(int, int, void*);
}
extern "C" void fn_8023DC40(Emitter *self, char *name) {
    V3 pos;
    V3 *pp;
    struct { U8 b; U8 p[7]; } bn;
    V3 tmp;
    V3 *pt;
    int eff;
    void *vt;
    if (self->voice != 0) {
        if (fn_80264A50(self->player, self->voice) == 0) {
            fn_80264AB4(self->player, &self->voice);
        } else if (self->voice != 0) {
            fn_801B77D8("CActorSoundEmitter::PlayVoice() : effect dropped (voice already playing): %s.\n", name);
            return;
        }
    }
    vt = F(self->player, GP(void)*, 0x3C);
    eff = ((int (*)(void*, char*))F(vt, GP(void)*, 0x14))((char*)self->player + F(vt, S16*, 0x10), name);
    if (eff == 0) {
        fn_801B77D8("CActorSoundEmitter::PlayVoice() : missing effect: %s.\n", name);
    }
    pp = &pos;
    pos.x = 0.0f;
    pp->y = 0.0f;
    pp->z = 0.0f;
    if (fn_8023B958(self->actor, "head", &bn.b) != 0) {
        pt = &tmp;
        fn_8023BAB8(pt, self->actor, bn.b);
        *pp = *pt;
    } else {
        fn_801B77D8("CActorSoundEmitter::PlayVoice() : missing head bone.\n");
    }
    fn_8026410C(self->player, eff, &pos);
    if (fn_802649BC(self->player, eff) == 0) {
        fn_801B77D8("CActorSoundEmitter::PlayVoice() : voice effect dropped (play failed): %s.\n", name);
    }
    self->voice = eff;
}
