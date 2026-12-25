// The flea state of the roam mode: the avatar aims the Jibolba flea, throws it, steers it in the air and lets it bite its target.
#define OWNS_80162004
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/floater.h"
#include "game/level.h"
#include "game/script.h"
#include "game/sound.h"
#include "game/water.h"
#include "game/world.h"

// AvatarRoamFlea::step
enum FleaStep {
    FLEA_AIM = 0,
    FLEA_CANCEL = 1,            // until the animation of putting it away ends
    FLEA_THROW = 2,             // until the script of the flea sends FLEA_EVENT_THROWN
    FLEA_LAUNCH = 3,
    FLEA_LAUNCHED = 4,
    FLEA_FLY = 5,               // steered with the stick
    FLEA_HIT_TARGET = 6,
    FLEA_ON_TARGET = 7,
    FLEA_BITE = 8,
    FLEA_LET_GO = 9,
    FLEA_SPLAT = 10,
    FLEA_EXPLODED = 11,
    FLEA_FALL_OFF = 12,
    FLEA_ENDING = 13,
    FLEA_EXPLODE = 14,
    FLEA_EATEN = 15,
    FLEA_DONE = 16
};

// Event numbers of the flea (descriptive names).
enum FleaEvent {
    FLEA_EVENT_DONE = 0x00E,
    FLEA_EVENT_LAUNCHED = 0x0B2,    // to everyone, data: the flea
    FLEA_EVENT_THROWN = 0x0B3,
    FLEA_EVENT_HIT = 0x0B4,
    FLEA_EVENT_MISSED = 0x0B5,
    FLEA_EVENT_ON_TARGET = 0x0B6,   // to the target
    FLEA_EVENT_REFUSED = 0x0B7,     // the answer of a target that does not carry the flea
    FLEA_EVENT_BITE = 0x0B8,        // to the target
    FLEA_EVENT_LET_GO = 0x0B9,      // to the target
    FLEA_EVENT_TIME_UP = 0x0BA,     // to the target
    FLEA_EVENT_FALL = 0x0BB,        // to the flea
    FLEA_EVENT_SPLAT = 0x0BC,       // to the flea
    FLEA_EVENT_EATEN = 0x0BD
};

// Animations
enum {
    ANIM_AVATAR_FLEA_AIM = 0x5D00,
    ANIM_AVATAR_FLEA_THROW = 0x5E00,
    ANIM_AVATAR_FLEA_CANCEL = 0x5F00,
    ANIM_FLEA_AIM = 0x100,
    ANIM_FLEA_THROW = 0x200,
    ANIM_FLEA_CANCEL = 0x400
};

// Hint numbers
enum {
    HINT_NONE = 0,
    HINT_FLEA_AIM_A = 0x15,
    HINT_FLEA_AIM_B = 0x16,
    HINT_FLEA_FLY = 0x17,
    HINT_FLEA_BITE = 0x18,
    HINT_FLEA_BITE_OR_LET_GO = 0x19
};

const float kFleaSpeed = 5.0f;

// Where a line meets the surface of water.
struct WaterHit {
    Vec3f pos;
    Vec3f normal;
    GP(void) surface;
    F32 distance;
};

extern "C" {
extern const Vec3f lbl_803C63DC;        // (-0.35, 0.7, 0): the eye while aiming, in the space of the avatar
extern const Vec3f lbl_803C63E8;        // (-0.35, 0.7, 0.25): where the flea starts, in the space of the avatar
extern Vec3f lbl_803C63F4;              // (0.2, 0.2, 0.2): scale of the flea
extern Vec3f lbl_803D613C;              // (0, 0, 0)
extern Vec3f lbl_803D6148;              // (0, 1, 0)
extern F32 lbl_80405140;                // 5: seconds in which a flick of the stick fades out
extern char lbl_803E0370[];             // the display shake

void fn_80163C28(AvatarRoamFlea* self);
void fn_80163DAC(AvatarRoamFlea* self);
void fn_80164D54(AvatarRoamFlea* self);
void fn_80164F00(AvatarRoamFlea* self);
void fn_80165040(AvatarRoamFlea* self, F32* input, F32* value, F32* rate, F32* history);

const Vec3f* GeneralCamera_GetEye(GeneralCamera* camera) asm("fn_80217590");
const Vec3f* GeneralCamera_GetDir(GeneralCamera* camera) asm("fn_80217588");
const Vec3f* GeneralCamera_GetUp(GeneralCamera* camera) asm("fn_80217598");
void GeneralCamera_SetEye(GeneralCamera* camera, const Vec3f& eye) asm("fn_80217548");
int GeneralCamera_SetDir(GeneralCamera* camera, const Vec3f& dir) asm("fn_802174F8");
void GeneralCamera_SetUp(GeneralCamera* camera, const Vec3f& up) asm("fn_80217568");
void CSimple_TurnTo(CSimple* self, const Vec3f& point, float seconds, float delay) asm("fn_802062E4");
Vec3f CActor_GetBonePosition(CActor* self, int bone) asm("fn_8023BF5C");
char* ParticleEmitter_CreateMoving(const char* name, Vec3f* pos, Vec3f* vel, int, int, int, int, int, int) asm("ParticleEmitter_Create");
// The same function with other argument types, which fn_80163DAC needs.
void HintTable_Show(HintTable* hints, int hint, int lock, float seconds) asm("CGameMgr_ShowHint");
}

static inline CMover* Flea(AvatarRoamFlea* self) { return (CMover*)self->flea; }
static inline EventHandler* Receiver(CActor* actor) { return (CSimple*)actor; }
static inline void SendEvent(int id, CActor* sender, CActor* to)
{
    CEventDispatcher_Send((char*)&gEvents, EVENT_TO_ACTORS | id, 0, sender, Receiver(to));
}
// A macro, because an inline function gives other code in fn_80163C28.
#define ShowHint(hint, seconds) CGameMgr_ShowHint((char*)&gGame->hints, hint, seconds, 0)
// Takes back one showing of a hint.
static inline void Uncount(HintTable& table, int hint)
{
    if (table.hints[hint].count) table.hints[hint].count--;
}
static inline int Level() { return gWorld->setup->level; }
static inline GeneralCamera* AimCamera(CAvatar* avatar) { return (GeneralCamera*)CameraList_Find(&avatar->camera->stack, kGeneralCam); }
static inline int InGuise(AvatarInventory* inventory)
{
    int r = 1;
    if (inventory->guise == AVATAR_ITEM_NONE) r = 0;
    return r;
}
static inline void SetHandler(AvatarInputMap& map, int input, int phase, Functor* handler) { map.handlers[input][phase] = handler; }
static inline Vec3f ScaleBy(Vec3f& v, float s) { v.x *= s; v.y *= s; v.z *= s; return v; }
static inline void KillReticle(AvatarRoamFlea* self)
{
    if (self->reticle) {
        ParticleEmitter_Kill(self->reticle);
        self->reticle = 0;
    }
}
static inline void KillTrail(AvatarRoamFlea* self)
{
    if (self->effect) {
        ParticleEmitter_Kill(self->effect);
        self->effect = 0;
    }
}

// Starts to aim: the avatar turns to where the camera looks, the camera goes over its shoulder. This is AvatarRoamFlea::Begin; it is
// no member, because the vtable would then be emitted in this file.
extern "C" void fn_80162004(AvatarRoamFlea* self)
{
    self->step = FLEA_AIM;
    self->distance = 0.0f;
    self->lean = 0.0f;
    if (!self->flea) {
        fn_80163C28(self);
        return;
    }
    fn_8010F194(self->avatar, &self->inputs);
    SetHandler(self->inputs, 5, 0, 0);
    SetHandler(self->inputs, 5, 1, 0);
    fn_800557AC((char*)&gGame->hints);
    ShowHint(HINT_FLEA_AIM_A, 3.0f);
    self->hintTime = gTime.prevTime + 15.0f;
    self->hintShown = 0;
    self->hints = 0;
    float yaw = Atan2(-self->avatar->camera->rot.m[6], -self->avatar->camera->rot.m[8]);
    Vec3f& dir = self->unk_1B4;
    float s = sinf(yaw);
    float c = cosf(yaw);
    dir.Set(s, 0.0f, c);
    self->avatar->vel.Zero();
    self->avatar->angVel.Zero();
    CAvatar_StartAnimation(self->avatar, ANIM_AVATAR_FLEA_AIM, 0, 0, 0, 1);
    self->mode->yawMode = 4;
    self->avatar->yaw = yaw;
    self->avatar->rot.SetRotY(self->avatar->yaw);
    self->flea->pos = self->avatar->CActor::pos;
    fn_80205600(self->flea, 0.0f);
    fn_80205680(self->flea, yaw);
    fn_80205704(self->flea, 0.0f);
    self->flea->vel.Zero();
    Flea(self)->gravity = 0.0f;
    fn_8020679C(self->flea, &lbl_803C63F4);
    CActor_StartAnimation(self->flea, ANIM_FLEA_AIM, 0, 0, 0);
    SendEvent(EVENT_GO, self->avatar, self->flea);
    self->avatar->camera->SetMode(kGeneralCam);
    GeneralCamera* view = AimCamera(self->avatar);
    self->savedView = *GeneralCamera_GetUp(view);
    Mtx33 rot;
    rot.SetRotY(yaw);
    Vec3f eye = self->avatar->CActor::pos + lbl_803C63DC * rot;
    GeneralCamera_SetEye(view, eye - self->unk_1B4 * 0.625f);
    GeneralCamera_SetDir(view, self->unk_1B4);
    GeneralCamera_SetUp(view, lbl_803D6148);
    self->reticle = ParticleEmitter_CreateMoving("Reticle", &self->aimPoint, 0, 0, 0, 0, 0, 0, -1);
    self->aimPoint = *GeneralCamera_GetEye(view) + *GeneralCamera_GetDir(view) * 4.0f;
    self->unk_1C4 = yaw;
    self->unk_1C0 = 0.0f;
    self->aimYaw = yaw;
    self->aimPitch = 0.0f;
    self->shownPitch = 0.0f;
    self->shownYaw = yaw;
    self->roll = 0.0f;
    self->rollTarget = 0.0f;
    self->rollRate = Rad(5.0f);
    self->effect = 0;
    self->stickCursor = 0;
    memset(self->stickTimes, 0, sizeof(self->stickTimes));
    memset(self->stickX, 0, sizeof(self->stickX));
    memset(self->stickY, 0, sizeof(self->stickY));
    self->flickX.value = 0.0f;
    self->flickX.rate = 0.0f;
    self->flickY.value = 0.0f;
    self->flickY.rate = 0.0f;
}

// Gives the view back to the follow camera, unless a cutscene has it.
void AvatarRoamFlea::End()
{
    GeneralCamera_SetUp(AimCamera(avatar), savedView);
    if (avatar->camera->stack.CurrentId() == kGeneralCam && !gGame->cutscenePlayer->IsRunning())
        avatar->camera->SetMode(kFollowCam);
    fn_8003C2D8((char*)gGame->cutscenePlayer);
    SendEvent(EVENT_STOP, avatar, flea);
    ShowHint(HINT_NONE, 0.0f);
    DisplayShake__Reset(lbl_803E0370);
    KillReticle(this);
    KillTrail(this);
}

// Runs the steps. In the Flea Flyer game the flea sits in the hand of the chosen character, whose size is changed by AvatarState_v12.
void AvatarRoamFlea::Think()
{
    fn_80164D54(this);
    if (Level() == LEVEL_D_FLEA && lbl_8040641C[0] == -1.0f) fn_80163C28(this);
    if (step <= FLEA_THROW) {
        ts_Actor* ts = flea->ts;
        if (ts->scriptFlags & 2) ts->players[0].frame = avatar->ts->players[0].frame;
        flea->pos = avatar->CActor::pos;
        if (Level() == LEVEL_D_FLEA) {
            Vec3f offset;
            offset.Zero();
            Vec3f side = avatar->rot.Row(0);
            switch (gGame->characters[0]) {
            case 3:
                offset = side * -0.03f;
                SetY(offset, -0.01f);
                break;
            case 2:
                offset = side * -0.01f;
                SetY(offset, -0.03f);
                break;
            case 4:
                ScaleBy(offset, 0.0f);
                SetY(offset, -0.01f);
                break;
            case 5:
                offset = side * 0.01f;
                SetY(offset, -0.01f);
                break;
            case 6:
                ScaleBy(offset, 0.0f);
                SetY(offset, -0.01f);
                break;
            case 7:
                offset = side * -0.11f;
                SetY(offset, 0.04f);
                break;
            case 8:
                {
                    Vec3f none;
                    none.Zero();
                    offset = none;
                }
                SetY(offset, 0.015f);
                break;
            }
            flea->pos += offset;
        }
        fn_80205680(flea, avatar->yaw);
    }
    switch (step) {
    case FLEA_AIM:
        // Two hints take turns. Repeating the first one does not count against its limit.
        if (gTime.prevTime > hintTime) {
            if (hintShown) {
                ShowHint(HINT_FLEA_AIM_B, 3.0f);
            } else {
                Uncount(gGame->hints, HINT_FLEA_AIM_A);
                ShowHint(HINT_FLEA_AIM_A, 3.0f);
                const char* lines[2] = { "JIB_840", "JIB_850" };
                if (++hints <= 4) fn_8003371C(&gVoiceOver, lines[hints & 1], 2);
            }
            hintShown = hintShown == 1 ? 0 : 1;
            hintTime = gTime.prevTime + 10.0f;
        }
        break;
    case FLEA_LAUNCH: {
        step = FLEA_LAUNCHED;
        Mtx33 rot;
        rot.SetRotY(aimYaw);
        flea->pos = avatar->CActor::pos + lbl_803C63E8 * rot;
        Vec3f v = *GeneralCamera_GetDir(AimCamera(avatar));
        v.Normalize();
        direction = v;
        v *= kFleaSpeed;
        flea->vel = v;
        CSimple_TurnTo(Flea(this), flea->pos + direction, 0.1f, 0.0f);
        fn_801CA8D4(&gEvents, EVENT_TO_ACTORS | FLEA_EVENT_LAUNCHED, flea, 0);
        break;
    }
    case FLEA_LAUNCHED:
        if (gTime.prevTime > timer) {
            step = FLEA_FLY;
            distance = 0.0f;
            fn_802F3A24(lbl_803E0370, 2, 9999.0f, 1.0f);
        }
        break;
    case FLEA_HIT_TARGET:
        accepted = 1;       // FLEA_EVENT_REFUSED clears it
        SendEvent(FLEA_EVENT_ON_TARGET, flea, target);
        if (accepted) {
            step = FLEA_ON_TARGET;
            timer = gTime.prevTime + 3.0f;
            if (Level() == LEVEL_D_FLEA) {
                fn_80163DAC(this);
            } else if (target->ts->scriptFlags & 0x1000000) {
                ShowHint(HINT_FLEA_BITE_OR_LET_GO, 0.0f);
                SetHandler(inputs, 5, 0, &on_130);
            } else {
                ShowHint(HINT_FLEA_BITE, 0.0f);
            }
            fn_80206B40(flea, &lbl_803D613C, 0.25f, 0.0f, 0);
        } else {
            step = FLEA_FALL_OFF;
        }
        break;
    case FLEA_ON_TARGET:
        if (gTime.prevTime > timer) {
            SendEvent(FLEA_EVENT_TIME_UP, flea, target);
            fn_80206B40(flea, &lbl_803C63F4, 0.25f, 0.0f, 0);
            step = FLEA_FALL_OFF;
        }
        break;
    case FLEA_BITE:
    case FLEA_LET_GO:
        if (gTime.prevTime > timer) {
            fn_80206B40(flea, &lbl_803C63F4, 0.25f, 0.0f, 0);
            step = FLEA_DONE;
            SendEvent(FLEA_EVENT_DONE, avatar, flea);
            fn_80130734(mode);
        }
        break;
    case FLEA_FALL_OFF:
        step = FLEA_ENDING;
        timer = gTime.prevTime + 0.5f;
        flea->vel = direction * -0.5f;
        flea->vel.y = 0.5f;
        SendEvent(FLEA_EVENT_FALL, avatar, flea);
        break;
    case FLEA_SPLAT:
    case FLEA_EXPLODED:
    case FLEA_ENDING:
    case FLEA_EATEN:
        if (gTime.prevTime > timer) {
            step = FLEA_DONE;
            SendEvent(FLEA_EVENT_DONE, avatar, flea);
            fn_80130734(mode);
        }
        break;
    case FLEA_EXPLODE:
        if (gTime.prevTime > timer) {
            fn_80164F00(this);
            step = FLEA_ENDING;
            timer = gTime.prevTime + 0.25f;
        }
        break;
    case FLEA_CANCEL:
        if ((S16)ts_GetCurrentScript((char*)avatar->ts, TS_THREAD_ANIM) != ANIM_AVATAR_FLEA_CANCEL) {
            step = FLEA_DONE;
            fn_80130734(mode);
        }
        break;
    }
}

// Keeps the flea on its target, ends the flight in water and places the camera behind the flying flea.
void AvatarRoamFlea::AfterSteps()
{
    if (step == FLEA_AIM && LenSq(avatar->vel) > 0.1f * 0.1f) fn_80163C28(this);
    if (step == FLEA_ON_TARGET) flea->pos = target->pos + grip * target->rot;
    if (step == FLEA_FLY) {
        Segment line;
        WaterHit hit;
        line.a = flea->pos;
        line.b = flea->pos;
        AddY(line.a, 5.0f);
        if ((fn_802DD678(gWater, &line, &hit, 0) || fn_802FC184(gSplashes, &line, &hit, 0) != -1) && hit.pos.y > flea->pos.y) {
            ParticleEffect_Spawn("SplashSm", &hit.pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            Sfx_Play3D("water_exit", flea, 0.5f, 0.0f, 0);
            step = FLEA_ENDING;
            timer = gTime.prevTime + 0.5f;
            flea->vel *= 0.25f;
        }
    }
    if (avatar->camera->stack.CurrentId() == kGeneralCam) {
        switch (step) {
        case FLEA_FLY:
        case FLEA_HIT_TARGET:
        case FLEA_ON_TARGET:
        case FLEA_BITE:
        case FLEA_LET_GO:
        case FLEA_EXPLODED: {
            KillReticle(this);
            if (distance == 0.0f) distance = (avatar->camera->pos - flea->pos).Length();
            switch (step) {
            case FLEA_FLY:
                distance -= gTime.dt;
                if (distance < 0.75f) distance = 0.75f;
                break;
            case FLEA_BITE:
            case FLEA_LET_GO:
                distance += gTime.dt * 20.0f;
                if (distance > 4.0f) distance = 4.0f;
                break;
            case FLEA_HIT_TARGET:
            case FLEA_ON_TARGET:
                distance += gTime.dt * 20.0f;
                if (distance > 2.0f) distance = 2.0f;
                break;
            case FLEA_EXPLODED:
                distance += gTime.dt * 20.0f;
                if (distance > 3.0f) distance = 3.0f;
                break;
            }
            GeneralCamera* view = AimCamera(avatar);
            GeneralCamera_SetEye(view, flea->pos - direction * distance);
            float turn = rollRate * gTime.dt;
            if (roll < rollTarget) {
                roll += turn;
                if (roll > rollTarget) roll = rollTarget;
            } else if (roll > rollTarget) {
                roll -= turn;
                if (roll < rollTarget) roll = rollTarget;
            }
            Mat33 rot;
            rot.SetRotY(Yaw(direction));
            rot.RotateZ(roll);
            GeneralCamera_SetUp(view, lbl_803D6148 * rot);
            break;
        }
        }
    }
    if (avatar->camera->stack.CurrentId() == kGeneralCam) {
        GeneralCamera* view = AimCamera(avatar);
        aimPoint = *GeneralCamera_GetEye(view) + *GeneralCamera_GetDir(view) * 4.0f;
    }
}

// Input: puts the flea away without throwing it. Also called when the avatar cannot go on aiming.
extern "C" void fn_80163C28(AvatarRoamFlea* self)
{
    if (self->step != FLEA_AIM) return;
    self->step = FLEA_CANCEL;
    if (!InGuise(self->avatar->inventory)) {
        CAvatar_StartAnimation(self->avatar, ANIM_AVATAR_FLEA_CANCEL, 0, 0, 0, 1);
        CActor_StartAnimation(self->flea, ANIM_FLEA_CANCEL, 0, 0, 0);
    }
    ShowHint(HINT_NONE, 0.0f);
    KillReticle(self);
    self->avatar->camera->SetMode(kFollowCam);
    fn_800FC350(&gWorld->followCameras[self->avatar->playerIndex]);
}

// Input: throws the flea, or lets it bite the target it sits on.
extern "C" void fn_80163DAC(AvatarRoamFlea* self)
{
    if (self->step == FLEA_AIM) {
        self->step = FLEA_THROW;
        self->timer = gTime.prevTime + 0.5f;
        CAvatar_StartAnimation(self->avatar, ANIM_AVATAR_FLEA_THROW, 0, 0, 0, 1);
        CActor_StartAnimation(self->flea, ANIM_FLEA_THROW, 0, 0, 0);
        HintTable_Show(&gGame->hints, HINT_NONE, 0, 0.0f);
        HintTable_Show(&gGame->hints, HINT_FLEA_FLY, 0, 3.0f);
    }
    if (self->step == FLEA_ON_TARGET) {
        SendEvent(FLEA_EVENT_BITE, self->flea, self->target);
        Sfx_Play3DAtPos("flea_bite", &self->flea->pos, 0);
        self->step = FLEA_BITE;
        self->timer = gTime.prevTime + 1.0f;
        ShowHint(HINT_NONE, 0.0f);
    }
}

// Input: lets go of the target without a bite.
extern "C" void fn_80163EFC(AvatarRoamFlea* self)
{
    if (self->step != FLEA_ON_TARGET) return;
    SendEvent(FLEA_EVENT_LET_GO, self->flea, self->target);
    self->step = FLEA_LET_GO;
    self->timer = gTime.prevTime + 2.0f;
    ShowHint(HINT_NONE, 0.0f);
}

// Turns the shown angle to the wanted one by step; it is never more than 5 degrees behind. d is a local that both uses share.
#define FOLLOW_ANGLE(d, shown, wanted, step)                                    \
    {                                                                           \
        d = WrapPi(shown - wanted);                                             \
        if (d > 0.0f) {                                                         \
            shown = WrapPi(shown + step);                                       \
            d = WrapPi(shown - wanted);                                         \
            if (d < 0.0f) shown = wanted;                                       \
            else if (d > Rad(5.0f)) shown = WrapPi(wanted + Rad(5.0f));         \
        } else if (d < 0.0f) {                                                  \
            shown = WrapPi(shown - step);                                       \
            d = WrapPi(shown - wanted);                                         \
            if (d > 0.0f) shown = wanted;                                       \
            else if (d < -Rad(5.0f)) shown = WrapPi(wanted - Rad(5.0f));        \
        }                                                                       \
    }

// Input: the stick aims, and steers the flying flea more slowly. The angles are limited to 60 degrees up and down.
extern "C" void fn_80163F9C(AvatarRoamFlea* self, float x, float y)
{
    self->rollTarget = 0.0f;
    if (self->step == FLEA_FLY) {
        self->rollTarget = -x * Rad(10.0f);
        self->stickTimes[self->stickCursor] = gTime.prevTime;
        self->stickX[self->stickCursor] = x;
        self->stickY[self->stickCursor] = y;
        self->stickCursor++;
        if (self->stickCursor > 63) self->stickCursor = 0;
        float lean = (x + 1.0f) * 0.5f;
        float step = gTime.dt * 4.0f;
        if (lean < self->lean) {
            self->lean -= step;
            self->lean = Max(self->lean, lean);
        } else if (lean > self->lean) {
            self->lean += step;
            self->lean = Min(self->lean, lean);
        }
        fn_8023BDC4(self->flea, 1, self->lean);
        fn_80165040(self, &x, &self->flickX.value, &self->flickX.rate, self->stickX);
        fn_80165040(self, &y, &self->flickY.value, &self->flickY.rate, self->stickY);
    }
    if (Avatar__AreInputAxesNearZero(x, y)) return;
    if (self->step != FLEA_AIM && self->step != FLEA_FLY) return;
    float speed;
    if (self->step == FLEA_FLY) speed = Rad(10.0f);
    else speed = Rad(120.0f);
    self->aimYaw += speed * -x * gTime.dt;
    self->aimPitch += speed * -y * gTime.dt;
    self->aimPitch = Max(self->aimPitch, Rad(-60.0f));
    self->aimPitch = Min(self->aimPitch, Rad(60.0f));
    Vec3f dir;
    if (self->step != FLEA_FLY) {
        self->shownYaw = self->aimYaw;
        self->shownPitch = self->aimPitch;
    } else {
        float step = Rad(2.0f) * gTime.dt;
        float d;
        FOLLOW_ANGLE(d, self->shownYaw, self->aimYaw, step);
        FOLLOW_ANGLE(d, self->shownPitch, self->aimPitch, step);
    }
    dir.Set(sinf(self->shownYaw), sinf(self->shownPitch), cosf(self->shownYaw));
    GeneralCamera* view = AimCamera(self->avatar);
    GeneralCamera_SetDir(view, dir);
    if (self->step == FLEA_AIM) {
        self->mode->yawMode = 4;
        self->avatar->yaw = self->aimYaw;
        self->avatar->rot.SetRotY(self->avatar->yaw);
        Mtx33 rot;
        rot.SetRotY(self->aimYaw);
        Vec3f shoulder = self->avatar->CActor::pos + lbl_803C63DC * rot;
        GeneralCamera_SetEye(view, shoulder - dir * 0.625f);
    }
    if (self->step == FLEA_FLY) {
        dir.Set(sinf(self->aimYaw), sinf(self->aimPitch), cosf(self->aimYaw));
        dir.Normalize();
        self->direction = dir;
        dir *= kFleaSpeed;
        self->flea->vel = dir;
        CSimple_TurnTo(Flea(self), self->flea->pos + self->direction, 0.1f, 0.0f);
    }
}

// At power level 8 a flea that was not thrown yet catches fire while the button is held. That costs 400 juju, and the flea explodes
// where it hits.
extern "C" void fn_80164D54(AvatarRoamFlea* self)
{
    if (self->avatar->powerLevel < 8) return;
    if (self->effect) self->anchor = CActor_GetBonePosition(self->flea, self->bone);
    if (self->step > FLEA_CANCEL || self->effect) return;
    if (!fn_8010F1DC((char*)self->avatar)) return;
    float cost = 400.0f;
    if (fn_80182684(self->avatar->inventory, AVATAR_ITEM_JUJU) < cost) return;
    fn_8011B0F8(self->avatar->inventory, 0, cost);
    self->anchor = CActor_GetBonePosition(self->flea, self->bone);
    ParticleEffect_Spawn("JujuFleaIgnite", &self->anchor, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    self->effect = ParticleEmitter_CreateMoving("JujuFleaTrail", &self->anchor, &self->flea->vel, 0, 0, 0, 0, 0, -1);
    Sfx_Play3D("thwark_xpld", self->flea, 0.5f, 20.0f, 0);
}

// The burning flea explodes: a blast with a radius of 3.
extern "C" void fn_80164F00(AvatarRoamFlea* self)
{
    KillTrail(self);
    SendEvent(EVENT_STOP, self->avatar, self->flea);
    ParticleEffect_Spawn("JujuFleaHit", &self->anchor, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    Sfx_Play3D("thwark_xpld", self->flea, 0.75f, 0.0f, 0);
    BlastEvent blast;
    blast.kind = 0;
    blast.pos = self->flea->pos;
    blast.innerRadius = 1.0f;
    blast.radius = 3.0f;
    blast.power = 1.0f;
    blast.knockUp = 0;
    fn_801CA8D4(&gEvents, EVENT_TO_AVATARS | EVENT_TO_ACTORS | EVENT_TO_LEVEL | EVENT_BLAST, &blast, self->flea);
}

// A short flick of the stick goes on after the release. The strongest value of the last half second with the sign of the newest
// one replaces the input and fades to zero in lbl_80405140 seconds. Moving the stick again ends it.
extern "C" void fn_80165040(AvatarRoamFlea* self, F32* input, F32* value, F32* rate, F32* history)
{
    if (Abs(*input) >= 0.0001f) {
        *value = 0.0f;
        return;
    }
    if (*value == 0.0f) {
        float now = gTime.prevTime;
        int i = self->stickCursor - 1;
        do {
            i--;
            if (i < 0) i = 63;
            float v = history[i];
            if (Abs(v) >= 0.0001f) {
                if (*value != 0.0f) {
                    if (v * *value < 0.0f) i = self->stickCursor;
                    else if (Abs(v) > Abs(*value)) *value = v;
                } else {
                    *value = v;
                }
            }
        } while (i != self->stickCursor && now - self->stickTimes[i] < 0.5f);
        *rate = -*value / lbl_80405140;
    }
    *input = *value;
    if (*value != 0.0f) {
        *value += *rate * gTime.dt;
        if (*value * *rate >= 0.0f) {
            *value = 0.0f;
            memset(history, 0, sizeof(self->stickX));
        }
    }
}

// Events from the script of the flea and from what it hits.
void AvatarRoamFlea::HandleEvent(int id, void* data, CActor* sender)
{
    switch ((unsigned)(U16)id) {
    case FLEA_EVENT_THROWN:
        step = FLEA_LAUNCH;
        break;
    case FLEA_EVENT_MISSED:
        step = FLEA_ENDING;
        timer = gTime.prevTime + 0.5f;
        flea->vel *= 0.25f;
        SendEvent(FLEA_EVENT_FALL, avatar, flea);
        if (effect) {
            timer = gTime.prevTime + 0.25f;
            step = FLEA_EXPLODE;
        }
        break;
    case FLEA_EVENT_HIT:
        flea->vel.Zero();
        rollRate = Rad(20.0f);
        ShowHint(HINT_NONE, 0.0f);
        DisplayShake__Reset(lbl_803E0370);
        if (effect) {
            fn_80164F00(this);
            timer = gTime.prevTime + 1.0f;
            step = FLEA_EXPLODED;
        } else {
            target = (CActor*)ts_GetVarInt(flea->ts, TS_THREAD_AI, "pBiteTarget");
            if (target) {
                step = FLEA_HIT_TARGET;
                DisplayShake__Reset(lbl_803E0370);
                Mtx33 toLocal = target->rot;
                toLocal.Invert();
                Vec3f offset = flea->pos - target->pos;
                grip = offset * toLocal;
            } else {
                step = FLEA_SPLAT;
                timer = gTime.prevTime + 1.0f;
                flea->vel.Zero();
                SendEvent(FLEA_EVENT_SPLAT, avatar, flea);
                fn_8020B4F8(flea);
                float x = ScriptGetVariableFloat((char*)flea->ts, TS_THREAD_AI, "fSplatXAngle");
                float y = ScriptGetVariableFloat((char*)flea->ts, TS_THREAD_AI, "fSplatYAngle");
                fn_802057D4(flea, x, 0.0f, 0.0f);
                fn_80205B5C(flea, y, 0.0f, 0.0f);
            }
        }
        break;
    case FLEA_EVENT_REFUSED:
        accepted = 0;
        break;
    case FLEA_EVENT_EATEN:
        step = FLEA_EATEN;
        flea->vel.Zero();
        SendEvent(EVENT_STOP, avatar, flea);
        DisplayShake__Reset(lbl_803E0370);
        timer = gTime.prevTime + 1.0f;
        break;
    }
}

// Scales the model of the character that is chosen in the Flea Flyer game.
void AvatarRoamFlea::AvatarState_v12()
{
    if (Level() != LEVEL_D_FLEA) return;
    switch (gGame->characters[0]) {
    case 3:
        avatar->ts->mtx.PreScale(0.8f);
        break;
    case 2:
        avatar->ts->mtx.PreScale(1.2f);
        break;
    case 4:
        avatar->ts->mtx.PreScale(1.1f);
        break;
    case 5:
        avatar->ts->mtx.PreScale(1.1f);
        break;
    case 6:
        avatar->ts->mtx.PreScale(1.1f);
        break;
    case 7:
        avatar->ts->mtx.PreScale(0.6f);
        break;
    case 8:
        avatar->ts->mtx.PreScale(0.8f);
        break;
    }
}
