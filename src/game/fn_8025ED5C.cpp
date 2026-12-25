// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
void Heap_DeleteArray(void*);
}
extern "C" void SoundBank__Release(void *arg0) {
    int i;
    int off;
    int zero;
    void *obj;
    void *vt;
    void *list;
    void *tail;
    list = PORT_F(GP(void), arg0, 8);
    if (list != 0) {
        i = 0;
        if (i < PORT_F(S32, list, 8)) {
            zero = 0;
            off = 0;
            do {
                obj = PORT_F(GP(void), (off + PORT_F(S32, list, 0x14)), 0xC);
                if (obj != 0) {
                    vt = PORT_F(GP(void), obj, 0x50);
                    (*(int (**)(void*, int))((char*)(vt) + (0xC)))((char*)obj + PORT_F(S16, vt, 8), 3);
                    PORT_F(S32, (off + PORT_F(S32, PORT_F(GP(void), arg0, 8), 0x14)), 0xC) = zero;
                }
                list = PORT_F(GP(void), arg0, 8);
                i += 1;
                off += 0x10;
            } while (i < PORT_F(S32, list, 8));
        }
        tail = PORT_F(GP(void), arg0, 8);
        if (tail != 0) {
            Heap_DeleteArray(tail);
        }
        PORT_F(GP(void), arg0, 8) = 0;
    }
}
