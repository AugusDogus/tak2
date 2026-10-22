#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
extern "C" {
void* memmove(void*, const void*, unsigned long);
void* memset(void*, int, unsigned long);
}
struct Sub { char pad[0xc]; char member[4]; };
struct Msg {
    F32 in;                            // +0x00 fade-in time left
    F32 hold;                          // +0x04 hold time left
    F32 out;                           // +0x08 fade-out time
    char pad0c[8];
    F32 t;                             // +0x14 time in the current phase
    F32 alpha;                         // +0x18
    char pad1c[0x14];
    GP(Sub) sub;                            // +0x30
    char pad34[4];
    S32 persistent;                      // +0x38
};
struct Arr {
    GP(GP(Msg)) data;
    S32 count;
    S32 cap;
    S32 x0c;
    S32 clear;                           // +0x10 zero the freed slot
    Msg*& At(int i)
    {
        while (i < 0) i += count;
        while (i >= count) i -= count;
        return data[i];
    }
    void Remove(int i)
    {
        if (i < 0) i = count - 1;
        else if (i >= count) return;
        int n = count - (i + 1);
        if (n > 0) memmove(&data[i], &data[i + 1], n * 4);
        count--;
        if (clear) memset(&data[count], 0, 4);
    }
};
struct Owner { GP(Arr) arr; S32 owns; };
struct Clock { char pad[0xc]; U32 ms; char pad10[0xc]; F32 dt; char pad20[0x1c]; S32 running; };
extern "C" {
extern S32 lbl_804060F8;                 // debug overlay on
extern S32 lbl_80406108;                 // use the real-time clock
extern Clock lbl_803D525C;
extern Owner lbl_803E748C, lbl_803E7494, lbl_803E749C, lbl_803E74A4;
void fn_802EA61C(char*, int);            // member dtor
void fn_801BB9E0(void*);                 // operator delete
}
// Advance a message by dt (fade in, hold, fade out); 0 when it has faded out.
static inline int Alive(Msg* m, float dt)
{
    m->t += dt;
    if (m->persistent) return 1;
    float t = m->t;
    float in = m->in;
    if (t > in && in > 0.0f) {
        m->in = 0.0f;
        m->t = t - in;
    } else if (m->in == 0.0f && m->t > m->hold && m->hold > 0.0f) {
        float r = m->t - m->hold;
        m->hold = 0.0f;
        m->t = r;
    }
    if (m->in > 0.0f) {
        m->alpha = 1.0f - (m->in - m->t) / m->in;
        return 1;
    }
    if (m->hold > 0.0f) {
        m->alpha = 1.0f;
        return 1;
    }
    float out = m->out;
    float tt = m->t;
    if (!(tt > out)) {                   // also keeps a NaN time, as the original's bgt does
        m->alpha = (out - tt) / out;
        return 1;
    }
    m->alpha = (out - tt) / out;
    return 0;
}
// Age the messages of one list and remove the finished ones.
static inline void Age(Owner* o, float dt)
{
    for (int i = o->arr->count - 1; i >= 0; i--) {
        Msg* m = o->arr->At(i);
        int keep = Alive(m, dt);
        if (!keep) {
            if (o->owns) {
                GP(Msg)* p = &o->arr->At(i);
                if (p && *p) {
                    Msg* x = *p;
                    Sub* s = x->sub;
                    if (s) {
                        fn_802EA61C(s->member, 2);
                        fn_801BB9E0(s);
                    }
                    fn_801BB9E0(x);
                }
            }
            o->arr->Remove(i);
        }
    }
}
// Age the four debug message lists.
extern "C" void fn_802F9D98(void)
{
    if (!lbl_804060F8) return;
    float dt = 0.0f;
    if (lbl_803D525C.running) {
        if (lbl_80406108) dt = (float)lbl_803D525C.ms * 0.001f;
        else dt = lbl_803D525C.dt;
    }
    Age(&lbl_803E748C, dt);
    Age(&lbl_803E7494, dt);
    Age(&lbl_803E749C, dt);
    Age(&lbl_803E74A4, dt);
}
