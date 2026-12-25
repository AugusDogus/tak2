#include "port/types.h"
extern "C" { char* strcpy(char* d, const char* s); char* fn_80190CB4(char* d, const char* s); void fn_801CE860(int h, char* b); }
extern "C" int fn_802E7E14(S32* o, const char* name) {
    char b[100];
    strcpy(b, "tables/");
    fn_80190CB4(b, name);
    for (int i = 0; b[i] != 0; i++) {
        if (b[i] == '.') { b[i] = 0; break; }
    }
    fn_80190CB4(b, ".tbd");
    fn_801CE860(*o, b);
    return 1;
}
