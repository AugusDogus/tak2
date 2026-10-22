#include "port/types.h"
extern "C" { extern char lbl_80379610[]; void fn_801BB9E0(void*); void fn_801BBA44(void*); }
struct S {
    GP(void) vt;
    GP(void) buf;
    S32 n1;
    S32 n2;
    GP(GP(void)) a1;
    GP(GP(void)) a2;
    GP(void) obj;
};
extern "C" void fn_801B5168(S* s, int flags) {
    s->vt = lbl_80379610;
    fn_801BB9E0(s->obj);
    int i;
    for (i = 0; i < s->n1; i++) fn_801BB9E0(s->a1[i]);
    if (s->a1) fn_801BBA44(s->a1);
    s->a1 = 0;
    s->n1 = 0;
    for (i = 0; i < s->n2; i++) fn_801BB9E0(s->a2[i]);
    if (s->a2) fn_801BBA44(s->a2);
    s->a2 = 0;
    s->n2 = 0;
    if (s->buf) {
        fn_801BBA44(s->buf);
        s->buf = 0;
    }
    if (flags & 1) fn_801BB9E0(s);
}
