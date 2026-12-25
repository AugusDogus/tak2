// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
typedef struct {
    S32 hash;
    GP(char) arg;
    S32 fn;
} Entry;

typedef struct {
    S32 count;
    Entry e[1];
} Registry;

unsigned int fn_801BFEA8(const char *, unsigned int, unsigned int);
int fn_80190E70(const char *);
extern Registry lbl_803D7120[];

int fn_802ABC80(int fn, char *name, char *arg) {
    unsigned int hash;
    int i;
    int  i_b;

    hash = fn_801BFEA8((char *) name, fn_80190E70(name), 0U);
    i = 0;
    if (lbl_803D7120[0].count > 0) {
        do {
            if (lbl_803D7120[0].e[i].hash == hash) {
                if (lbl_803D7120[0].e[i].fn == fn) {
                    lbl_803D7120[0].e[i].fn = fn;
                    lbl_803D7120[0].e[i].arg = arg;
                    return lbl_803D7120[0].e[i].fn;
                } else {
                    return 0;
                }
            }
            i++;
        } while (i < lbl_803D7120[0].count);
    }
    lbl_803D7120[0].e[lbl_803D7120[0].count].hash = hash;
    lbl_803D7120[0].e[lbl_803D7120[0].count].arg = arg;
    i_b = lbl_803D7120[0].e[lbl_803D7120[0].count].fn;
    lbl_803D7120[0].e[lbl_803D7120[0].count].fn = fn;
    lbl_803D7120[0].count++;
    return i_b;
}
}
