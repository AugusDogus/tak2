// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
typedef int (*CountFn)(void *);

int EzNode__GetDescendantCount(void *node) {
    int count = 0;
    void *child = PORT_F(GP(void), node, 4);

    if (child != 0) {
        do {
            void *iface = PORT_F(GP(void), child, 16);
            CountFn fn = (CountFn)PORT_F(GP(void), iface, 132);
            int adj = (int)PORT_F(S16, iface, 128);
            int ret = fn((char *)child + adj);
            int tmp = count + 1;

            count = tmp + ret;
            child = PORT_F(GP(void), child, 8);
        } while (child != 0);
    }
    return count;
}
}
