#ifndef MATH_ROOT_FUNCTION_H
#define MATH_ROOT_FUNCTION_H
#include "port/types.h"

// Function of one variable for MathUtil__FindRootSecant, for example the one that shapes a hanging rope (descriptive name).
struct RootFunction {
    virtual int ReturnsZero();                      // slot 0, 0x801B7684
    virtual int Eval(float x, F32* y) = 0;          // 0 if there is no value at x
};

#endif
