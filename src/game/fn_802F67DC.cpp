#include "port/types.h"
extern "C" { char* fn_802F71E4(void* a, void* b); void fn_802BDD70(void* p, int i, short id, int b6, int b7, int b8, int b9, int b10); }
struct L { GP(char) head; GP(char) tail; S32 pad; S32 count; };
extern "C" char* fn_802F67DC(char* o) {
    char* n = fn_802F71E4(*(GP(void)*)o, o);
    if (n) {
        S32* sub = (S32*)(n + 0x4c);
        int zero = 0;
        sub[1] = *(S32*)(o + 0x3c);
        sub[2] = zero;
        char* s = o + 0xc;
        fn_802BDD70(sub, 0, *(S16*)(s + 6), (unsigned char)s[8], (unsigned char)s[10], (unsigned char)s[11], 1, (unsigned char)s[9]);
        *(S32*)(n + 0x70) = *(S32*)(o + 0xc);
        L* l = (L*)(o + 0x40);
        if (l->head == 0) {
            l->tail = n; l->head = n;
            *(S32*)(n + 0x7c) = zero; *(S32*)(n + 0x80) = zero;
        } else {
            *(S32*)(n + 0x7c) = zero;
            *(GP(char)*)(n + 0x80) = l->tail;
            *(GP(char)*)(l->tail + 0x7c) = n;
            l->tail = n;
        }
        l->count = l->count + 1;
    }
    return n;
}
