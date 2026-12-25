#include "port/types.h"
struct T { void f(); };
typedef void (T::*Pmf)();
extern "C" void fn_802C77CC(T* o, Pmf m)
{
    if (o && m) (o->*m)();
}
