// Game object family whose vptr sits at +0xa0 (data first); the slots seen so far.
// Fillers keep slot numbers: slot N is the Nth virtual (see game/vtab.h).
#ifndef GAME_OBJA0_H
#define GAME_OBJA0_H
#include "game/vtab.h"
#include "math/vec.h"
struct ObjA0 {
    char d[0xa0];
    VS6(a)                              // 0-5
    virtual Vec3f GetV();               // 6
    virtual void V7();                  // 7
    virtual void V8(float f);           // 8
    virtual void V9(float f);           // 9
    virtual void V10();                 // 10
    VS6(b)                              // 11-16
    virtual float Value(float f);       // 17
    virtual float Value2(float f);      // 18
    VS4(c)                              // 19-22
    virtual int Fixed();                // 23
};
#endif
