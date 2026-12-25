// ControlSurface: a bone that the game turns by itself, such as the head of a plantman or the seat of a rider.
#include "game/functions.h"
#include "game/model.h"

ControlSurface::ControlSurface(const char* boneName, Skeleton* skeleton) { BindBone(boneName, skeleton); }

ControlSurface::~ControlSurface() {}

void ControlSurface::BindBone(const char* boneName, Skeleton* skeleton) {
    if (Skeleton__FindBoneByName(skeleton, &bone, boneName)) Bone__GetParentSpaceMatrix(bone, &rest);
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
