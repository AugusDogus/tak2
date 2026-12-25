#include "port/types.h"
extern "C" const S32 lbl_80407108;
struct List {
    S32 head, tail, field_8, count;
    void Init() { tail = 0; head = 0; field_8 = 0; count = 0; }
};
struct O { S32 p; List l0; List l1; List l2; S32 g; };
extern "C" O* fn_802DC628(O* o) {
    o->l0.Init();
    o->l1.Init();
    o->l2.Init();
    o->g = lbl_80407108;
    return o;
}
