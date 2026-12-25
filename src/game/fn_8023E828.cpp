#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int strlen(const char* s);   // strlen
char* strcpy(char* d, const char* s);   // strcpy
}
// Copies the string into a new buffer stored at +4; returns whether the allocation succeeded.
extern "C" int BoneChain__SetName(char* o, const char* s)
{
    char* p = new char[strlen(s) + 1];
    PORT_F(char*, o, 4) = p;
    int r;
    if (p) {
        strcpy(p, s);
        r = 1;
    } else {
        r = 0;
    }
    return r;
}
