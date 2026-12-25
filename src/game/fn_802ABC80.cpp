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

unsigned int Hash__Buffer32(const char *, unsigned int, unsigned int);
int strlen(const char *);
extern Registry gNativeTable[];

int ts_RegisterNative(int fn, char *name, char *arg) {
    unsigned int hash;
    int i;
    int  i_b;

    hash = Hash__Buffer32((char *) name, strlen(name), 0U);
    i = 0;
    if (gNativeTable[0].count > 0) {
        do {
            if (gNativeTable[0].e[i].hash == hash) {
                if (gNativeTable[0].e[i].fn == fn) {
                    gNativeTable[0].e[i].fn = fn;
                    gNativeTable[0].e[i].arg = arg;
                    return gNativeTable[0].e[i].fn;
                } else {
                    return 0;
                }
            }
            i++;
        } while (i < gNativeTable[0].count);
    }
    gNativeTable[0].e[gNativeTable[0].count].hash = hash;
    gNativeTable[0].e[gNativeTable[0].count].arg = arg;
    i_b = gNativeTable[0].e[gNativeTable[0].count].fn;
    gNativeTable[0].e[gNativeTable[0].count].fn = fn;
    gNativeTable[0].count++;
    return i_b;
}
}
