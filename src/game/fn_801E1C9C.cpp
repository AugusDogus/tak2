// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
extern S32 kClass_Simple[];
extern GP(void) gActorMgr;
void fn_80202124(void*);
}
// Clears the count, then walks the list calling fn_80202124 for each node whose first word matches the mask test.
extern "C" void PropertyStream__Close(S32 *arg0) {
    void *head;
    void *node;
    void *obj;
    head = gActorMgr;
    *arg0 = 0;
    node = PORT_F(GP(void), head, 20);
    if (node == 0) {
        return;
    }
    do {
        obj = PORT_F(GP(void), node, 0);
        if ((*(S32*)obj & kClass_Simple[1]) == kClass_Simple[0]) {
            fn_80202124(obj);
        }
        {
            void *list;
            list = gActorMgr;
            if (node != 0) {
                node = PORT_F(GP(void), node, 20);
            } else {
                node = PORT_F(GP(void), list, 20);
            }
        }
    } while (node != 0);
}
