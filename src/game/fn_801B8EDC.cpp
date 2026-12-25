#include "port/types.h"
extern "C" { extern S32 lbl_8040561C; extern char lbl_803780A5[]; int strlen(const char*); int FileHandle__Write(int, const char*, int, int); }
extern "C" void fn_801B8EDC(char* src) {
    char buf[0x100];
    if (lbl_8040561C) {
        if (src[0] == '\\') src += 1;
        else if (src[0] == '.' && (unsigned char)src[1] == '\\') src += 2;
        int n = strlen(src);
        int i;
        for (i = 0; i < n; i++) {
            char c = src[i];
            if (c == '/') buf[i] = '\\';
            else {
                int d = c;
                if (*(char*)(d + (unsigned)lbl_803780A5) & 1) d = d + 0x20;
                buf[i] = d;
            }
        }
        buf[i] = 0;
        FileHandle__Write(lbl_8040561C, buf, n, 0);
        FileHandle__Write(lbl_8040561C, "\r\n", 2, 0);
    }
}
