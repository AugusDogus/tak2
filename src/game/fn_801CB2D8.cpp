#include "port/types.h"
extern "C" {
int fn_80190E70(const char* s);              // strlen
void fn_80190DEC(char* d, const char* s);    // strcpy
}
struct PathStack { GP(char) cur; GP(char) prev; GP(char) prev2; };
// Duplicate the current path into *out (0 when there is none).
extern "C" void fn_801CB2D8(PathStack* s, GP(char)* out)
{
    if (s->cur) {
        *out = new char[fn_80190E70(s->cur) + 1];
        fn_80190DEC(*out, s->cur);
    } else
        *out = 0;
}
