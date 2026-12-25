// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
float Path__DistanceSquared(void *, int, int);

int SplinePath__FindNearestControlPoint(void *arg0, int arg1) {
    float temp_f1;
    float var_f31;
    int var_r28;
    int var_r29;
    int var_r30;

    var_r28 = 0;
    var_f31 = 1e+38f;
    var_r30 = 0;
    if (var_r30 < (int) PORT_F(S32, arg0, 0x18)) {
        var_r29 = 0;
        do {
            temp_f1 = Path__DistanceSquared(arg0, PORT_F(S32, arg0, 0x1C) + var_r29, arg1);
            if (!(temp_f1 >= var_f31)) {
                var_f31 = temp_f1;
                var_r28 = var_r30;
            }
            var_r30 += 1;
            var_r29 += 0xC;
        } while (var_r30 < (int) PORT_F(S32, arg0, 0x18));
    }
    return var_r28;
}
}
