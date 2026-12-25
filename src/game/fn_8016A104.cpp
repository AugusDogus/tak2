#include "port/types.h"
#include "math/vec.h"
struct Stick { char pad0[0x98]; F32 x, y; };
struct Board { char pad0[0xc0]; F32 speed; char padc4[0x118 - 0xc4]; Vec3f force; char pad124[0x34c - 0x124]; GP(Stick) stick; };
struct Ride { char pad0[0xf0]; GP(Board) board; };
extern "C" void fn_8016A104(Ride* p)
{
    Board* b = p->board;
    float s = b->speed;
    if (!(s <= 1.0f)) s = 1.0f;
    Vec3f d(0.0f, 0.0f, -b->stick->y * s); b->force += d;
}
