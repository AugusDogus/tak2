// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
typedef struct Key { S32 a; GP(void) b; } Key;
void *fn_8027342C(int);
void *fn_8027345C(void);
void *dblFindSection(int, char*, void*, int);
void *dblGetItem(void*, unsigned);
}
extern "C" void *Database__FindFileContainingObject(Key *key) {
    void *c = fn_8027342C(12);
    if (c != 0) {
        do {
            if (key->b != 0) {
                void *t = dblFindSection(98, "1000", c, 0);
                if (t != 0) {
                    void *e = dblGetItem(t, 0);
                    if (key->b == e) {
                        return c;
                    }
                }
            } else {
                if (key->a == (int)dblFindSection(33, "1000", c, 0) ||
                    key->a == (int)dblFindSection(32, "1000", c, 0) ||
                    key->a == (int)dblFindSection(39, "1000", c, 0)) {
                    return c;
                }
            }
            c = fn_8027345C();
        } while (c != 0);
    }
    return 0;
}
