#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80382A90[];
extern S32 lbl_80405794;
int SoundDriver__ApplyReverbSend(int g, void* h, int a, int b);
}
// Forwards the handle (+0x1c0) with the signs of the two arguments.
extern "C" int fn_8026B824(char* o, float a, float b)
{
    float k = lbl_80382A90[0];
    return SoundDriver__ApplyReverbSend(lbl_80405794, PORT_F(char*, o, 0x1c0), a > k, b > k);
}
