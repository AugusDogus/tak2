#include "port/types.h"
struct Cmd { S32 a; S32 p4; S32 p8; S32 pc; S32 p10; S32 p14; };
struct P { U16 h; char pad[6]; U32 fl; S32 pc; };
struct E { char pad[8]; S32 f8; char pad2[8]; GP(P) p; S32 f18; };
struct O { U32 n; S32 f4; char pad[4]; GP(E) e; };
struct Sub { char pad[4]; S32 f4; };
extern "C" {
extern S32 lbl_80405844;
void Profiler_Start(int);
void Profiler_Stop(int);
void AnimPose__ClearBoneChannels(void*);
void fn_802AFA00(void*);
void* AnimPose__Create(int);
void fn_802AF9C8(void*);
void fn_802AFBEC(void*, int, int, int, int, int, int, int);
Cmd* fn_802B0F80(O*, int, int);
void fn_802B0010(P*, int);
int Animation__IsFinished(P*);
int Animation__GetLength(int);
void AnimMixer__RemoveAnimation(O*, int, int);
}
extern "C" int fn_802B0D6C(O* o, int dt, int b)
{
    Profiler_Start(0xd);
    int r = 0;
    AnimPose__ClearBoneChannels((void*)o->f4);
    lbl_80405844 = lbl_80405844 + 1;
    Cmd* c;
    while ((c = fn_802B0F80(o, lbl_80405844, 0)) != 0) {
        fn_802AFBEC((void*)o->f4, c->p10, c->p8, c->pc, c->p14, c->a, dt, b);
        r = 1;
    }
    void* v = 0;
    fn_802AFA00((void*)o->f4);
    lbl_80405844 = lbl_80405844 + 1;
    AnimPose__ClearBoneChannels((void*)o->f4);
    while ((c = fn_802B0F80(o, lbl_80405844, 1)) != 0) {
        if (!v)
            v = AnimPose__Create(((Sub*)o->f4)->f4);
        fn_802AFBEC(v, c->p10, c->p8, c->pc, c->p14, c->a, dt, b);
        r = 1;
    }
    if (v) {
        fn_802AFA00(v);
        fn_802AF9C8(v);
    }
    for (unsigned i = 0; i < o->n; i++) {
        E* e = &o->e[i];
        if (e->f8 && e->p && ((e->p->fl ^ 1) & 1)) {
            fn_802B0010(e->p, dt);
            if (Animation__IsFinished(e->p)) {
                unsigned fl = e->p->fl;
                if (fl & 0x40) {
                    if (dt < 0)
                        e->p->h = Animation__GetLength(e->p->pc);
                    else
                        e->p->h = e->p->h - Animation__GetLength(e->p->pc);
                } else if (fl & 4)
                    AnimMixer__RemoveAnimation(o, e->f18, 0x14);
            }
        }
    }
    Profiler_Stop(0xd);
    return r;
}
