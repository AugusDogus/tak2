#include "port/types.h"
#include "game/vtab.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Sub { F32 k; F32 t0; VS2(a) virtual float Eval(float t); };
struct SubD : Sub { S32 pad; F32 len; };
extern "C" {
extern const F32 lbl_80381D38[];
extern const F32 lbl_80381D3C[];
extern const F32 lbl_80381D40[];
int fn_8026556C(void*);
void AmbientMixer__SwitchToPendingTrack(void*, unsigned);
int fn_802648D4(void*, void*, float);
void AmbientMixer__StartTrack(void*, float);
unsigned AmbientMixer__ComputeNextTriggerTime(void*, unsigned);
int AmbientTrack__HasRepeatDelay(void*);
void AmbientMixer__StopVoices(void*);
void AmbientMixer__BeginFadeOut(void*, unsigned);
}
extern "C" void fn_80264E3C(char* o, unsigned t)
{
    int st = F(int, o, 0xc);
    if (st == 0) {
        if (fn_8026556C(o + 0x70) != 1)
            AmbientMixer__SwitchToPendingTrack(o, t);
    } else if (st == 1) {
        SubD* s = (SubD*)(o + 0x10);
        float ft = (float)t * lbl_80381D38[0];
        float v = s->k * s->Eval(ft - s->t0);
        if (F(void*, o, 0)) {
            fn_802648D4(F(void*, o, 0), F(void*, o, 4), v);
            fn_802648D4(F(void*, o, 0), F(void*, o, 8), v);
        }
        if (!(ft - s->t0 - s->len <= lbl_80381D3C[0]))
            F(int, o, 0xc) = 2;
    } else if (st == 3) {
        SubD* s = (SubD*)(o + 0x24);
        float ft = (float)t * lbl_80381D38[0];
        float v = s->k * s->Eval(ft - s->t0);
        if (F(void*, o, 0)) {
            fn_802648D4(F(void*, o, 0), F(void*, o, 4), v);
            fn_802648D4(F(void*, o, 0), F(void*, o, 8), v);
        }
        if (!(ft - s->t0 - s->len <= lbl_80381D3C[0]))
            AmbientMixer__StopVoices(o);
    } else if (st == 2) {
        unsigned a8 = F(unsigned, o, 0xa8);
        if (a8 && t > a8) {
            AmbientMixer__StartTrack(o, lbl_80381D40[0]);
            F(unsigned, o, 0xa8) = AmbientMixer__ComputeNextTriggerTime(o, t);
        }
        if (fn_8026556C(o + 0x70) != 1) {
            if (AmbientTrack__HasRepeatDelay(o + 0x38))
                AmbientMixer__StopVoices(o);
            else
                AmbientMixer__BeginFadeOut(o, t);
        }
    }
}
