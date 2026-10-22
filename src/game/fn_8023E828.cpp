#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int fn_80190E70(const char* s);   // strlen
char* fn_80190DEC(char* d, const char* s);   // strcpy
}
// Copies the string into a new buffer stored at +4; returns whether the allocation succeeded.
extern "C" int fn_8023E828(char* o, const char* s)
{
    char* p = new char[fn_80190E70(s) + 1];
    PORT_F(char*, o, 4) = p;
    int r;
    if (p) {
        fn_80190DEC(p, s);
        r = 1;
    } else {
        r = 0;
    }
    return r;
}
