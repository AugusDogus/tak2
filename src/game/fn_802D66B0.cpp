// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
char *fn_801BB95C(int);
void fn_801BBA44(void *);
void fn_802D63E4(char *, char *, int);

void fn_802D66B0(void *self, int newsize) {
    char *newbuf;

    newbuf = fn_801BB95C(newsize + 1);
    if (newbuf != 0) {
        newbuf[newsize] = 0;
        fn_802D63E4(newbuf, PORT_F(GP(char), self, 4), newsize);
        if (PORT_F(GP(void), self, 4) != 0) {
            fn_801BBA44(PORT_F(GP(void), self, 4));
        }
        PORT_F(GP(char), self, 4) = newbuf;
        PORT_F(S32, self, 0) = newsize;
    }
}
}
