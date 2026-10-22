#include "port/types.h"
extern "C" {
char* fn_80191044(char*, const char*, int);   // strncpy
int fn_80190E70(const char*);            // strlen
int fn_80190EDC(const char*, const char*, int);   // strncmp
}
// 1 when path ends with name ('/' and '\\' equal).
extern "C" int fn_80273ED8(const char* name, const char* path)
{
    char buf[0x100];
    fn_80191044(buf, name, 0x100);
    char* p = buf;
    if (*p) {
        int i = 0x100;
        do {
            if (*p == '/') *p = '\\';
            if (!*++p) break;
        } while (--i);
    }
    unsigned n = fn_80190E70(buf);
    unsigned m;
    if (!path[0xff]) m = fn_80190E70(path);
    else m = 0x100;
    if (n > m) return 0;
    return fn_80190EDC(buf, path + (m - n), n) == 0;
}
