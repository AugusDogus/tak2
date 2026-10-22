#include "port/types.h"
extern "C" {
void fn_8029B3C8(void* a, int b);
void fn_8029AEA0(void* a, int b, int c);
void fn_8029D5E4(void* a, void* b);
}
// Replaces the owner (+0x80); returns the previous one.
extern "C" char* fn_8023AEF8(char* o, char* n)
{
    fn_8029B3C8(PORT_F(char*, o, 0x80), 0);
    char* old = PORT_F(char*, o, 0x80);
    PORT_F(char*, o, 0x80) = n;
    fn_8029AEA0(n, 0, 0);
    fn_8029D5E4(old, n);
    return old;
}
