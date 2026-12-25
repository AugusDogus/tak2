#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x10]; U16 h10; };
extern "C" { extern F32 lbl_80384398[]; }
extern "C" unsigned short Animation__GetLength(O* o)
{
    return (int)((float)(int)o->h10 * lbl_80384398[0]);
}
