#include "port/types.h"
#include "game/curnode.h"
struct LH { GP(CurNode) head; GP(CurNode) tail; S32 pad; S32 count; };
extern "C" { extern LH lbl_803D40C4; extern GP(CurNode) lbl_80405F20; void Task__Kill(CurNode*); }
// Kill every task whose id bits under `mask` equal `val & mask`.
extern "C" void Task__KillMatching(int val, int mask) {
    CurNode* n = lbl_803D40C4.head;
    int want = val & mask;
    for (;;) {
        if (!n) return;
        if (n == lbl_80405F20 || want != (n->id & mask)) {
            n = n->next;
        } else {
            CurNode* c = n;
            n = n->next;
            Task__Kill(c);
        }
    }
}
