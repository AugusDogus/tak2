#include "port/types.h"
extern "C" {
int fn_802AB650(void* o, int ch);
float fn_802AB6B8(void* o, int ch);
void fn_802B01D4(char* p, float v);   // the popped value is the next call's argument (protoscan LEFTOVER, 2026-10-07)
}
// Prepares channel ch and calls fn_802B01D4 on the entry (0x14 bytes each, from +0x108) selected by the channel value.
extern "C" void fn_801D64A0(char* o, int ch)
{
    int n = fn_802AB650(o, ch);
    float v = fn_802AB6B8(o, ch);
    fn_802B01D4(PORT_F(char*, PORT_F(char*, o, 0xc8), 0x80) + (n * 0x14 + 0x108), v);
}
