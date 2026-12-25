#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int strlen(const char* s);   // strlen
char* strcpy(char* d, const char* s);   // strcpy
}
// Constructor: copies the name and stores the two values; returns the object.
extern "C" char* PathGroup__Construct(char* o, const char* s, int a, int b)
{
    char* p = new char[strlen(s) + 1];
    strcpy(p, s);
    PORT_F(char*, o, 0) = p;
    PORT_F(S32, o, 4) = a;
    PORT_F(S32, o, 8) = b;
    PORT_F(S32, o, 0xc) = 0;
    return o;
}
