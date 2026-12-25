#include "port/types.h"
#include "game/vtab.h"
struct Clock { char pad[0x1c]; F32 dt; };
extern "C" Clock gTime;
struct Ob {
    char d[0x30];
    VS8(f0)
    VS7(f1)
    virtual void s15(float f);
};
struct Ob2 : Ob { char pad[0x7c - 0x34]; F32 f7c; char pad2[0x94 - 0x80]; S32 c94; };
struct N { GP(Ob2) o; char pad[0x10]; GP(N) next; };
struct L { GP(N) head; };
extern "C" void fn_8023E234(L* l) {
    N* n = l->head;
    while (n) {
        Ob2* o = n->o;
        if (o->c94) {
            float hi = gTime.dt;
            float v = o->f7c;
            float t = 0.0f;
            do {
                float d = hi - t;
                if (!(d <= v)) d = v;
                o->s15(d);
                t += v;
            } while (t < hi);
        }
        n = n->next;
    }
}
