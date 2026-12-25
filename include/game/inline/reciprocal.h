#ifndef GAME_INLINE_RECIPROCAL_H
#define GAME_INLINE_RECIPROCAL_H
// Conversion of a console variable with the unit "1/real", in both directions. Its copy stands before those of the classes of
// variables, so the original had it in an earlier header.

extern "C" inline float VarConvert__Reciprocal(float value) { return 1.0f / value; }

#endif
