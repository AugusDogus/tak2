// Swimming at the surface: the settings of the three forms, the handlers for the stick and the buttons, the choice between
// stroke, kick and glide, the jump, and the splashes.
#define OWNS_8014A7C4
#include "math/plain_calls.h"
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/events.h"
#include "game/pickups.h"
#include "game/script.h"
#include "game/water.h"

extern template struct FunctorA<AvatarSwimSurface>;
extern template struct FunctorB<AvatarSwimSurface>;
extern template struct EventFunctor<AvatarSwimSurface>;

// Values of the animation variable "swimCommand".
enum SwimCommand {
    SWIM_GLIDE = 0,
    SWIM_KICK = 1,
    SWIM_STROKE = 2,
    SWIM_JUMP = 3
};

// Flags in AvatarSwimSurface::unk_23C, 0 for a glide. Both are set for a kick that speeds the swimmer up.
enum {
    PROPEL_STROKE = 0x1,
    PROPEL_KICK = 0x2
};

enum { INPUT_PICK_UP = 0, INPUT_JUMP = 4 };                 // rows of AvatarInputMap::handlers
enum { INPUT_PRESSED = 0 };
enum { INTERACT_PICK_UP = 9 };                              // AvatarInteractState::step
enum { PICKUP_BY_BUTTON = 0x1 };                            // PickupType::flags: taken with the button, not by touch
enum {
    ANIM_SWIM_SURFACE = 0x600,
    ANIM_ID_SURFACE_STROKE = 0x3E80013
};
enum { MAX_RIPPLES = 10 };                                  // no splash in a pool that has as many

extern "C" {
extern S32 lbl_80405F88;                // random seed
extern F32 lbl_80406F70;                // pi / 2

void RegisterSetting(AvatarTuning* tuning, F32* value, const char* name, float initial, float min, float max, int flag)
    asm("AvatarConfig__RegisterFloatSetting");

void AvatarSwimSurface__OnStick(AvatarSwimSurface* self, float x, float y);
void AvatarSwimSurface__ChoosePropulsion(AvatarSwimSurface* self);
void AvatarSwimSurface__ResetSplashTimer(AvatarSwimSurface* self);
}

// The constructor of the item use stands between the base and the handlers.
AvatarSwimSurface::AvatarSwimSurface(CAvatar* avatar, AvatarModeSwim* mode)
    : AvatarSwimState(avatar, mode),
      on_10C((fn_80154C30(unk_F4, (char*)avatar, (char*)&inputs), this), &AvatarSwimSurface::On_8014B714),
      on_11C(this, &AvatarSwimSurface::On_8014BB00),
      on_12C(this, &AvatarSwimSurface::On_8014BC38),
      on_13C(this, &AvatarSwimSurface::On_8014BC48),
      on_14C(this, &AvatarSwimSurface::On_8014BCE8),
      on_15C(this, &AvatarSwimSurface::On_8014BCEC)
{
    tuning = &swim;
    AvatarRegisterScriptMethod(this->avatar, onCompleteSurfaceStroke.Set(this, &AvatarSwimSurface::CompleteSurfaceStroke),
                               "CompleteSurfaceStroke", 0);
    AvatarRegisterScriptMethod(this->avatar, onCompleteJump.Set(this, &AvatarSwimSurface::CompleteJump), "CompleteJump", 0);
}

// Installs the handlers and registers the settings. unk_254 is the length of a stroke in seconds.
void AvatarSwimSurface::Init()
{
    AvatarInputMap* map = &inputs;
    map->stick = &on_10C;
    map->handlers[INPUT_JUMP][INPUT_PRESSED] = &on_11C;
    map->handlers[INPUT_PICK_UP][INPUT_PRESSED] = &on_13C;
#define SETTING(member, name, flag, initial, min, max) RegisterSetting(&avatar->tuning, &member, name, initial, min, max, flag)
    SETTING(swim.NoThrustThreshold, "SwimSurfaceNoThrustThreshold", 0, 0.1f, 0.0f, 1.0f);
    SETTING(swim.StrokeSpeed, "SwimSurfaceStrokeSpeed", 1, 3.0f, 0.0f, 10.0f);
    SETTING(swim.KickSpeed, "SwimSurfaceKickSpeed", 1, 2.0f, 0.0f, 10.0f);
    SETTING(swim.JumpDeltaSpeed, "SwimJumpDeltaSpeed", 1, 5.0f, 0.0f, 30.0f);
    float quarterTurn = lbl_80406F70;
    SETTING(swim.JumpAngle, "SwimJumpAngle", 1, 1.0f, 0.0f, quarterTurn);
    SETTING(swim.MinPropulsionTime, "SwimMinPropulsionTime", 0, 0.5f, 0.0f, 5.0f);
    SETTING(swim.MaxPropulsionTime, "SwimMaxPropulsionTime", 0, 3.0f, 0.0f, 5.0f);
    SETTING(swim.PropulsionThresholdBuffer, "SwimPropulsionThresholdBuffer", 0, 0.5f, 0.0f, 10.0f);
    SETTING(swim.StillSpriteEmitFrequency, "SwimStillSpriteEmitFrequency", 0, 0.4f, 0.0f, 2.0f);
    SETTING(swim.StillSpriteEmitFreqRandomness, "SwimStillSpriteEmitFreqRandomness", 0, 0.0f, 0.0f, 2.0f);
    SETTING(swim.MoveSpriteEmitFrequency, "SwimMoveSpriteEmitFrequency", 0, 0.16f, 0.0f, 2.0f);
    SETTING(swim.MoveSpriteEmitFreqRandomness, "SwimMoveSpriteEmitFreqRandomness", 0, 0.0f, 0.0f, 2.0f);
    SETTING(swim.SpriteEmitSpeedThreshold, "SwimSpriteEmitSpeedThreshold", 0, 2.0f, 0.0f, 10.0f);
    SETTING(juju.NoThrustThreshold, "JujuSwimSurfaceNoThrustThreshold", 0, 0.1f, 0.0f, 1.0f);
    SETTING(juju.StrokeSpeed, "JujuSwimSurfaceStrokeSpeed", 1, 3.0f, 0.0f, 10.0f);
    SETTING(juju.KickSpeed, "JujuSwimSurfaceKickSpeed", 1, 2.0f, 0.0f, 10.0f);
    SETTING(juju.JumpDeltaSpeed, "JujuSwimJumpDeltaSpeed", 1, 5.0f, 0.0f, 30.0f);
    SETTING(juju.JumpAngle, "JujuSwimJumpAngle", 1, 1.0f, 0.0f, quarterTurn);
    SETTING(juju.MinPropulsionTime, "JujuSwimMinPropulsionTime", 0, 0.5f, 0.0f, 5.0f);
    SETTING(juju.MaxPropulsionTime, "JujuSwimMaxPropulsionTime", 0, 3.0f, 0.0f, 5.0f);
    SETTING(juju.PropulsionThresholdBuffer, "JujuSwimPropulsionThresholdBuffer", 0, 0.5f, 0.0f, 10.0f);
    SETTING(juju.StillSpriteEmitFrequency, "JujuSwimStillSpriteEmitFrequency", 0, 0.4f, 0.0f, 2.0f);
    SETTING(juju.StillSpriteEmitFreqRandomness, "JujuSwimStillSpriteEmitFreqRandomness", 0, 0.0f, 0.0f, 2.0f);
    SETTING(juju.MoveSpriteEmitFrequency, "JujuSwimMoveSpriteEmitFrequency", 0, 0.16f, 0.0f, 2.0f);
    SETTING(juju.MoveSpriteEmitFreqRandomness, "JujuSwimMoveSpriteEmitFreqRandomness", 0, 0.0f, 0.0f, 2.0f);
    SETTING(juju.SpriteEmitSpeedThreshold, "JujuSwimSpriteEmitSpeedThreshold", 0, 2.0f, 0.0f, 10.0f);
    SETTING(frog.NoThrustThreshold, "FrogSwimSurfaceNoThrustThreshold", 0, 0.1f, 0.0f, 1.0f);
    SETTING(frog.StrokeSpeed, "FrogSwimSurfaceStrokeSpeed", 1, 3.0f, 0.0f, 10.0f);
    SETTING(frog.KickSpeed, "FrogSwimSurfaceKickSpeed", 1, 2.0f, 0.0f, 10.0f);
    SETTING(frog.JumpDeltaSpeed, "FrogSwimJumpDeltaSpeed", 1, 5.0f, 0.0f, 30.0f);
    SETTING(frog.JumpAngle, "FrogSwimJumpAngle", 1, 1.0f, 0.0f, quarterTurn);
    SETTING(frog.MinPropulsionTime, "FrogSwimMinPropulsionTime", 0, 0.5f, 0.0f, 5.0f);
    SETTING(frog.MaxPropulsionTime, "FrogSwimMaxPropulsionTime", 0, 3.0f, 0.0f, 5.0f);
    SETTING(frog.PropulsionThresholdBuffer, "FrogSwimPropulsionThresholdBuffer", 0, 0.5f, 0.0f, 10.0f);
    SETTING(frog.StillSpriteEmitFrequency, "FrogSwimStillSpriteEmitFrequency", 0, 0.4f, 0.0f, 2.0f);
    SETTING(frog.StillSpriteEmitFreqRandomness, "FrogSwimStillSpriteEmitFreqRandomness", 0, 0.0f, 0.0f, 2.0f);
    SETTING(frog.MoveSpriteEmitFrequency, "FrogSwimMoveSpriteEmitFrequency", 0, 0.16f, 0.0f, 2.0f);
    SETTING(frog.MoveSpriteEmitFreqRandomness, "FrogSwimMoveSpriteEmitFreqRandomness", 0, 0.0f, 0.0f, 2.0f);
    SETTING(frog.SpriteEmitSpeedThreshold, "FrogSwimSpriteEmitSpeedThreshold", 0, 2.0f, 0.0f, 10.0f);
#undef SETTING
    int stroke = AnimationTable__GetById(avatar->ts->animations, ANIM_ID_SURFACE_STROKE);
    unk_254 = (float)Animation__GetLength(stroke) * (1.0f / kScriptTicksPerSecond);
}

// unk_22C is the acceleration that holds the stroke speed against the drag, unk_258 the share of a speed difference that is
// left after one stroke.
void AvatarSwimSurface::TuningChanged()
{
    AvatarSurfaceSwimTuning* t = tuning;
    unk_22C = mode->forwardDrag * t->StrokeSpeed;
    float up = tuning->JumpDeltaSpeed * sinf(t->JumpAngle);
    float cosine = cosf(tuning->JumpAngle);
    jumpVelocity.Set(0.0f, up, tuning->JumpDeltaSpeed * cosine);
    unk_258 = expf(-unk_254 * mode->forwardDrag);
}

static inline bool HasJuju(AvatarInventory* inventory, float amount) { return AvatarInventory__GetAmount(inventory, AVATAR_ITEM_JUJU) >= amount; }

// Selects the settings of the form: with juju power, as a frog, or the normal ones. The set is copied over `swim`, where
// `tuning` always points, so the normal values are lost after the first change of the form.
void AvatarSwimSurface::Think()
{
    AvatarModeSwim__TrackWaterLevel((char*)mode);
    if (AvatarInventory__WantsPower(avatar->inventory) != 0 && HasJuju(avatar->inventory, avatar->tuning.jujuMoveCostPerSecond)) {
        AvatarModeSwim* m = mode;
        AvatarSwimTuning__SetDepths((char*)&m->tuning, (char*)&m->tuning.juju);
        *tuning = juju;
    } else if (avatar->inventory->guise == AVATAR_ITEM_FROG) {
        AvatarModeSwim* m = mode;
        AvatarSwimTuning__SetDepths((char*)&m->tuning, (char*)&m->tuning.frog);
        *tuning = frog;
    } else {
        AvatarSwimTuning* t = &mode->tuning;
        AvatarSwimTuning__SetDepths((char*)t, (char*)&t->swim);
        *tuning = swim;
    }
    TuningChanged();
}

// A world direction in the space of the matrix.
static inline Vec3f ToLocal(const Mtx33& m, const Vec3f& v)
{
    return Vec3f(v.x * m.m[0] + v.y * m.m[1] + v.z * m.m[2],
                 v.x * m.m[3] + v.y * m.m[4] + v.z * m.m[5],
                 v.x * m.m[6] + v.y * m.m[7] + v.z * m.m[8]);
}

// Starts with the forward speed that the avatar has.
void AvatarSwimSurface::Begin()
{
    AvatarSwimTuning__SetLimits((char*)&mode->tuning, (char*)&mode->tuning.swimLimits);
    mode->TuningChanged();
    CAvatar__SetInputMap(avatar, &inputs);
    unk_104 = 0;
    unk_23C = 0;
    unk_248 = 0.0f;
    unk_244 = Z(ToLocal(avatar->rot, avatar->vel));
    F32 x;
    F32 y;
    CAvatar__GetStick(avatar, &x, &y);
    AvatarSwimSurface__OnStick(this, x, y);
    mode->wantedPitch = 0.0f;
    CAvatar__StartAnimation(avatar, ANIM_SWIM_SURFACE, 1, 1, 0, 1);
    AvatarSwimSurface__ResetSplashTimer(this);
}

void AvatarSwimSurface::Step(F32 dt) { AvatarModeSwim__Step((int)mode, dt); }

// The estimated speed unk_244 goes toward the speed of the current stroke or kick, or toward 0. Swimming with juju power costs
// juju in proportion to it.
void AvatarSwimSurface::EndStep(F32 dt)
{
    float k = mode->forwardDrag * dt;
    U32 propulsion = unk_23C;
    if (propulsion & PROPEL_KICK) unk_244 = (k * tuning->KickSpeed + unk_244) / (k + 1.0f);
    else if (propulsion & PROPEL_STROKE) unk_244 = (k * tuning->StrokeSpeed + unk_244) / (k + 1.0f);
    else unk_244 = unk_244 / (k + 1.0f);
    unk_248 = unk_248 - dt;
    unk_108 = unk_108 - dt;
    AvatarModeSwim__EndStep(mode, dt);
    if (AvatarInventory__WantsPower(avatar->inventory)) {
        CAvatar* a = avatar;
        AvatarInventory__PayJuju(a->inventory, 0, a->tuning.jujuMoveCostPerSecond * dt * (unk_244 / tuning->StrokeSpeed));
    }
}

static inline void SetHeading(AvatarModeSwim* mode, float heading)
{
    mode->yawInput = heading;
    mode->yawIsTarget = 1;
}
static inline void SetTurnRate(AvatarModeSwim* mode, float rate)
{
    mode->yawIsTarget = 0;
    mode->yawInput = rate;
}
static inline void Turn(AvatarModeSwim* mode, float x) { SetTurnRate(mode, -x * mode->tuning.limits->MaxTurnRate); }
static inline void StopTurning(AvatarModeSwim* mode)
{
    mode->yawInput = 0.0f;
    mode->yawIsTarget = 0;
}

extern "C" {
// The stick. With most cameras its direction is the heading to swim to, as seen by the camera, and its deflection the speed.
// With the user camera x turns the swimmer; with the cameras that are not listed x turns and y is the speed. A new stroke,
// kick or glide is chosen when its time is over or the wanted speed has left the range of the current one.
void AvatarSwimSurface__OnStick(AvatarSwimSurface* self, float x, float y)
{
    CCameraMgr* camera = self->avatar->camera;
    int type = kUnknownCam;
    if (!Avatar__AreInputAxesNearZero(x, y) && camera) type = camera->stack.CurrentId();
    float drive;
    if (self->unk_104) {
        StopTurning(self->mode);
        drive = 0.0f;
    } else if (type == kBanjoCam || type == kSpectatorCam || type == kLinkCam || type == kFollowCam || type == kFixedCam ||
               type == kUserCam) {
        if (type != kFollowCam && type != kUserCam) {
            float heading = Atan2(-camera->rot.m[6], -camera->rot.m[8]);
            SetHeading(self->mode, WrapPi(heading + Avatar__GetInputAngleRadians(x, y)));
        } else if (type == kUserCam) {
            if (Abs(x) < 0.0001f) x = 0.0f;
            Turn(self->mode, x);
        } else {
            float heading = FollowCamera__GetHeadingRadians((FollowCamera*)(Camera*)camera->stack.cur);
            SetHeading(self->mode, WrapPi(heading + Avatar__GetInputAngleRadians(x, y)));
        }
        float deflection = Avatar__GetInputLength(x, y);
        if (deflection < self->tuning->NoThrustThreshold) drive = 0.0f;
        else drive = (deflection - self->tuning->NoThrustThreshold) / (1.0f - self->tuning->NoThrustThreshold);
    } else {
        if (Abs(x) < 0.0001f) x = 0.0f;
        Turn(self->mode, x);
        drive = y;
    }
    self->mode->velocity.Set(0.0f, 0.0f, drive * self->unk_22C);
    self->unk_240 = drive * self->tuning->StrokeSpeed;
    if (self->unk_23C != PROPEL_STROKE &&
        (self->unk_248 <= 0.0f || self->unk_240 < self->unk_24C || self->unk_240 > self->unk_250))
        AvatarSwimSurface__ChoosePropulsion(self);
}

// Event at the end of a stroke.
void CompleteSurfaceStroke(AvatarSwimSurface* self) { AvatarSwimSurface__ChoosePropulsion(self); }

// Button handler: starts the jump out of the water. The stick is ignored until CompleteJump.
void AvatarSwimSurface__StartJump(AvatarSwimSurface* self)
{
    CActor__SetAnimScriptVarInt((char*)self->avatar, "swimCommand", SWIM_JUMP, 0);
    self->unk_104 = 1;
}

// Event of the jump animation: the avatar gets the speed of the jump.
void CompleteJump(AvatarSwimSurface* self)
{
    self->avatar->vel += self->jumpVelocity * self->avatar->rot;
    self->unk_104 = 0;
    AvatarSwimSurface__ChoosePropulsion(self);
}

// Starts a dive. Init does not bind it to a button.
void AvatarSwimSurface__StartDive(AvatarSwimSurface* self) { self->mode->unk_5BC = 1; }

// Button handler: with empty hands, picks up an object in front of the swimmer, within 1.5 units and 90 degrees to each side.
void AvatarSwimSurface__TryPickUp(AvatarSwimSurface* self)
{
    CAvatar* avatar = self->avatar;
    if (avatar->inventory->handItem) return;
    if (!CAvatar__FindTarget(avatar, kClass_Pickup, -1, (char*)&avatar->unk_64D4, 1.5f, Rad(90.0f), 0, 1.0f)) return;
    avatar = self->avatar;
    if (((CPickup*)(CActor*)avatar->unk_64D4)->info->flags & PICKUP_BY_BUTTON)
        AvatarInteractState__Start((char*)&avatar->interactMode.state, INTERACT_PICK_UP);
}

void fn_8014BCE8(AvatarSwimSurface* self) {}
void fn_8014BCEC(AvatarSwimSurface* self) {}

// Chooses what to do next to get from the estimated speed (unk_244) to the wanted one (unk_240). To speed up it strokes, or
// kicks if a kick of a random time (unk_248) is enough. To slow down it glides, or kicks if a glide would lose too much.
// Between the two results chance decides. unk_24C and unk_250 become the range of wanted speeds for which the choice holds.
void AvatarSwimSurface__ChoosePropulsion(AvatarSwimSurface* self)
{
    if (self->unk_240 > self->unk_244) {
        self->unk_24C = self->unk_244 - self->tuning->PropulsionThresholdBuffer;
        self->unk_250 = self->tuning->StrokeSpeed;
        if (self->unk_240 < self->tuning->KickSpeed) {
            float afterStroke = (self->unk_244 - self->tuning->StrokeSpeed) * self->unk_258 + self->tuning->StrokeSpeed;
            if (self->unk_240 < afterStroke) {
                float r = sqrtf(Rand__FloatInclusive(&lbl_80405F88));
                self->unk_248 =
                    (self->tuning->MaxPropulsionTime - self->tuning->MinPropulsionTime) * r + self->tuning->MinPropulsionTime;
                float left = expf(-self->unk_248 * self->mode->forwardDrag);
                float afterKick = (self->unk_244 - self->tuning->KickSpeed) * left + self->tuning->KickSpeed;
                if (self->unk_240 <= afterKick || self->unk_240 < RandRange(&lbl_80405F88, afterKick, afterStroke)) {
                    self->unk_250 = afterStroke;
                    self->unk_23C = PROPEL_KICK | PROPEL_STROKE;
                } else {
                    self->unk_23C = PROPEL_STROKE;
                }
            } else {
                self->unk_23C = PROPEL_STROKE;
            }
        } else {
            self->unk_23C = PROPEL_STROKE;
        }
        self->unk_250 += self->tuning->PropulsionThresholdBuffer;
    } else {
        self->unk_24C = 0.0f;
        self->unk_250 = self->unk_244 + self->tuning->PropulsionThresholdBuffer;
        float r = sqrtf(Rand__FloatInclusive(&lbl_80405F88));
        self->unk_248 =
            (self->tuning->MaxPropulsionTime - self->tuning->MinPropulsionTime) * r + self->tuning->MinPropulsionTime;
        if (self->unk_240 > self->tuning->KickSpeed) {
            float left = expf(-self->unk_248 * self->mode->forwardDrag);
            float afterGlide = self->unk_244 * left;
            if (self->unk_240 > afterGlide) {
                float afterKick = (self->unk_244 - self->tuning->KickSpeed) * left + self->tuning->KickSpeed;
                if (self->unk_240 >= afterKick || self->unk_240 > RandRange(&lbl_80405F88, afterGlide, afterKick)) {
                    self->unk_24C = afterGlide;
                    self->unk_23C = PROPEL_KICK;
                } else {
                    self->unk_23C = 0;
                }
            } else {
                self->unk_23C = 0;
            }
        } else {
            self->unk_23C = 0;
        }
        self->unk_24C -= self->tuning->PropulsionThresholdBuffer;
    }
    if (!self->unk_104) {
        if (self->unk_23C & PROPEL_KICK) CActor__SetAnimScriptVarInt((char*)self->avatar, "swimCommand", SWIM_KICK, 0);
        else if (self->unk_23C & PROPEL_STROKE) CActor__SetAnimScriptVarInt((char*)self->avatar, "swimCommand", SWIM_STROKE, 0);
        else CActor__SetAnimScriptVarInt((char*)self->avatar, "swimCommand", SWIM_GLIDE, 0);
    }
}
}

// Runs the item use of the animal forms and makes a splash each time unk_108 has run out.
void AvatarSwimSurface::AfterSteps()
{
    AvatarItemUse__AfterSteps(unk_F4, 1.0f);
    if (unk_108 > 0.0f) return;
    S32 pool;
    avatar->waterMaterial->Get(&pool);
    if (pool != -1) {
        Vec3f vel = avatar->vel;
        if (gSplashes->pools.At(pool)->ripples.Count() < MAX_RIPPLES) Water__SpawnSplash(gSplashes, 0, pool, &avatar->pos, &vel);
    }
    AvatarSwimSurface__ResetSplashTimer(this);
}

// Sets the time to the next splash, by the speed and with a random part.
extern "C" void AvatarSwimSurface__ResetSplashTimer(AvatarSwimSurface* self)
{
    float speed = self->avatar->vel.Length();
    AvatarSurfaceSwimTuning* t = self->tuning;
    float random;
    float time;
    if (speed > t->SpriteEmitSpeedThreshold) {
        float range = t->MoveSpriteEmitFreqRandomness;
        random = RandRange(&lbl_80405F88, -range, range);
        time = self->tuning->MoveSpriteEmitFrequency;
    } else {
        float range = t->StillSpriteEmitFreqRandomness;
        random = RandRange(&lbl_80405F88, -range, range);
        time = self->tuning->StillSpriteEmitFrequency;
    }
    self->unk_108 = time + random;
}
