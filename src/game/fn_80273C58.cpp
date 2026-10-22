#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_80273CE4(void);
GP(char)* fn_801BBF5C(void (*f)(void), int a, int b, int c, int d, int e, int g);
char* fn_80190DEC(char* d, const char* s);   // strcpy
}
// Creates the worker thread running fn_80273CE4 and fills its record (name, callbacks and arguments); returns 1.
extern "C" int fn_80273C58(const char* name, int a, int b, int c, int d, int e)
{
    char* t = *fn_801BBF5C(fn_80273CE4, 0, 0x10ad10ad, 0xff, 0x1000, 0x400, 1);
    fn_80190DEC(t, name);
    PORT_F(S32, t, 0x110) = e;
    PORT_F(S32, t, 0x100) = a;
    PORT_F(S32, t, 0x104) = b;
    PORT_F(S32, t, 0x10c) = c;
    PORT_F(S32, t, 0x108) = d;
    return 1;
}
