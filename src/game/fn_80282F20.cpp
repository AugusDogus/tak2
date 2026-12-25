// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
void *dblGetItem(void*, int);
void *Heap_New(unsigned int);
void *fn_8022944C(void*, int, int, int);
}
extern "C" int PartitionVolume__Fixup(void *arg0, void *arg1, void *arg2) {
    unsigned int i;
    unsigned int lim1;
    unsigned int lim2;
    void *a2;
    void *p;
    void *p84;
    void *p60;
    void *p120;
    U8 *cur;
    i = 0;
    lim1 = PORT_F(U32, arg0, 0x88);
    a2 = arg2;
    p = PORT_F(GP(void), arg1, 4);
    if (i < lim1) {
        do {
            i += 1;
            p = PORT_F(GP(void), p, 8);
        } while (i < lim1);
    }
    lim2 = PORT_F(U32, arg0, 0x90);
    i = 0;
    PORT_F(GP(void), arg0, 0x88) = p;
    p84 = (char*)arg0 + 84;
    p120 = (char*)arg0 + 120;
    p60 = (char*)arg0 + 60;
    if (i < lim2) {
        cur = (U8*)arg0 + 148;
        do {
            i += 1;
            PORT_F(GP(void), cur, 0) = dblGetItem(a2, *(S32*)cur);
            cur += 8;
        } while (i < PORT_F(U32, arg0, 0x90));
    }
    PORT_F(GP(void), arg0, 0x38) = fn_8022944C(Heap_New(40), (int)p84, (int)p120, (int)p60);
    if ((int)PORT_F(S32, arg0, 0x8C) == -1) {
        PORT_F(S32, arg0, 0x84) = PORT_F(S32, arg0, 0x84) | 4;
    } else {
        PORT_F(S32, arg0, 0x84) = PORT_F(S32, arg0, 0x84) & 0xFFFFFFFB;
    }
    return 1;
}
