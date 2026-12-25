#include "port/types.h"
extern "C" { extern char lbl_803780A5[]; int strlen(const char*); }
// Normalise a path: drop a leading "./" or slash, '/' -> '\\', lower case -> upper case.
extern "C" void FileStream__NormalizeArchivePath(char* src, char* dst) {
    if (src[0] == '.' && (src[1] == '\\' || src[1] == '/')) src += 2;
    else if (src[0] == '\\' || src[0] == '/') src += 1;
    int n = strlen(src);
    int i;
    for (i = 0; i < n; i++) {
        char c = src[i];
        if (c == '/') dst[i] = '\\';
        else {
            int d = c;
            if (*(char*)(d + (unsigned)lbl_803780A5) & 2) d = c - 0x20;
            dst[i] = d;
        }
    }
    dst[i] = 0;
}
