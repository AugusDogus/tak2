#ifndef GAME_BUFFER_OWNER_H
#define GAME_BUFFER_OWNER_H
#include "port/types.h"
#include "math/quat.h"
#include "math/vec.h"

// Class of a part that the object below owns (descriptive name).
class UnusedOwnedObject {
public:
    Vec3f pos;                      // the members are a guess that fits the size and the two constants of Reset
    Quat rot;                       // 0x0C
    char unk_1C[8];
    // vtable pointer at 0x24

    UnusedOwnedObject() { Reset(); }
    void Reset();
    virtual ~UnusedOwnedObject() {}
};

// Object with a buffer and a part; nothing in the game refers to it or to its vtable (descriptive name).
class BufferOwner {
public:
    GP(void) buffer;
    GP(UnusedOwnedObject) part;     // 0x04
    // vtable pointer at 0x08

    BufferOwner();
    virtual ~BufferOwner();
};

#endif
