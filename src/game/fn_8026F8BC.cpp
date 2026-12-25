#include "port/types.h"
#include "game/vtab.h"
extern "C" void AnimMixer__RemoveAnimation(int h, void* p, int n);
// Releases the entry i (0x14-byte record at +0x158 + i*4) through the handle (+0x174).
extern "C" void fn_8026F8BC(char* o, int i)
{
    AnimMixer__RemoveAnimation(PORT_F(S32, o, 0x174), o + (i * 4 + 0x158), 0x14);
}
