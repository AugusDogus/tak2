// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
char *Heap_NewArray(int);
void Heap_DeleteArray(void *);
int EzString__StrNCopy(char *, char *, int);

void EzString__Resize(void *self, int newsize) {
    char *newbuf;

    newbuf = Heap_NewArray(newsize + 1);
    if (newbuf != 0) {
        newbuf[newsize] = 0;
        EzString__StrNCopy(newbuf, PORT_F(GP(char), self, 4), newsize);
        if (PORT_F(GP(void), self, 4) != 0) {
            Heap_DeleteArray(PORT_F(GP(void), self, 4));
        }
        PORT_F(GP(char), self, 4) = newbuf;
        PORT_F(S32, self, 0) = newsize;
    }
}
}
