#include "port/types.h"
extern "C" {
char* strncpy(char*, const char*, int);   // strncpy
int strlen(const char*);            // strlen
int strncasecmp(const char*, const char*, int);   // strncmp
}
// 1 when path ends with name ('/' and '\\' equal).
extern "C" int Database__PathSuffixMatches(const char* name, const char* path)
{
    char buf[0x100];
    strncpy(buf, name, 0x100);
    char* p = buf;
    if (*p) {
        int i = 0x100;
        do {
            if (*p == '/') *p = '\\';
            if (!*++p) break;
        } while (--i);
    }
    unsigned n = strlen(buf);
    unsigned m;
    if (!path[0xff]) m = strlen(path);
    else m = 0x100;
    if (n > m) return 0;
    return strncasecmp(buf, path + (m - n), n) == 0;
}
