// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
void fn_801BB9E0(void*);
void fn_801BBA44(void*);
void fn_8029B3C8(void*, int);
void fn_80272B20(void*);
void fn_80275DF0(void*);
}
extern "C" void fn_802801E8(void *arg0, int arg1) {
    int i = 0;
    int off;
    void *obj;
    void *vt;
    if (i < PORT_F(S32, arg0, 4)) {
        off = 0;
        do {
            fn_8029B3C8(PORT_F(GP(char), arg0, 0xC) + off, 0);
            fn_80272B20((void*)(off + PORT_F(S32, arg0, 0xC)));
            fn_80275DF0((void*)(off + PORT_F(S32, arg0, 0xC)));
            fn_801BB9E0(PORT_F(GP(void), (void*)(off + PORT_F(S32, arg0, 0xC)), 0x94));
            obj = PORT_F(GP(void), (void*)(off + PORT_F(S32, arg0, 0xC)), 0x78);
            if (obj != 0) {
                vt = PORT_F(GP(void), obj, 0);
                (*(void (**)(void*, int))((char*)(vt) + (0xC)))((char*)obj + PORT_F(S16, vt, 8), 3);
            }
            i += 1;
            off += 176;
        } while (i < PORT_F(S32, arg0, 4));
    }
    if (PORT_F(GP(void), arg0, 0xC) != 0) {
        fn_801BBA44(PORT_F(GP(void), arg0, 0xC));
    }
    if (arg1 & 1) {
        fn_801BB9E0(arg0);
    }
}
