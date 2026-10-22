#include "port/types.h"
#include "game/vtab.h"
struct V3 { S32 x, y, z; };
struct Sub { char d[0x14]; VS3(a) virtual float Eval(V3* v); };   // vptr at +0x14, slot 3
// Evaluates the object at +4 for a copy of the vector and stores the result at +0x1c.
extern "C" void fn_8020C37C(char* o, V3* p)
{
    V3 v = *p;
    PORT_F(F32, o, 0x1c) = PORT_F(Sub*, o, 4)->Eval(&v);
}
