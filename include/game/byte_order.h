#ifndef GAME_BYTE_ORDER_H
#define GAME_BYTE_ORDER_H
// Reversal of the bytes of numbers that a file holds in the other byte order.
#include "port/types.h"
#include "math/vec.h"

static inline U32 Swapped(U32 v)
{
    U32 r;
    char* from = (char*)&v;
    char* to = (char*)&r;
    to[0] = from[3];
    to[1] = from[2];
    to[2] = from[1];
    to[3] = from[0];
    return r;
}
static inline S32 Swapped(S32 v)
{
    S32 r;
    char* from = (char*)&v;
    char* to = (char*)&r;
    to[0] = from[3];
    to[1] = from[2];
    to[2] = from[1];
    to[3] = from[0];
    return r;
}
static inline F32 Swapped(F32 v)
{
    F32 r;
    char* from = (char*)&v;
    char* to = (char*)&r;
    to[0] = from[3];
    to[1] = from[2];
    to[2] = from[1];
    to[3] = from[0];
    return r;
}
static inline U16 Swapped(U16 v)
{
    U16 r;
    char* from = (char*)&v;
    char* to = (char*)&r;
    to[0] = from[1];
    to[1] = from[0];
    return r;
}
// In place
static inline void Swap(U32& x) { x = Swapped(x); }
static inline void Swap(S32& x) { x = Swapped(x); }
static inline void Swap(F32& x) { x = Swapped(x); }
static inline char* Bytes(U16& v) { return (char*)&v; }
static inline void Swap(U16& x)
{
    U16 v = x;
    U16 r;
    char* from = Bytes(v);
    char* to = Bytes(r);
    to[0] = from[1];
    to[1] = from[0];
    x = r;
}
static inline void Swap(Vec3f& v)
{
    v.x = Swapped(v.x);
    v.y = Swapped(v.y);
    v.z = Swapped(v.z);
}

#endif
