// Swimming under water: constructor, tuning and start of the state, and its handlers for the stick and the A button.
#include "game/functions.h"
#include "game/avatar.h"

extern template struct FunctorA<AvatarSwimSubmerged>;
extern template struct FunctorB<AvatarSwimSubmerged>;
extern template struct EventFunctor<AvatarSwimSubmerged>;

// What the swimmer does, AvatarSwimSubmerged::command. The animation script gets it as "swimCommand", with SWIM_STROKE for a dive.
enum SwimCommand {
    SWIM_GLIDE = 0,         // the A button is up
    SWIM_KICK = 1,          // the A button is held
    SWIM_STROKE = 2,
    SWIM_DIVE = 3           // from the surface
};

enum {
    ANIM_SWIM_DIVE = 0x1E00,
    ANIM_SWIM_SUBMERGED = 0x1F00
};

// Rows, by the keys of the default mapping, and columns of AvatarInputMap::handlers.
enum { INPUT_B = 0, INPUT_A = 4 };
enum { INPUT_PRESSED = 0, INPUT_RELEASED = 1 };

extern "C" {
void RegisterFloat(AvatarTuning* tuning, F32* value, const char* name, float def, float min, float max, int notify)
    asm("AvatarConfig__RegisterFloatSetting");
}

AvatarSwimSubmerged::AvatarSwimSubmerged(CAvatar* avatar, AvatarModeSwim* mode)
    : AvatarSwimState(avatar, mode),
      on_F4(this, &AvatarSwimSubmerged::On_80123E18),
      on_104(this, &AvatarSwimSubmerged::On_80182964),
      on_114(this, &AvatarSwimSubmerged::On_80182970),
      on_124(this, &AvatarSwimSubmerged::On_80123E8C),
      on_134(this, &AvatarSwimSubmerged::On_80123EF0),
      on_144(this, &AvatarSwimSubmerged::On_80124038),
      on_154(this, &AvatarSwimSubmerged::On_80124098),
      on_164(this, &AvatarSwimSubmerged::On_8012425C)
{
    AvatarRegisterScriptMethod(this->avatar, onCompleteStroke.Set(this, &AvatarSwimSubmerged::CompleteStroke), "CompleteStroke",
                               0);
    AvatarRegisterScriptMethod(this->avatar, onMidDive.Set(this, &AvatarSwimSubmerged::MidDive), "MidDive", 0);
    AvatarRegisterScriptMethod(this->avatar, onCompleteDive.Set(this, &AvatarSwimSubmerged::CompleteDive), "CompleteDive", 0);
}

// Sets the handlers that never change and registers the settings.
void AvatarSwimSubmerged::Init()
{
    inputs.stick = &on_F4;
    inputs.handlers[INPUT_B][INPUT_PRESSED] = &on_164;
    RegisterFloat(&avatar->tuning, &SwimSubmergedStrokeSpeed, "SwimSubmergedStrokeSpeed", 2.0f, 0.0f, 10.0f, 1);
    RegisterFloat(&avatar->tuning, &SwimSubmergedKickSpeed, "SwimSubmergedKickSpeed", 1.0f, 0.0f, 10.0f, 1);
    RegisterFloat(&avatar->tuning, &SwimStrokeWindow, "SwimStrokeWindow", 0.25f, 0.0f, 2.0f, 0);
    RegisterFloat(&avatar->tuning, &SwimDiveSpeed, "SwimDiveSpeed", 2.0f, 0.0f, 10.0f, 1);
    RegisterFloat(&avatar->tuning, &SwimDivePitch, "SwimDivePitch", 1.2f, 0.0f, 1.57f, 1);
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
    AvatarSwimSubmerged__OnStick(this, x, y);
    if (mode->diveStarted) {
        map->handlers[INPUT_A][INPUT_PRESSED] = &on_134;
        map->handlers[INPUT_A][INPUT_RELEASED] = &on_114;
        int held = CAvatar__IsInputHeld(avatar, INPUT_A);
        if (held) swimHeld = 1;
        else swimHeld = held;
        strokeWindow = SwimStrokeWindow;
        divePush = 0.0f;
        command = SWIM_DIVE;
        CActor__SetAnimScriptVarInt(avatar, "swimCommand", SWIM_STROKE, 0);
        CAvatar__StartAnimation(avatar, ANIM_SWIM_DIVE, 1, 1, 0, 1);
    } else {
        if (CAvatar__IsInputHeld(avatar, INPUT_A)) AvatarSwimSubmerged__StartKick(this);
        else AvatarSwimSubmerged__StartGlide(this);
        CAvatar__StartAnimation(avatar, ANIM_SWIM_SUBMERGED, 1, 1, 0, 1);
    }
}

extern "C" {
// The stick: x sets the turn rate, y the pitch. The pitch stays 0 during the dive.
void AvatarSwimSubmerged__OnStick(AvatarSwimSubmerged* self, float x, float y)
{
    if (Abs(x) < 0.0001f) x = 0.0f;
    AvatarModeSwim* swim = self->mode;
    swim->yawInput = -x * swim->tuning.limits->MaxTurnRate;
    swim->yawIsTarget = 0;
    if (self->mode->diveStarted) self->mode->wantedPitch = 0.0f;
    else self->mode->wantedPitch = y * self->mode->tuning.limits->MaxPitch;
}

// The A button while gliding: starts a stroke.
void AvatarSwimSubmerged__StartStroke(AvatarSwimSubmerged* self)
{
    AvatarInputMap* map = &self->inputs;
    map->handlers[INPUT_A][INPUT_PRESSED] = &self->on_134;
    map->handlers[INPUT_A][INPUT_RELEASED] = &self->on_114;
    CActor__SetAnimScriptVarInt(self->avatar, "swimCommand", SWIM_STROKE, 0);
    self->command = SWIM_STROKE;
    AvatarSwimSubmerged__QueueStroke(self);
}

// The A button during a stroke or a dive. Another stroke follows if this one ends within SwimStrokeWindow.
void AvatarSwimSubmerged__QueueStroke(AvatarSwimSubmerged* self)
{
    self->swimHeld = 1;
    self->strokeWindow = self->SwimStrokeWindow;
}
}
