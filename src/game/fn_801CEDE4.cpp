#include "port/types.h"
extern "C" {
int fn_801BFBC8(int f, unsigned char* c, int n);
void fn_801BF954(int f, int off, int whence);
}
// Read the next token of the file at +0 into buf (at most n-1 characters, NUL terminated): '#' starts a comment to the end of the line, a token is a run of printable characters or a "quoted" string. Returns the length, -1 at the end of the file or when no file is open.
extern "C" int fn_801CEDE4(char* o, char* buf, int n)
{
    unsigned char c;
    if (PORT_F(S32, o, 0) == 0) return -1;
    for (;;) {
        if (fn_801BFBC8(PORT_F(S32, o, 0), &c, 1) != 1) return -1;
        if ((char)c == 0x23) {
            for (;;) {
                if (fn_801BFBC8(PORT_F(S32, o, 0), &c, 1) != 1) return -1;
                if (c == 0xa) break;
            }
            continue;
        }
        if ((unsigned char)(c - 0x21) > 0x5d) continue;
        break;
    }
    n--;
    int len = 0;
    if ((char)c == 0x22) {
        while (fn_801BFBC8(PORT_F(S32, o, 0), &c, 1) == 1 && c != 0x22) {
            if (len < n) buf[len++] = c;
        }
    } else {
        do {
            if ((unsigned char)(c - 0x21) > 0x5d) break;
            if (c == 0x23) {
                fn_801BF954(PORT_F(S32, o, 0), -1, 0);
                break;
            }
            if (len < n) buf[len++] = c;
        } while (fn_801BFBC8(PORT_F(S32, o, 0), &c, 1) == 1);
    }
    buf[len] = 0;
    return len;
}
