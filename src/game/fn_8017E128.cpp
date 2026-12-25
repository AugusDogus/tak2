#include "port/types.h"
extern "C" { extern char lbl_80366438[]; void Heap_Delete(void*); void Heap_DeleteArray(void*); }
struct S {
    GP(void) vt;
    GP(void) buf;
    S32 n1;
    S32 n2;
    GP(GP(void)) a1;
    GP(GP(void)) a2;
    GP(void) obj;
};
extern "C" void fn_8017E128(S* s, int flags) {
    s->vt = lbl_80366438;
    Heap_Delete(s->obj);
    int i;
    for (i = 0; i < s->n1; i++) Heap_Delete(s->a1[i]);
    if (s->a1) Heap_DeleteArray(s->a1);
    s->a1 = 0;
    s->n1 = 0;
    for (i = 0; i < s->n2; i++) Heap_Delete(s->a2[i]);
    if (s->a2) Heap_DeleteArray(s->a2);
    s->a2 = 0;
    s->n2 = 0;
    if (s->buf) {
        Heap_DeleteArray(s->buf);
        s->buf = 0;
    }
    if (flags & 1) Heap_Delete(s);
}
