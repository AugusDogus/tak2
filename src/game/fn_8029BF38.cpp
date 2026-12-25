#include "port/types.h"
#include "math/vec.h"
struct M4 {
    F32 m[16];
    Vec3f Pos() const { return Vec3f(m[12], m[13], m[14]); }
};
struct Draw { U32 flags; char pad4[0xc]; M4 mtx; };
struct Node { GP(Draw) d; char pad[0xc]; GP(Node) link; };
struct View {
    char pad[0x2c4];
    Vec3f pos;
    char pad2d0[0x10];
    S32 counts[5];
    S32 modes[5];
    F32 steps[5];
};
struct Mgr { char pad[0x3c]; GP(View) view; char pad40[8]; GP(GP(Node)) lists[5]; };
extern "C" Mgr lbl_803D6A08;
extern "C" void fn_8029BF38(Node* n, Draw* q, int idx)
{
    if (lbl_803D6A08.view->counts[idx] == 1) {
        n->link = lbl_803D6A08.lists[idx][0];
        lbl_803D6A08.lists[idx][0] = n;
    } else {
        Vec3f p = q->mtx.Pos();
        Vec3f d = lbl_803D6A08.view->pos - p;
        float len = d.Length();
        if (q->flags & 0x8010) len += 1.0f;
        len /= lbl_803D6A08.view->steps[idx];
        int k = (int)len;
        if (k >= lbl_803D6A08.view->counts[idx]) k = lbl_803D6A08.view->counts[idx] - 1;
        n->link = lbl_803D6A08.lists[idx][k];
        lbl_803D6A08.lists[idx][k] = n;
    }
}
