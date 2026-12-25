#ifndef GAME_INLINE_MATRIX_COPY_H
#define GAME_INLINE_MATRIX_COPY_H
// The renderer has the copy of this function that the whole game uses. It belongs behind Mtx44, before the other classes.
#include "math/mtx.h"

// Copies a matrix element by element; Mtx44::MulFull calls it.
extern "C" inline Mtx44* Mtx44__Copy2(Mtx44* to, const Mtx44* from)
{
    *to = *from;
    return to;
}

#endif
