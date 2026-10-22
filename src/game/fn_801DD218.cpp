#include "port/types.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
char* fn_801D5FBC(void* o, int ch, int stop);
void fn_801F68EC(char* g, char* e, float f);
}
// Passes the owner's block, the entry and the channel float to fn_801F68EC.
extern "C" void fn_801DD218(char* o, int ch)
{
    char* e = fn_801D5FBC(o, ch, 0);
    float f = fn_802AB6B8(o, ch);
    fn_801F68EC(PORT_F(char*, o, 0xc8), e, f);
}
