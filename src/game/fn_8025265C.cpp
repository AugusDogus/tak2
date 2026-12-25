// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
typedef struct Node {
    GP(void) f0;
    char pad[16];
    GP(Node) f20;
    char pad2[20];
    GP(Node) f44;
} Node;
extern GP(Node) lbl_80405778;
int fn_8025265C(void *arg) {
    Node *n = lbl_80405778;
    Node *g = n;
    n = n->f44;
    while (n != ((void *)0)) {
        if (arg == n->f0) {
            return 1;
        }
        if (n != ((void *)0)) {
            n = n->f20;
        } else {
            n = g->f44;
        }
    }
    return 0;
}
}
