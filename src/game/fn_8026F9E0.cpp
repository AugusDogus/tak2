#include "port/types.h"
struct V { F32 x, y, z; };
struct Box { V a, b; };
extern "C" { extern F32 lbl_80383154[]; }
extern "C" void AABB__SetEmpty(Box* p)
{
    float c = lbl_80383154[0];
    V t;
    p->a.x = c;
    p->a.y = c;
    p->a.z = c;
    t.x = -c;
    t.y = -c;
    t.z = -c;
    p->b = t;

}
