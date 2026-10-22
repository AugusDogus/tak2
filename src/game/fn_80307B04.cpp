#include "port/types.h"
#include "game/vtab.h"
struct V { VS3(a) virtual void F(char*); };
extern "C" void fn_80307B04(V* p, char* q, float s) { PORT_F(F32, q, 0x5c) = PORT_F(F32, p, 0x10) * s; p->F(q); }
