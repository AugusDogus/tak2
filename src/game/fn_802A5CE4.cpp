// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
typedef struct Node {
    GP(void) f0;
    char pad[16];
    GP(struct Node) f20;
    char pad2[20];
    GP(struct Node) f44;
} Node;
extern GP(Node) lbl_80405778;
}
extern "C" int fn_802A5CE4(void *arg) {
    Node *n = lbl_80405778;
    Node *g = n;
    n = n->f20;
    while (n != 0) {
        if (n->f0 == arg) {
            return 1;
        }
        if (n != 0) {
            n = n->f20;
        } else {
            n = g->f20;
        }
    }
    return 0;
}
