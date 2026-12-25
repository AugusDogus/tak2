// ControlSurface: a bone that the game turns by itself, such as the head of a plantman or the seat of a rider.
#define OWNS_801E16EC
#include "game/functions.h"
#include "game/check.h"
#include "game/model.h"

struct ControlSurface {
    GP(Bone) bone;                  // 0 when the skeleton has no bone of that name
    Mtx44 rest;                     // 0x04, place of the bone in the space of its parent when it was bound

    ControlSurface(const char* boneName, Skeleton* skeleton);
    ~ControlSurface();
    void BindBone(const char* boneName, Skeleton* skeleton);
    void SetAngle(float angle);
};
SIZE_CHECK(ControlSurface, 0x44);

ControlSurface::ControlSurface(const char* boneName, Skeleton* skeleton) { BindBone(boneName, skeleton); }

ControlSurface::~ControlSurface() {}

void ControlSurface::BindBone(const char* boneName, Skeleton* skeleton) {
    if (Skeleton__FindBoneByName(skeleton, &bone, (char*)boneName)) Bone__GetParentSpaceMatrix(bone, &rest);
    else bone = 0;
}

// Turns the bone around the z axis of its rest position. The angle is in radians.
void ControlSurface::SetAngle(float angle) {
    if (!bone) return;
    Mtx44 place;
    place.SetRotZ(angle);
    place = place * rest;
    Bone__SetParentSpaceMatrix(bone, &place);
}
