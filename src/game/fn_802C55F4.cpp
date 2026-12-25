// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
void SpatialGrid__AddToCellList(void *arg0, void *arg1) {
    int i;

    for (i = 0; i < PORT_F(S32, arg0, 4); i++) {
        if (PORT_F(GP(GP(void)), arg0, 0)[i] == 0) {
            PORT_F(GP(GP(void)), arg0, 0)[i] = arg1;
            return;
        }
    }
}
}
