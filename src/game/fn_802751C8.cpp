// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
typedef struct Key { S32 a; GP(void) b; } Key;
void *fn_8027342C(int);
void *fn_8027345C(void);
void *fn_80274F60(int, char*, void*, int);
void *fn_80275B34(void*, unsigned);
}
extern "C" void *fn_802751C8(Key *key) {
    void *c = fn_8027342C(12);
    if (c != 0) {
        do {
            if (key->b != 0) {
                void *t = fn_80274F60(98, "1000", c, 0);
                if (t != 0) {
                    void *e = fn_80275B34(t, 0);
                    if (key->b == e) {
                        return c;
                    }
                }
            } else {
                if (key->a == (int)fn_80274F60(33, "1000", c, 0) ||
                    key->a == (int)fn_80274F60(32, "1000", c, 0) ||
                    key->a == (int)fn_80274F60(39, "1000", c, 0)) {
                    return c;
                }
            }
            c = fn_8027345C();
        } while (c != 0);
    }
    return 0;
}
