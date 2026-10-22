#include "port/types.h"
extern "C" float fn_8020CA60(void);
// Random float scaled by the argument.
extern "C" float fn_8020CB24(float f)
{
    return fn_8020CA60() * f;
}
