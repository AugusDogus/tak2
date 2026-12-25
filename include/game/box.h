#ifndef GAME_BOX_H
#define GAME_BOX_H

#include "math/vec.h"

// Oriented bounding box (SceneMgr__IsOutsidePartitions). Points are tested in box space: subtract origin,
// rotate by rot. Min()/Max() accessors are required for matching: each call forms the
// pointer at its point of use.
struct Box {
    S32 pad0;
    Vec3f min;      // 0x04
    Vec3f max;      // 0x10
    S32 pad1c;
    GP(Mtx33) rot;     // 0x20
    GP(Vec3f) origin;  // 0x24

    const Vec3f& Min() const { return min; }
    const Vec3f& Max() const { return max; }
    bool Contains(const Vec3f& p) const {
        return p.x >= Min().x && p.x <= Max().x && p.y >= Min().y && p.y <= Max().y &&
               p.z >= Min().z && p.z <= Max().z;
    }
};

#endif
