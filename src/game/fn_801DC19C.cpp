#include "port/types.h"
extern "C" {
extern F32 lbl_8037C9BC[];
char* ts_PopActor(void* o, int ch, int stop);
float fn_8026DCDC(int h, float f);
void ts_PushInt(void* o, int ch, int v);
void ts_PushFloat(void* o, int ch, float v);
}
// Pushes the handle (+4) and the value (fn_8026DCDC of the sub-object's +0x1c; the default when there is no handle) of the entry's sub-object (+0x40c).
extern "C" void Floater__GetPathAndDistance(char* o, int ch)
{
    char* s = ts_PopActor(o, ch, 0) + 0x40c;
    float f = lbl_8037C9BC[0];
    if (PORT_F(S32, s, 4)) f = fn_8026DCDC(PORT_F(S32, s, 4), PORT_F(F32, s, 0x1c));
    ts_PushInt(o, ch, PORT_F(S32, s, 4));
    ts_PushFloat(o, ch, f);
}
