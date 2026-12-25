// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
extern S32 lbl_803C5D1C[];
extern GP(void) lbl_80405778;
void fn_80202124(void*);
}
// Clears the count, then walks the list calling fn_80202124 for each node whose first word matches the mask test.
extern "C" void fn_801E1C9C(S32 *arg0) {
    void *head;
    void *node;
    void *obj;
    head = lbl_80405778;
    *arg0 = 0;
    node = PORT_F(GP(void), head, 20);
    if (node == 0) {
        return;
    }
    do {
        obj = PORT_F(GP(void), node, 0);
        if ((*(S32*)obj & lbl_803C5D1C[1]) == lbl_803C5D1C[0]) {
            fn_80202124(obj);
        }
        {
            void *list;
            list = lbl_80405778;
            if (node != 0) {
                node = PORT_F(GP(void), node, 20);
            } else {
                node = PORT_F(GP(void), list, 20);
            }
        }
    } while (node != 0);
}
