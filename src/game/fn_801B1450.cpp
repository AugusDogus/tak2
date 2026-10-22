#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" { extern Vec3f lbl_803D3C40; extern F32 lbl_804055D0; }
struct El { char pad[0x28]; GP(Vec3f) v; char pad2[0x30]; };
struct List { char pad[8]; GP(El) arr; U32 n; };
struct Sub { char pad[4]; GP(List) l; S32 has; };
extern "C" int fn_801B1450(char* p, Vec3f* d) {
    F(Vec3f, p, 0x21c) += *d;
    F(Vec3f, p, 0x34) += *d;
    F(Vec3f, p, 0x2ac) += *d;
    Sub* s = (Sub*)(p + 0x190);
    List* l = 0;
    if (s->has) l = s->l;
    if (l) {
        for (unsigned i = 0; i < l->n; i++) *l->arr[i].v += *d;
    }
    Vec3f t = *d * lbl_803D3C40;
    F(float, p, 0x340) += -F(float, p, 0x19c) * lbl_804055D0 * t.Ref().Sum();
    return 1;
}
