#include "port/types.h"
struct LH { GP(char) head; GP(char) tail; S32 owns; S32 count; };
extern "C" { extern LH lbl_803D40B4; extern LH lbl_803D40C4; extern LH lbl_803D40D4; extern LH lbl_803D40E4; }
static inline void Zero(LH* l) {
    l->head = 0; l->tail = 0; l->owns = 0; l->count = 0;
}
// Empty a list whose nodes keep prev/next at the given offsets: delete owned nodes, otherwise just
// clear their links.
#define DRAIN(L, PO, NO) \
    { LH* l = &L; \
    if (l->owns && L.head) { \
        do { \
            char* n = l->head; \
            l->head = *(GP(char)*)(n + NO); \
            if (l->tail == n) l->tail = *(GP(char)*)(n + PO); \
            else *(GP(char)*)(*(GP(char)*)(n + NO) + PO) = *(GP(char)*)(n + PO); \
            if (l->owns) delete n; \
            else { *(GP(char)*)(n + PO) = 0; *(GP(char)*)(n + NO) = 0; } \
            l->count--; \
        } while (l->head); \
    } }
extern "C" void fn_801BD064(int a, int b) {
    if (b == 0xffff) {
        if (a) {
            Zero(&lbl_803D40B4);
            Zero(&lbl_803D40C4);
            Zero(&lbl_803D40D4);
            Zero(&lbl_803D40E4);
        } else {
            DRAIN(lbl_803D40E4, 4, 8)
            DRAIN(lbl_803D40D4, 4, 8)
            DRAIN(lbl_803D40C4, 4, 8)
            DRAIN(lbl_803D40B4, 0x20, 0x24)
        }
    }
}
