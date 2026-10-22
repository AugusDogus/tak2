#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; VS1(a) virtual void F(); };
struct E { S32 x; GP(V) o; char pad[0x14]; };
struct A { E e[1]; E& operator[](int i) { return e[i]; } };
extern "C" void fn_80107734(char* p) { for (int i = PORT_F(S32, p, 0xa0) - 1; i >= 0; i--) (*PORT_F(GP(A), p, 0x9c))[i].o->F(); }
