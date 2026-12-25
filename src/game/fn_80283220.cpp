// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
void *Database__GetObjectName(void *);
void *Database__FindInCurrentFile(int, void *, int);
void *dblGetItem(void *, unsigned int);
void Database__FixupChunk97Element(void *, void *, void *);

int Database__LoadChunk97(U16 *arg0, void *arg1, GP(void) *arg2, S32 *arg3) {
    unsigned int i;
    void *found;
    void *sp8;

    if (PORT_F(U16, arg1, 2) & 1) {
        *arg2 = 0;
        *arg3 = 0;
        return 1;
    }
    i = 0;
    found = Database__FindInCurrentFile(96, Database__GetObjectName(arg1), 0);
    sp8 = dblGetItem(arg0, *arg0);
    if (i < *arg0) {
        do {
            Database__FixupChunk97Element(dblGetItem(arg0, i++), found, &sp8);
        } while (i < *arg0);
    }
    PORT_F(U16, arg1, 2) &= (unsigned short)~1;
    *arg2 = arg0;
    *arg3 = PORT_F(S32, arg1, 4);
    return 1;
}
}
