#include "port/types.h"
extern "C" {
char* fn_802AB73C(void* o, int ch, S32* own);
int fn_80293088(char* name, char* pos, char* dir, int a, int b, int c, int d, int e, int f);
void fn_802AB564(void* o, int ch, int v);
void fn_801BBA44(void* p);   // operator delete[]
}
// Creates the object named by the channel argument at the owner's position (+0x34) with its direction (+0x64) and stores its handle in the channel.
extern "C" void fn_801D7B4C(char* o, int ch)
{
    int own;
    char* name = fn_802AB73C(o, ch, &own);
    char* blk = PORT_F(char*, o, 0xc8);
    int h = fn_80293088(name, blk + 0x34, blk + 0x64, 0, 0, 0, 0, 0, -1);
    fn_802AB564(o, ch, h);
    if (own && name) fn_801BBA44(name);
}
