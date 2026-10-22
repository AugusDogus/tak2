#include "port/types.h"
// ppcdiff-coverage: the uncovered instructions are the ring index wraps (the index runs 0..count-1, never outside)
// ppcdiff-run: PPC_FEWVALS=2
struct Ring {
    GP(S32) data;
    S32 count;
    int& Get(int i) {
        Ring* q = this;
        int n = q->count;
        while (i < 0) i += n;
        while (i >= n) i -= n;
        return q->data[i];
    }
};
struct O { char pad[0x188]; GP(Ring) ring; };
extern "C" int fn_80268F20(int);
extern "C" int fn_8025D08C(O* o)
{
    int sum = 0;
    for (int i = 0; i < o->ring->count; i++) sum += fn_80268F20(o->ring->Get(i));
    return sum;
}
