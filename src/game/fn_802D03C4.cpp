#include "port/types.h"
struct Anim;
struct Model { char p0[0xf4]; char a[0x30]; char b[0x30]; };
struct Node { char p0[0x18]; char f18[0x34]; F32 f4c, f50; char p54[0x128]; GP(Model) m; };
struct Obj { char p0[0xaa88]; GP(Node) n; F32 c[4]; };
extern "C" { void fn_802C6DA8(void* p, float a, float b); void fn_802C71EC(void* p, int a); void UiAnimator__Restart(void* p, int a); void CMenuItem_SetColor(void* p, float a, float b, float c, float d); }
extern "C" void fn_802D03C4(Obj* o) {
    Node* n = o->n;
    if (n) {
        fn_802C6DA8(n->m->a, 0.0f, n->f4c);
        fn_802C6DA8(n->m->a, 0.0f, 1.0f);
        fn_802C71EC(n->m->a, 1);
        UiAnimator__Restart(n->m->a, 0);
        fn_802C6DA8(n->m->b, 0.0f, n->f50);
        fn_802C6DA8(n->m->b, 0.0f, 1.0f);
        fn_802C71EC(n->m->b, 1);
        UiAnimator__Restart(n->m->b, 0);
        CMenuItem_SetColor(n->f18, o->c[0], o->c[1], o->c[2], o->c[3]);
    }
}
