#include "port/types.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
void fn_802B01AC(char* p, float v);   // the popped/fetched value is the next call's argument (protoscan LEFTOVER, 2026-10-07)
}
// Prepares channel ch and then calls fn_802B01AC on the table at +0x108 of the owner's block.
extern "C" void Actor__SetAnimationRate(char* o, int ch)
{
    char* p = PORT_F(char*, o, 0xc8);
    float v = ts_PopFloat(o, ch);
    fn_802B01AC(PORT_F(GP(char), p, 0x80) + 0x108, v);
}
