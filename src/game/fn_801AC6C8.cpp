#include "port/types.h"
struct E { S32 a, b; };
struct A { E e[20]; };
extern "C" void fn_801AC6C8(A* p, int i) { p->e[i].a = p->e[i].b; p->e[i].b = 0; }
