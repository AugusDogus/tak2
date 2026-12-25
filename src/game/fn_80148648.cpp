#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0x30]; VS8(a) VS8(b) VS4(c) virtual void F(); };
extern "C" void SmoothTransitionFinish_80148648(char* p) { char* q1 = PORT_F(GP(char), p, 0); PORT_F(F32, q1, 0x34) = PORT_F(F32, q1, 0x64c8); char* q2 = PORT_F(GP(char), p, 0); PORT_F(F32, q2, 0x3c) = PORT_F(F32, q2, 0x64d0); char* q3 = PORT_F(GP(char), p, 0); PORT_F(F32, q3, 0x36c) = PORT_F(F32, q3, 0x64b8); PORT_F(GP(V), p, 0)->F(); }
