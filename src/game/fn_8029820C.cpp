// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
void GXBegin(int, int, unsigned short);
void GXFlush(void);

void ParticleMgr__DrawIndexedQuads(int arg0, int arg1) {
    int temp_r30;
    int var_r29;
    unsigned int t1;
    unsigned int t2;
    unsigned int t3;
    U16 *fifo;

    GXBegin(0x80, 0, (unsigned short)arg1);
    var_r29 = arg0;
    temp_r30 = arg1 + var_r29;
    if (var_r29 < temp_r30) {
        fifo = (U16 *)0xCC010000;
        do {
            t1 = var_r29 & 0xFFFF;
            t2 = ((unsigned int)var_r29 >> 2) & 0xFFFF;
            ((volatile U16 *)fifo)[-0x4000] = (unsigned short)t1;
            t3 = var_r29 & 3;
            ((volatile U16 *)fifo)[-0x4000] = (unsigned short)t2;
            var_r29++;
            ((volatile unsigned char *)fifo)[-0x8000] = (unsigned char)t3;
        } while (var_r29 < temp_r30);
    }
    GXFlush();
}
}
