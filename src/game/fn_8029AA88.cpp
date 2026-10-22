#include "port/types.h"
struct View { GP(View) next; char pad[0x318]; S32 kind; U16 id; };
struct Scene { char pad[0x10]; GP(View) views; char pad14[0x18]; S32 active; char pad30[0xc]; S32 x3c; char pad40[0x4c]; S32 frames; };
struct Gfx { char pad[0x34]; char x34[4]; S32 x38; };
extern "C" {
extern Scene lbl_803D6A08;
extern S32 lbl_803D6C44[];
extern Gfx lbl_803A9380;
void fn_802B39F8(int, char*, int);
void fn_8028DFB8(void);
void fn_802C0368(unsigned short, int);
void fn_8029C0F8(View*, int);            // draw view
void fn_802C03B8(void);
}
// Draw the scene views (kind 1 inside their own target first, then kind 0).
extern "C" void fn_8029AA88(void)
{
    Scene* s = &lbl_803D6A08;
    if (!s->active) return;
    s->frames++;
    if (!s->views && !lbl_803D6C44[0]) {
        fn_802B39F8(lbl_803A9380.x38, lbl_803A9380.x34, 0);
        return;
    }
    fn_8028DFB8();
    for (View* v = lbl_803D6A08.views; v; v = v->next) {
        if (v->kind == 1) {
            fn_802C0368(v->id, 0);
            fn_8029C0F8(v, 0);
            fn_802C03B8();
        }
    }
    for (View* v = lbl_803D6A08.views; v; v = v->next)
        if (v->kind == 0) fn_8029C0F8(v, 0);
    lbl_803D6A08.x3c = 0;
}
