#include "port/types.h"
extern "C" {
int ts_PopInt(void* o, int ch);
float ts_PopFloat(void* o, int ch);
int fn_802B01D4(char* p, float v);   // the popped value is the next call's argument (protoscan LEFTOVER, 2026-10-07)
}
// Prepares channel ch and calls fn_802B01D4 on the entry (0x14 bytes each, from +0x108) selected by the channel value.
extern "C" void Actor__SetBlendRatio(char* o, int ch)
{
    int n = ts_PopInt(o, ch);
    float v = ts_PopFloat(o, ch);
    fn_802B01D4(PORT_F(char*, PORT_F(char*, o, 0xc8), 0x80) + (n * 0x14 + 0x108), v);
}
