#include "port/types.h"
struct N { S32 a; GP(N) prev; GP(N) next; char pad[0x28]; };
struct LH { GP(N) head; GP(N) tail; S32 pad; S32 count; };
extern "C" { extern LH lbl_803D40D4; extern GP(N) lbl_80405648; extern S32 lbl_80405F20; void* MemAlloc(int, int); }
extern "C" int Task__InitializePool(int n) {
    N* p = (N*)MemAlloc(n * 0x34, 8);
    lbl_80405648 = p;
    for (int i = 0; i < n; i++) {
        N* h = lbl_803D40D4.head;
        if (!h) {
            lbl_803D40D4.tail = p;
            lbl_803D40D4.head = p;
            p->next = h;
            p->prev = h;
        } else {
            p->next = h;
            p->prev = 0;
            lbl_803D40D4.head->prev = p;
            lbl_803D40D4.head = p;
        }
        lbl_803D40D4.count++;
        p++;
    }
    lbl_80405F20 = 0;
    return 0;
}
