#include "port/types.h"
#include "game/vtab.h"
// The arguments are only passed on: slot 2 of the board state (fn_8016BF3C) takes a position and an angle.
struct V { char pad[4]; VS2(a) virtual void F(char*, float); };
extern "C" void fn_8017798C(char* p, char* pos, float angle) { V* v = (V*)(p + 8); PORT_F(GP(V), p, 0xd14) = v; v->F(pos, angle); }
