#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0xa0]; VS8(a) VS4(b) virtual void A(float); VS2(c) virtual void C(float); virtual void B(float); };
#define SUB(p) ((V*)((char*)(p) + 0x40c))
extern "C" void fn_800DF054(char* p)
{
    SUB(p)->A(0.0f);
    PORT_F(F32, p, 0x4dc) = 0.0f;
    SUB(p)->B(0.0f);
    SUB(p)->C(0.0f);
    PORT_F(F32, p, 0x898) = 0.0f;
    PORT_F(S32, p, 0x894) = 0;
}
