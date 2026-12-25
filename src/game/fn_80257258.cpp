// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
unsigned int Heap_NewArray(unsigned int);
char *strncpy(char*, char*, unsigned int);
typedef struct Row { GP(char) name; S32 f4; S32 f8; S32 fC; } Row;
typedef struct ST { S32 count; GP(void) vt; S32 f8; GP(Row) rows; S32 maxlen; } ST;
#define RP(s) ((Row*)(s->count * 16 + (int)s->rows))
}
extern "C" int SurfaceType__AddEntry(ST *s, char *name, unsigned int len, int flag, int mode) {
    char *dst;
    int off;
    int base;
    base = (int)s->rows;
    off = s->count * 16;
    *(GP(char)*)(off + base) = (char*)Heap_NewArray(len + 1);
    dst = RP(s)->name;
    if (dst == 0) {
        return 0;
    }
    strncpy(dst, name, len);
    RP(s)->name[len] = 0;
    if ((int)len > s->maxlen) {
        s->maxlen = len;
    }
    if (flag != 0) {
        RP(s)->f4 = 0;
    } else {
        RP(s)->f4 = 1;
    }
    switch (mode) {
    case 0:
        RP(s)->f8 = mode;
        RP(s)->fC = 1;
        break;
    case 1:
        RP(s)->f8 = mode;
        RP(s)->fC = mode;
        break;
    case 2:
        RP(s)->f8 = flag ^ 1;
        RP(s)->fC = 0;
        break;
    }
    if (RP(s)->f8 != 0) {
        s->f8 = s->f8 + 1;
    }
    s->count = s->count + 1;
    return 1;
}
