#include "port/types.h"
struct T { void f(int); };
typedef void (T::*Pmf)(int);
extern "C" void fn_802C7780(T* o, Pmf m, int a)
{
    if (o && m) (o->*m)(a);
}
