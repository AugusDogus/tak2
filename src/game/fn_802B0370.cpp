// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
extern int fn_8030C710(const char *left, const char *right, unsigned int n);

typedef struct {
    char pad[2];
    U16 count;
    char pad2[4];
    GP(char) pairs;
} MirrorTable;

char *fn_802B0370(char *name, MirrorTable *tbl) {
    MirrorTable *t;
    unsigned int i;
    int off;

    t = tbl;
    if (t != 0) {
        i = 0;
        if (i < t->count) {
            off = 0;
            do {
                if (fn_8030C710(name, t->pairs + off, 16) == 0) {
                    return t->pairs + off + 16;
                }
                if (fn_8030C710(name, t->pairs + off + 16, 16) == 0) {
                    return t->pairs + off;
                }
                i++;
                off += 32;
            } while (i < t->count);
        }
    }
    return name;
}
}
