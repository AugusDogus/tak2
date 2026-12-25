#include "port/types.h"
extern "C" {
float CPath_GetLength(int h);
void ts_PushFloat(void* o, int ch, float v);
}
// Pushes the owner's sub-object value (+0x1c) divided by the value CPath_GetLength returns for its handle (+4).
extern "C" void Floater__GetPathDistanceFromT(char* o, int ch)
{
    char* s = PORT_F(char*, o, 0xc8) + 0x40c;
    float d = CPath_GetLength(PORT_F(S32, s, 4));
    ts_PushFloat(o, ch, PORT_F(F32, s, 0x1c) / d);
}
