// The constructor of the avatar.
#include "game/functions.h"
#include "game/sound.h"
#include "game/water.h"
#include "game/water_waves.h"

class CAvatar;

// WaterPoolFloater with the constructor that the header does not declare.
struct AvatarWaterPart {
    F32 minRadius, maxRadius;
    U8 rings;
    S32 unk_0C;
    F32 weight;
    F32 topSpeed;

    AvatarWaterPart() { unk_0C = 0; }
    virtual const Vec3f& GetPos();
    virtual void* GetShape();
    virtual const Vec3f& GetVel();
};
SIZE_CHECK(AvatarWaterPart, sizeof(WaterPoolFloater));
#define WaterPoolFloater AvatarWaterPart
#include "game/avatar.h"
#undef WaterPoolFloater
#include "game/avatar_modes.h"

CAvatar::CAvatar(AvatarInventory* items)
    : CProtagonist(kClass_Avatar[0]), noLedgeHang(0), boardMode(this), interactMode(this), ledgeMode(this), ropeMode(this),
      ziplineMode(this), roamMode(this), updraftMode(this), swimMode(this), mountMode(this), mode1(this), deadMode(this),
      floatMode(this), cameraOverrides(8), inventory(items), weapons(this), guises(this), nearby(8), voice(this)
{
    modes[AVATAR_MODE_ZIPLINE] = &ziplineMode;
    modes[AVATAR_MODE_ROPE] = &ropeMode;
    modes[AVATAR_MODE_ROAM] = &roamMode;
    modes[AVATAR_MODE_UPDRAFT] = &updraftMode;
    modes[AVATAR_MODE_SWIM] = &swimMode;
    modes[AVATAR_MODE_FLOAT] = &floatMode;
    modes[AVATAR_MODE_LEDGE] = &ledgeMode;
    modes[AVATAR_MODE_MOUNT] = &mountMode;
    modes[AVATAR_MODE_BOARD] = &boardMode;
    modes[AVATAR_MODE_INTERACT] = &interactMode;
    modes[AVATAR_MODE_1] = &mode1;
    modes[AVATAR_MODE_DEAD] = &deadMode;
    state = 0;
    canLeaveCatapult = 0;
    leaveCatapultHint = 1;
    goReceiver = 0;
    thwarkBone = 0xff;
    bolasBone = 0xff;
    clawsBone = 0xff;
    AvatarInventory__SetAvatar(inventory, this);
    camera = 0;
    input = 0;
    forceAnimation = 1;
    linkCameraRequests = 0;
    cameraRequest = 0;
    nearestPickup = 0;
    carried = 0;
    usedDevice = 0;
    held = 0;
    unk_64E0 = 0;
    remapAnimation = 0;
    heldWeapon = 0;
    hitFlags = 1;
    collision = this;
    formButtonUsed = 0;
    int i;
    AvatarValueTable& values = Values();
    for (i = 0; i < AVATAR_VALUE_COUNT; i++) values.all[i] = 0;
    unk_6100 = 0;
    unk_20C = 0;
    for (i = 0; i < 20; i++) {
        safePos[i].Set(0.0f, 0.0f, 0.0f);
        safeYaw[i] = 0.0f;
        safeUsed[i] = 0;
    }
    powerLevel = 0;
    headScale = 1.0f;
    headScaleSpeed = 0.0f;
    headScaleRest = 1.0f;
    timesAppeared = 0;
    stunTime = 0.0f;
    for (i = 0; i < 24; i++) recentLinesB[i] = -1;
    for (i = 0; i < 3; i++) recentLinesC[i] = -1;
    for (i = 0; i < 16; i++) recentIdleLines[i] = -1;
    for (i = 0; i < 12; i++) recentSplatLines[i] = -1;
    for (i = 0; i < 9; i++) recentLinesA[i] = -1;
    selectShape = 0;
    restoring = 0;
    useEvent = 0;
    CAvatar__ResetDoorTimer(this);
    magnetTime = 0.0f;
}
