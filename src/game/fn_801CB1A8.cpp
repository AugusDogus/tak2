#include "port/types.h"
extern "C" {
extern const char lbl_8037B0A0[];   // "/"
int strlen(const char* s);              // strlen
int strcpy(char* d, const char* s);    // strcpy
int strcat(char* d, const char* s);    // strcat
}
struct PathStack { GP(char) cur; GP(char) prev; GP(char) prev2; };
// Push a sub-directory: cur becomes cur + path (with a trailing separator), the old paths shift down. Returns 0 when out of memory.
extern "C" int LoadContext__PushPath(PathStack* s, const char* path)
{
    s->prev2 = s->prev;
    s->prev = s->cur;
    if (path && *path) {
        int n = strlen(s->cur) + strlen(path);
        s->cur = new char[n + 2];
        if (!s->cur) return 0;
        strcpy(s->cur, s->prev);
        strcat(s->cur, path);
        if ((strlen(s->cur) - 1)[(char*)s->cur] != 0x5c && (strlen(s->cur) - 1)[(char*)s->cur] != 0x2f) strcat(s->cur, lbl_8037B0A0);
    }
    return 1;
}
