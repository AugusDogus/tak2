#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "game/vtab.h"
struct TypeId { S32 value, mask; };
struct BodyVt {
    U32 type;
    char pad4[0x30 - 4];
    VS8(a) VS8(b) VS8(c) VS1(d)
    virtual void Begin();
    virtual void Step(float dt);
    virtual void End(float dt);
    virtual void Finish(float rest);
};
struct Body : BodyVt {
    char pad34[0x7c - 0x34];
    F32 step;
    char pad80[0x188 - 0x80];
    S32 moving;
    char pad18c[0x250 - 0x18c];
    S32 f250;
    char pad254[0x268 - 0x254];
    S32 f268;
    void SetMoving(int m) { moving = m; }
    int Asleep() const
    {
        int r = 0;
        if (f268 || !f250) r = 1;
        return r;
    }
};
struct Node { GP(Body) body; char pad4[0x14 - 4]; GP(Node) next; };
struct World { GP(Node) first; };
struct Clock { char pad[0x1c]; F32 dt; };
struct List;
extern "C" {
extern TypeId lbl_803C5D1C[];
extern Clock lbl_803D525C;
unsigned fn_80252904(World*, Body*, GP(List)*);
void fn_80253468(World*, Body*, List*);
}
static inline int IsType(Body* b, TypeId* t) { return (b->type & t->mask) == t->value; }
// Moves every body through the frame in its own time steps; a step that hits something is halved until it fits.
extern "C" void fn_802526A4(World* w)
{
    Node* n = w->first;
    while (n) {
        Body* b = n->body;
        if (IsType(b, lbl_803C5D1C) && b->Asleep()) {
            n = n->next;
            continue;
        }
        float end = lbl_803D525C.dt;
        float t = 0.0f;
        float step = b->step;
        do {
            float t0 = t;
            t += step;
            if (!(t <= end)) t = end;
            float lo = t0;
            float hi = t;
            b->Begin();
            b->SetMoving(1);
            float dt;
            for (;;) {
                dt = t - t0;
                b->Step(dt);
                GP(List) hits = 0;
                unsigned r = 0;
                if (!(dt <= 0.0f)) r = fn_80252904(w, b, &hits);
                if (!(r & 4) && (t >= hi || (r & 2))) {
                    b->SetMoving(0);
                    if (hits) fn_80253468(w, b, hits);
                    goto done;
                }
                if (!(hi - lo > 0.01f)) {
                    b->SetMoving(0);
                    b->End(dt);
                    b->Finish(end - t);
                    return;
                }
                if (r & 4) hi = t;
                else lo = t;
                t = (lo + hi) * 0.5f;
            }
        done:
            b->End(dt);
        } while (t < end);
        n = n->next;
    }
}
