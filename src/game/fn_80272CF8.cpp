#include "port/types.h"
#include "game/vtab.h"
extern "C" int Database__GetTypedArrayElement(int a, int b, int kind, int c);
// Looks up the resource of kind 0x83.
extern "C" int fn_80272CF8(int a, int b)
{
    return Database__GetTypedArrayElement(a, b, 0x83, 0);
}
