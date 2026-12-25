// Swimming under water: constructor, tuning and start of the state, and its handlers for the stick and the stroke button.
#define OWNS_8011F7F0
#include "game/functions.h"
#include "game/avatar.h"

extern template struct FunctorA<AvatarSwimSubmerged>;
extern template struct FunctorB<AvatarSwimSubmerged>;
extern template struct EventFunctor<AvatarSwimSubmerged>;

// AvatarSwimSubmerged::unk_1A4 and the value of the animation variable "swimCommand".
enum {
    SWIM_GLIDE = 0,
    SWIM_KICK = 1,
    SWIM_STROKE = 2,
    SWIM_DIVE = 3                           // from the surface, the variable is SWIM_STROKE
};

enum {
    ANIM_SWIM_DIVE = 0x1E00,
    ANIM_SWIM_SUBMERGED = 0x1F00
};

enum { INPUT_SWIM = 4 };                    // index in AvatarInputMap::handlers

extern "C" {
void AvatarSwimSubmerged__OnStick(AvatarSwimSubmerged* self, float x, float y);
void AvatarSwimSubmerged__QueueStroke(AvatarSwimSubmerged* self);
void RegisterSetting(AvatarTuning* tuning, F32* value, const char* name, float initial, float min, float max, int flag)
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
    inputs.handlers[0][0] = &on_164;
    RegisterSetting(&avatar->tuning, &SwimSubmergedStrokeSpeed, "SwimSubmergedStrokeSpeed", 2.0f, 0.0f, 10.0f, 1);
    RegisterSetting(&avatar->tuning, &SwimSubmergedKickSpeed, "SwimSubmergedKickSpeed", 1.0f, 0.0f, 10.0f, 1);
    RegisterSetting(&avatar->tuning, &SwimStrokeWindow, "SwimStrokeWindow", 0.25f, 0.0f, 2.0f, 0);
    RegisterSetting(&avatar->tuning, &SwimDiveSpeed, "SwimDiveSpeed", 2.0f, 0.0f, 10.0f, 1);
    RegisterSetting(&avatar->tuning, &SwimDivePitch, "SwimDivePitch", 1.2f, 0.0f, 1.57f, 1);
    unk_1E0 = 1.0f;
}

// The accelerations that hold the speeds of the settings against the drag, and the direction of the dive.
void AvatarSwimSubmerged::TuningChanged()
{
    AvatarModeSwim* swim = mode;
    unk_1C8 = swim->forwardDrag * SwimSubmergedKickSpeed;
    unk_1CC = swim->forwardDrag * SwimSubmergedStrokeSpeed;
    unk_1DC = swim->forwardDrag * SwimDiveSpeed;
    unk_1D0.Set(0.0f, -sinf(SwimDivePitch), cosf(SwimDivePitch));
}

// Coming from the surface it dives first. Otherwise it kicks or glides, depending on the button.
void AvatarSwimSubmerged::Begin()
{
    AvatarInputMap* map = &inputs;
    AvatarSwimTuning__SetLimits((char*)&mode->tuning, (char*)&mode->tuning.swimLimits);
    mode->TuningChanged();
    CAvatar__SetInputMap(avatar, map);
    F32 x;
    F32 y;
    CAvatar__GetStick(avatar, &x, &y);
    AvatarSwimSubmerged__OnStick(this, x, y);
    if (mode->unk_5BC) {
        map->handlers[INPUT_SWIM][0] = &on_134;
        map->handlers[INPUT_SWIM][1] = &on_114;
        int held = CAvatar__IsInputHeld((char*)avatar, INPUT_SWIM);
        if (held) unk_1A8 = 1;
        else unk_1A8 = held;
        unk_1AC = SwimStrokeWindow;
        unk_1E0 = 0.0f;
        unk_1A4 = SWIM_DIVE;
        CActor__SetAnimScriptVarInt((char*)avatar, "swimCommand", SWIM_STROKE, 0);
        CAvatar__StartAnimation(avatar, ANIM_SWIM_DIVE, 1, 1, 0, 1);
    } else {
        if (CAvatar__IsInputHeld((char*)avatar, INPUT_SWIM)) AvatarSwimSubmerged__StartKick((char*)this);
        else AvatarSwimSubmerged__StartGlide((char*)this);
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
    if (self->mode->unk_5BC) self->mode->wantedPitch = 0.0f;
    else self->mode->wantedPitch = y * self->mode->tuning.limits->MaxPitch;
}

// The button was pressed while gliding: starts a stroke.
void AvatarSwimSubmerged__StartStroke(AvatarSwimSubmerged* self)
{
    AvatarInputMap* map = &self->inputs;
    map->handlers[INPUT_SWIM][0] = &self->on_134;
    map->handlers[INPUT_SWIM][1] = &self->on_114;
    CActor__SetAnimScriptVarInt((char*)self->avatar, "swimCommand", SWIM_STROKE, 0);
    self->unk_1A4 = SWIM_STROKE;
    AvatarSwimSubmerged__QueueStroke(self);
}

// The button was pressed during a stroke or a dive. Another stroke follows if this one ends within SwimStrokeWindow.
void AvatarSwimSubmerged__QueueStroke(AvatarSwimSubmerged* self)
{
    self->unk_1A8 = 1;
    self->unk_1AC = self->SwimStrokeWindow;
}
}
