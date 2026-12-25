// The constructor of the avatar.
#define OWNS_80106A6C
#include "game/functions.h"
#include "game/sound.h"
#include "game/water.h"

class CAvatar;

// Two parts of CAvatar whose constructors the headers do not declare. They stand for AvatarVoice and WaterPoolFloater here.
struct AvatarVoicePart {
    char data[sizeof(AvatarVoice)];

    AvatarVoicePart(CAvatar* avatar);
};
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
#define AvatarVoice AvatarVoicePart
#define WaterPoolFloater AvatarWaterPart
#include "game/avatar.h"
#undef AvatarVoice
#undef WaterPoolFloater
#include "game/avatar_modes.h"

extern "C" {
void SetInventoryOwner(AvatarInventory* inventory, CAvatar* avatar) asm("AvatarInventory__SetAvatar");
}

// Also clears the handles of the spirit attack: that has to happen before the text item behind them is made.
inline AvatarVoicePart::AvatarVoicePart(CAvatar* avatar)
{
    AvatarVoice__Construct(this, avatar);
    avatar->spiritEmitter = 0;
    avatar->spiritSounds[0] = 0;
    avatar->spiritSounds[1] = 0;
}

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
    unk_5BA0 = 0;
    unk_5BA4 = 1;
    unk_5BA8 = 0;
    thwarkBone = 0xff;
    bolasBone = 0xff;
    clawsBone = 0xff;
    SetInventoryOwner(inventory, this);
    camera = 0;
    input = 0;
    forceAnimation = 1;
    unk_64B0 = 0;
    cameraRequest = 0;
    unk_64D4 = 0;
    carried = 0;
    unk_64DC = 0;
    held = 0;
    unk_64E0 = 0;
    unk_1CC = 0;
    unk_6374 = 0;
    hitFlags = 1;
    collision = this;
    unk_228 = 0;
    int i;
    GP(LazyValueBase)* values = &isOnGround;            // up to waterFlow
    for (i = 0; i < 19; i++) values[i] = 0;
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
    unk_636C = 0;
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
    unk_6540 = 0.0f;
}
