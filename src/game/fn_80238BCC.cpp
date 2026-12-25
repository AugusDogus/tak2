#include "port/types.h"
extern "C" {
extern char lbl_803800C8[], lbl_803800D8[];
char* strcpy(char* d, const char* s);   // strcpy
char* strcat(char* d, const char* s);   // strcat
}
// Builds the disc path (prefix + name + suffix) with '\\' turned into '/'.
extern "C" void fn_80238BCC(const char* name, char* out)
{
    strcpy(out, lbl_803800C8);
    strcat(out, name);
    strcat(out, lbl_803800D8);
    char* p = out;
    for (unsigned char c = *p; c; c = *++p) {
        if (c == 0x5c) *p = 0x2f;
    }
}
