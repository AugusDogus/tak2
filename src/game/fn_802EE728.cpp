// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
void LeafSystem__DestroyCluster(void *arg0, void *arg1);
void LeafSystem__DestroyGroup(void *arg0, void *arg1);
void Heap_Delete(void *arg0);

void LeafSystem__Clear(void *arg0) {
    void *temp_r11;
    void *temp_r4;

    while ((temp_r4 = PORT_F(GP(void), arg0, 596)) != 0) {
        LeafSystem__DestroyCluster(arg0, temp_r4);
    }
    while ((temp_r4 = PORT_F(GP(void), arg0, 568)) != 0) {
        LeafSystem__DestroyGroup(arg0, temp_r4);
    }
    temp_r11 = PORT_F(GP(void), arg0, 0);
    PORT_F(S32, arg0, 564) = 0;
    if (temp_r11 != 0) {
        do {
            if (PORT_F(GP(void), arg0, 0) == temp_r11) {
                PORT_F(GP(void), arg0, 0) = PORT_F(GP(void), temp_r11, 128);
            } else {
                void *temp_r9 = PORT_F(GP(void), temp_r11, 124);
                PORT_F(GP(void), temp_r9, 128) = PORT_F(GP(void), temp_r11, 128);
            }
            if (PORT_F(GP(void), arg0, 4) == temp_r11) {
                PORT_F(GP(void), arg0, 4) = PORT_F(GP(void), temp_r11, 124);
            } else {
                void *temp_r9_2 = PORT_F(GP(void), temp_r11, 128);
                PORT_F(GP(void), temp_r9_2, 124) = PORT_F(GP(void), temp_r11, 124);
            }
            PORT_F(S32, temp_r11, 124) = 0;
            PORT_F(S32, temp_r11, 128) = 0;
            PORT_F(S32, arg0, 12) = PORT_F(S32, arg0, 12) - 1;
            Heap_Delete(temp_r11);
            temp_r11 = PORT_F(GP(void), arg0, 0);
        } while (temp_r11 != 0);
    }
    PORT_F(S32, arg0, 16) = 0;
}
}
