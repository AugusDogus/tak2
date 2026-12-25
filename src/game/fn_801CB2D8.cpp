#include "port/types.h"
extern "C" {
int strlen(const char* s);              // strlen
int strcpy(char* d, const char* s);    // strcpy
}
struct PathStack { GP(char) cur; GP(char) prev; GP(char) prev2; };
// Duplicate the current path into *out (0 when there is none).
extern "C" void LoadContext__CopyCurrentPath(PathStack* s, GP(char)* out)
{
    if (s->cur) {
        *out = new char[strlen(s->cur) + 1];
        strcpy(*out, s->cur);
    } else
        *out = 0;
}
