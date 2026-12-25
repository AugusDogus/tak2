// ControlSurface: a bone that the game turns by itself, such as the head of a plantman or the seat of a rider.
#include "game/functions.h"
#include "game/model.h"

ControlSurface::ControlSurface(const char* boneName, Skeleton* skeleton) { BindBone(boneName, skeleton); }

ControlSurface::~ControlSurface() {}

void ControlSurface::BindBone(const char* boneName, Skeleton* skeleton) {
    if (Skeleton__FindBoneByName(skeleton, &bone, boneName)) Bone__GetParentSpaceMatrix(bone, &rest);
    else bone = 0;
}

// The linker dropped the functions here, only their constants are left: those of a rotation about x and of one about y.
void ControlSurface__Dropped1(ControlSurface* self, float angle) {
    Mtx44 place;
    place.SetRotX(angle);
    place = place * self->rest;
    Bone__SetParentSpaceMatrix(self->bone, &place);
}

void ControlSurface__Dropped2(ControlSurface* self, float angle) {
    Mtx44 place;
    place.SetRotY(angle);
    place = place * self->rest;
    Bone__SetParentSpaceMatrix(self->bone, &place);
}

// Turns the bone around the z axis of its rest position. The angle is in radians.
void ControlSurface::SetAngle(float angle) {
    if (!bone) return;
    Mtx44 place;
    place.SetRotZ(angle);
    place = place * rest;
    Bone__SetParentSpaceMatrix(bone, &place);
}

// The linker dropped the function here, only its constants are left. The body is a guess: gives the bone the axes of its parent.
void ControlSurface__Dropped3(ControlSurface* self) {
    Mtx44 place;
    place.SetIdentity();
    Bone__SetParentSpaceMatrix(self->bone, &place);
}
