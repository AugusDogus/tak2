#include "port/types.h"
#include "game/vtab.h"
extern "C" unsigned Gfx__PackColor(unsigned char* p)
{
    return (p[3] << 24) | (p[2] << 16) | (p[1] << 8) | p[0];
}
