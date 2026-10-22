#include "port/types.h"
extern "C" void fn_801BB9E0(void* p);   // operator delete
extern "C" void fn_80280F24(char* o, int flags)
{
    char* p = PORT_F(char*, o, 0);
    if (p) PORT_F(S32, p, 4) = PORT_F(S32, o, 4);
    char* n = PORT_F(char*, o, 4);
    if (n) PORT_F(S32, n, 0) = PORT_F(S32, o, 0);
    char* c = PORT_F(char*, o, 8);
    while (c) {
        char* cur = c;
        c = PORT_F(char*, c, 8);
        delete cur;
    }
    if (flags & 1) delete o;
}
