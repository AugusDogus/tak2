#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int fn_80190E70(const char* s);   // strlen
char* fn_80190DEC(char* d, const char* s);   // strcpy
}
// Constructor: copies the name and stores the two values; returns the object.
extern "C" char* fn_8026C6A0(char* o, const char* s, int a, int b)
{
    char* p = new char[fn_80190E70(s) + 1];
    fn_80190DEC(p, s);
    PORT_F(char*, o, 0) = p;
    PORT_F(S32, o, 4) = a;
    PORT_F(S32, o, 8) = b;
    PORT_F(S32, o, 0xc) = 0;
    return o;
}
