// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
#define F(e, t, o) (*(t)((char*)(e) + (o)))
typedef struct V3 { F32 x, y, z; } V3;
typedef struct Emitter { GP(void) actor; S32 player; S32 voice; } Emitter;
void DebugPrintf(char*, ...);
int CActor_GetBoneMatrix(void*, char*, U8*);
void *fn_8023BAB8(void*, void*, int);
int SfxPlayer__StartVoice(int, int);
int SfxPlayer__StopVoice(int, void*);
int fn_80264A50(int, int);
int fn_8026410C(int, int, void*);
}
extern "C" void CActorSoundEmitter__PlayVoice(Emitter *self, char *name) {
    V3 pos;
    V3 *pp;
    struct { U8 b; U8 p[7]; } bn;
    V3 tmp;
    V3 *pt;
    int eff;
    void *vt;
    if (self->voice != 0) {
        if (fn_80264A50(self->player, self->voice) == 0) {
            SfxPlayer__StopVoice(self->player, &self->voice);
        } else if (self->voice != 0) {
            DebugPrintf("CActorSoundEmitter::PlayVoice() : effect dropped (voice already playing): %s.\n", name);
            return;
        }
    }
    vt = F(self->player, GP(void)*, 0x3C);
    eff = ((int (*)(void*, char*))F(vt, GP(void)*, 0x14))((char*)self->player + F(vt, S16*, 0x10), name);
    if (eff == 0) {
        DebugPrintf("CActorSoundEmitter::PlayVoice() : missing effect: %s.\n", name);
    }
    pp = &pos;
    pos.x = 0.0f;
    pp->y = 0.0f;
    pp->z = 0.0f;
    if (CActor_GetBoneMatrix(self->actor, "head", &bn.b) != 0) {
        pt = &tmp;
        fn_8023BAB8(pt, self->actor, bn.b);
        *pp = *pt;
    } else {
        DebugPrintf("CActorSoundEmitter::PlayVoice() : missing head bone.\n");
    }
    fn_8026410C(self->player, eff, &pos);
    if (SfxPlayer__StartVoice(self->player, eff) == 0) {
        DebugPrintf("CActorSoundEmitter::PlayVoice() : voice effect dropped (play failed): %s.\n", name);
    }
    self->voice = eff;
}
