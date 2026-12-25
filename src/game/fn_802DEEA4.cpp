#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_80389ED8[];
int strcpy(char* d);
int strlen(char* s);
int strcat(char* d, char* s);
}
extern "C" void fn_802DEEA4(int a, int b, char* name, char* out)
{
    char* o = out;
    char* n = name;
    strcpy(o);
    int len = strlen(o);
    if (len > 0) {
        if (o[len - 1] != 0x5c) strcat(o, lbl_80389ED8);
    }
    strcat(o, n);
}
