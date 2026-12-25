#include "port/types.h"
extern "C" {
float fn_8026DCDC(int h, float f);
int fn_8026DE20(int h, float x);   // f1 = the previous call's float result (protoscan LEFTOVER, 2026-10-07)
void ts_PushInt(void* o, int ch, int v);
}
// Applies the owner's sub-object value (+0x1c) to its handle (+4) and sets the channel to the handle's state.
extern "C" void Floater__GetPathCurrentSegment(char* o, int ch)
{
    char* s = PORT_F(char*, o, 0xc8) + 0x40c;
    int h = PORT_F(S32, s, 4);
    float x = fn_8026DCDC(h, PORT_F(F32, s, 0x1c));
    ts_PushInt(o, ch, fn_8026DE20(h, x));
}
