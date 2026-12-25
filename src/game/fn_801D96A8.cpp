#include "port/types.h"
#include "math/vec.h"
extern "C" float ts_PopFloat(void* o, int ch);
struct Scale33 : Mtx33 {
    Scale33(const Vec3f& s) {
        m[0] = s.x; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = s.y; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = s.z;
    }
};
struct Block {
    char p0[0x34];
    Vec3f pos;       // +0x34
    Mtx33 rot;       // +0x40
    char p64[0x27c - 0x64];
    Vec3f center;    // +0x27c
    Vec3f offset;    // +0x288
    char p294[0x2c4 - 0x294];
    Vec3f scale;     // +0x2c4
    void Update() { center = offset * rot + pos; }
};
struct Owner { char p0[0xc8]; GP(Block) block; };
// Moves the owner's oriented box: adds the vector argument (z first), scaled per axis, to the box offset (+0x288) and recomputes
// the world centre (+0x27c) = offset rotated by the matrix at +0x40 plus the position.
extern "C" void Simple__MoveOBB(Owner* o, int ch)
{
    Vec3f v;
    Vec3f& r = v;
    r.z = ts_PopFloat(o, ch);
    r.y = ts_PopFloat(o, ch);
    v.x = ts_PopFloat(o, ch);
    Block* b = o->block;
    b->offset += v * Scale33(b->scale);
    b->Update();
}
