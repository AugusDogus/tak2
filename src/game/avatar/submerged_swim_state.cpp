// Swimming under water: constructor, tuning and start of the state, and its handlers for the stick and the A button.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/inline/avatar_helpers.h"

enum {
    ANIM_SWIM_DIVE = 0x1E00,
    ANIM_SWIM_SUBMERGED = 0x1F00
};

AvatarSwimSubmerged::AvatarSwimSubmerged(CAvatar* avatar, AvatarModeSwim* mode)
    : AvatarSwimState(avatar, mode),
      onStick(this, &AvatarSwimSubmerged::OnStick),
      onSwimPressed(this, &AvatarSwimSubmerged::OnSwimPressed),
      onSwimReleased(this, &AvatarSwimSubmerged::OnSwimReleased),
      onStartStroke(this, &AvatarSwimSubmerged::StartStroke),
      onQueueStroke(this, &AvatarSwimSubmerged::QueueStroke),
      onStartKick(this, &AvatarSwimSubmerged::StartKick),
      onStartGlide(this, &AvatarSwimSubmerged::StartGlide),
      onTryPickUp(this, &AvatarSwimSubmerged::TryPickUp)
{
    AvatarRegisterScriptMethod(this->avatar, onCompleteStroke.Set(this, &AvatarSwimSubmerged::CompleteStroke), "CompleteStroke",
                               0);
    AvatarRegisterScriptMethod(this->avatar, onMidDive.Set(this, &AvatarSwimSubmerged::MidDive), "MidDive", 0);
    AvatarRegisterScriptMethod(this->avatar, onCompleteDive.Set(this, &AvatarSwimSubmerged::CompleteDive), "CompleteDive", 0);
}

// Sets the handlers that never change and registers the settings.
void AvatarSwimSubmerged::Init()
{
    inputs.stick = &onStick;
    inputs.handlers[AVATAR_INPUT_B][AVATAR_INPUT_PRESSED] = &onTryPickUp;
    AvatarConfig__RegisterFloatSetting(&avatar->tuning, &SwimSubmergedStrokeSpeed, "SwimSubmergedStrokeSpeed", 2.0f, 0.0f, 10.0f, 1);
    AvatarConfig__RegisterFloatSetting(&avatar->tuning, &SwimSubmergedKickSpeed, "SwimSubmergedKickSpeed", 1.0f, 0.0f, 10.0f, 1);
    AvatarConfig__RegisterFloatSetting(&avatar->tuning, &SwimStrokeWindow, "SwimStrokeWindow", 0.25f, 0.0f, 2.0f, 0);
    AvatarConfig__RegisterFloatSetting(&avatar->tuning, &SwimDiveSpeed, "SwimDiveSpeed", 2.0f, 0.0f, 10.0f, 1);
    AvatarConfig__RegisterFloatSetting(&avatar->tuning, &SwimDivePitch, "SwimDivePitch", 1.2f, 0.0f, 1.57f, 1);
    divePush = 1.0f;
}

// The accelerations that hold the speeds of the settings against the drag, and the direction of the dive.
void AvatarSwimSubmerged::TuningChanged()
{
    AvatarModeSwim* swim = mode;
    kickAcceleration = swim->forwardDrag * SwimSubmergedKickSpeed;
    strokeAcceleration = swim->forwardDrag * SwimSubmergedStrokeSpeed;
    diveAcceleration = swim->forwardDrag * SwimDiveSpeed;
    diveDirection.Set(0.0f, -sinf(SwimDivePitch), cosf(SwimDivePitch));
}

// Coming from the surface it dives first. Otherwise it kicks or glides, depending on the button.
void AvatarSwimSubmerged::Begin()
{
    AvatarInputMap* map = &inputs;
    AvatarSwimTuning__SetLimits(&mode->tuning, &mode->tuning.swimLimits);
    mode->TuningChanged();
    CAvatar__SetInputMap(avatar, map);
    F32 x;
    F32 y;
    CAvatar__GetStick(avatar, &x, &y);
    OnStick(x, y);
    if (mode->diveStarted) {
        map->handlers[AVATAR_INPUT_A][AVATAR_INPUT_PRESSED] = &onQueueStroke;
        map->handlers[AVATAR_INPUT_A][AVATAR_INPUT_RELEASED] = &onSwimReleased;
        int held = CAvatar__IsInputHeld(avatar, AVATAR_INPUT_A);
        if (held) swimHeld = 1;
        else swimHeld = held;
        strokeWindow = SwimStrokeWindow;
        divePush = 0.0f;
        command = SWIM_DIVE;
        CActor__SetAnimScriptVarInt(avatar, "swimCommand", SWIM_STROKE, 0);
        CAvatar__StartAnimation(avatar, ANIM_SWIM_DIVE, 1, 1, 0, 1);
    } else {
        if (CAvatar__IsInputHeld(avatar, AVATAR_INPUT_A)) StartKick();
        else StartGlide();
        CAvatar__StartAnimation(avatar, ANIM_SWIM_SUBMERGED, 1, 1, 0, 1);
    }
}

// The stick: x sets the turn rate, y the pitch. The pitch stays 0 during the dive.
void AvatarSwimSubmerged::OnStick(float x, float y)
{
    if (Abs(x) < 0.0001f) x = 0.0f;
    AvatarModeSwim* swim = mode;
    swim->yawInput = -x * swim->tuning.limits->MaxTurnRate;
    swim->yawIsTarget = 0;
    if (mode->diveStarted) mode->wantedPitch = 0.0f;
    else mode->wantedPitch = y * mode->tuning.limits->MaxPitch;
}

// The A button while gliding: starts a stroke.
void AvatarSwimSubmerged::StartStroke()
{
    AvatarInputMap* map = &inputs;
    map->handlers[AVATAR_INPUT_A][AVATAR_INPUT_PRESSED] = &onQueueStroke;
    map->handlers[AVATAR_INPUT_A][AVATAR_INPUT_RELEASED] = &onSwimReleased;
    CActor__SetAnimScriptVarInt(avatar, "swimCommand", SWIM_STROKE, 0);
    command = SWIM_STROKE;
    QueueStroke();
}

// The A button during a stroke or a dive. Another stroke follows if this one ends within SwimStrokeWindow.
void AvatarSwimSubmerged::QueueStroke()
{
    swimHeld = 1;
    strokeWindow = SwimStrokeWindow;
}
