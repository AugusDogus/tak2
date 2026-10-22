#include "port/types.h"
#include "game/vtab.h"
extern "C" void fn_802C7814(void (*fn)(int), int a)
{
    if (fn) fn(a);
}
