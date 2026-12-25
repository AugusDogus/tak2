// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
void * dblGetItem(void *, int);
void SceneTree__Relocate(void *);
extern S32 lbl_80406080;
extern GP(void) lbl_80406084;
void SceneTree__Relocate(void *arg0) {
    void *child;
    void *p;
    void *el;
    int t;
    if (PORT_F(S32, arg0, 0xC) == -1) {
        PORT_F(S32, arg0, 0xC) = 0;
    } else {
        PORT_F(S32, arg0, 0xC) = lbl_80406080 + PORT_F(S32, arg0, 0xC);
    }
    if (PORT_F(S32, arg0, 4) == -1) {
        PORT_F(S32, arg0, 4) = 0;
    } else {
        PORT_F(S32, arg0, 4) = lbl_80406080 + PORT_F(S32, arg0, 4);
    }
    if (PORT_F(S32, arg0, 8) == -1) {
        PORT_F(S32, arg0, 8) = 0;
    } else {
        PORT_F(S32, arg0, 8) = lbl_80406080 + PORT_F(S32, arg0, 8);
    }
    t = PORT_F(S32, arg0, 0x14) & 3;
    if (t != 1) {
        if (t > 1) {
        } else if (t == 0) {
            if (lbl_80406084 != 0) {
                el = dblGetItem(lbl_80406084, PORT_F(S32, arg0, 0));
                PORT_F(GP(void), arg0, 0) = el;
                if (PORT_F(U16, el, 2) & 0x200) {
                    p = arg0;
                    if (p != 0) {
                        do {
                            PORT_F(S32, p, 0x14) |= 0x20000000;
                            p = PORT_F(GP(void), p, 0xC);
                        } while (p != 0);
                    }
                }
            } else {
                PORT_F(S32, arg0, 0) = 0;
            }
        }
    } else {
        PORT_F(GP(void), arg0, 0) = (void *)((char *)arg0 + 0x18);
    }
    child = PORT_F(GP(void), arg0, 4);
    if (child != 0) {
        do {
            SceneTree__Relocate(child);
            child = PORT_F(GP(void), child, 8);
        } while (child != 0);
    }
}
}
