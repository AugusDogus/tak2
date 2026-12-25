#ifndef GAME_INLINE_ANIMALS_H
#define GAME_INLINE_ANIMALS_H
// The head control of the animals (creatures/animal_scripts.cpp): the bones, which are 0xFF until they are looked up, script
// variables, and the bone matrices at rest. Static in a header, so that every file with it has a copy of its own.
#include "math/mtx.h"

static U8 gFrogHeadBone = 0xFF, gFrogSpineBone = 0xFF;
static S32 gFrogTargetVar = -1;
static S32 gFrogFramesVar = -1;
static Mtx44 gFrogHeadRest;
static U8 gSkunkHeadBone = 0xFF, gSkunkSpineBone = 0xFF;
static S32 gSkunkTargetVar = -1;
static S32 gSkunkFramesVar = -1;
static S32 gSkunkLastYawVar = -1;
static Mtx44 gSkunkHeadRest;
static U8 gBoarHeadBone = 0xFF, gBoarSpineBone = 0xFF;
static S32 gBoarTargetVar = -1;
static S32 gBoarFramesVar = -1;
static S32 gBoarLastYawVar = -1;
static Mtx44 gBoarHeadRest;
static U8 gBearHeadBone = 0xFF, gBearSpineBone = 0xFF;
static S32 gBearTargetVar = -1;
static S32 gBearFramesVar = -1;
static S32 gBearLastYawVar = -1;
static Mtx44 gBearHeadRest;
static U8 gBeaverHeadBone = 0xFF, gBeaverSpineBone = 0xFF;
static S32 gBeaverTargetVar = -1;
static S32 gBeaverFramesVar = -1;
static S32 gBeaverLastYawVar = -1;
static Mtx44 gBeaverHeadRest;
static U8 gGatorHeadBone = 0xFF, gGatorNeckBone = 0xFF;
static S32 gGatorTargetVar = -1;
static S32 gGatorFramesVar = -1;
static Mtx44 gGatorHeadRest;

#endif
