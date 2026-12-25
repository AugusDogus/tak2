#include "port/types.h"
extern "C" {
float CPath_GetLength(int h);
void ts_PushFloat(void* o, int ch, float v);
}
// Pushes the value CPath_GetLength returns for the owner's handle (+0x410).
extern "C" void Floater__GetPathLength(char* o, int ch)
{
    float v = CPath_GetLength(PORT_F(S32, PORT_F(char*, o, 0xc8), 0x410));
    ts_PushFloat(o, ch, v);
}
