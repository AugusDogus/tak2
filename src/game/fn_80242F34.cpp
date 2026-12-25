#include "port/types.h"
#include "game/vtab.h"
struct Clock { char pad[0x1c]; F32 dt; };
struct Item0 {
    char pad[0x30];
    VS8(a) VS8(b) VS8(c) VS1(d)
    virtual void Begin();
    virtual void Step(float);
    virtual void End(float);
    virtual void Finish(float);
};
struct Item : Item0 { char pad1[0x7c - 0x34]; F32 step; char pad2[0x188 - 0x80]; S32 busy; };
struct Node { GP(Item) o; char pad[0x10]; GP(Node) next; };
struct List { GP(Node) head; };
extern "C" {
extern Clock gTime;
int fn_80243220(List*, S32*);
void fn_80245948(List*, int);
}
// Advances every item by the frame time in steps of the smallest item step; a step that collides is
// bisected until the contact time is known to 0.01.
extern "C" void fn_80242F34(List* l)
{
    Node* n;
    float mn = 100.0f;
    for (n = l->head; n; n = n->next) {
        float s = n->o->step;
        if (!(s >= mn)) mn = s;
    }
    float t = 0.0f;
    float end = gTime.dt;
    do {
        float t0 = t;
        t += mn;
        if (!(t <= end)) t = end;
        for (n = l->head; n; n = n->next) {
            Item* it = n->o;
            it->Begin();
            it->busy = 1;
        }
        float lo = t0;
        float hi = t;
        float d;
        for (;;) {
            d = t - t0;
            for (n = l->head; n; n = n->next) n->o->Step(d);
            S32 hit = 0;
            int res = 0;
            if (!(d <= 0.0f)) res = fn_80243220(l, &hit);
            if ((res == 0 && t >= hi) || res == 1) {
                for (n = l->head; n; n = n->next) n->o->busy = 0;
                if (hit) fn_80245948(l, hit);
                break;
            }
            if (!(hi - lo > 0.01f)) {
                float rem = end - t;
                for (n = l->head; n; n = n->next) n->o->busy = 0;
                for (n = l->head; n; n = n->next) n->o->End(d);
                for (n = l->head; n; n = n->next) n->o->Finish(rem);
                return;
            }
            if (res == 2) hi = t;
            else lo = t;
            t = (lo + hi) * 0.5f;
        }
        for (n = l->head; n; n = n->next) n->o->End(d);
    } while (t < end);
}
