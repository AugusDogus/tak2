#include "port/types.h"
extern "C" {
extern const char lbl_8037B0A0[];   // "/"
int fn_80190E70(const char* s);              // strlen
void fn_80190DEC(char* d, const char* s);    // strcpy
void fn_80190CB4(char* d, const char* s);    // strcat
}
struct PathStack { GP(char) cur; GP(char) prev; GP(char) prev2; };
// Push a sub-directory: cur becomes cur + path (with a trailing separator), the old paths shift down. Returns 0 when out of memory.
extern "C" int fn_801CB1A8(PathStack* s, const char* path)
{
    s->prev2 = s->prev;
    s->prev = s->cur;
    if (path && *path) {
        int n = fn_80190E70(s->cur) + fn_80190E70(path);
        s->cur = new char[n + 2];
        if (!s->cur) return 0;
        fn_80190DEC(s->cur, s->prev);
        fn_80190CB4(s->cur, path);
        if ((fn_80190E70(s->cur) - 1)[(char*)s->cur] != 0x5c && (fn_80190E70(s->cur) - 1)[(char*)s->cur] != 0x2f) fn_80190CB4(s->cur, lbl_8037B0A0);
    }
    return 1;
}
