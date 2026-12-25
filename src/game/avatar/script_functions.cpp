// Functions and variables of the avatar's scripts: registration, access, and the functions that move it, the camera target
// and the weapons on its bones.
#define OWNS_801133F0
#include "game/functions.h"
#include "game/avatar.h"
#include "game/camera.h"
#include "game/level.h"
#include "game/script.h"
#include "game/world.h"

// Things that a script shows and hides with ShowBoneWeapon, weapon types.
enum {
    kShowThwark = 3,
    kShowBolas = 0x24,
    kShowClaws = 0x54
};
enum { kNoBone = 0xFF };
enum { kSpiritCat = 1 };             // CGameMgr::guise

extern "C" {
extern S32 lbl_80404E08;                // set by a script: no Dreamshaker in the last level

int fn_80115264(CAvatar* self);
void fn_80115440(CAvatar* self, int weapon, int show);
int fn_8011551C(CAvatar* self);

// Makes a function callable from the scripts. Declared with a result that it does not set, like the next one.
int AvatarRegisterScriptFunction(CAvatar* self, void* function, const char* name, int arg)
{
    ts_RegisterNative(function, name, arg);
}

// The same for a method, called through a functor.
int AvatarRegisterScriptMethod(CAvatar* self, void* functor, const char* name)
{
    ts_RegisterNative((void*)MemberFunctorCallback, name, (int)functor);
}

// Script stack and variables of the avatar.
void fn_8011507C(CAvatar* self, int value, int thread) { ts_PushInt(self->ts, thread, value); }
int fn_801150AC(CAvatar* self, int thread) { return ts_PopInt(self->ts, thread); }
float fn_801150D0(CAvatar* self, int thread) { return ts_PopFloat(self->ts, thread); }

void CActor_SetAnimScriptVarInt(CActor* self, const char* name, int value, int thread) { ts_SetVarInt(self->ts, thread, name, value); }
void AvatarSetScriptVarFloat(CAvatar* self, const char* name, float value, int thread) { ts_SetVarFloat(self->ts, thread, name, value); }
int AvatarGetScriptVarInt(CAvatar* self, const char* name, int thread) { return ts_GetVarInt(self->ts, thread, name); }
float fn_8011518C(CAvatar* self, const char* name, int thread) { return ScriptGetVariableFloat((char*)self->ts, thread, name); }

// Script (rate): speed of the animation of the calling thread.
void SetAnimationRate(CAvatar* self, int thread)
{
    float rate = ts_PopFloat(self->ts, thread);
    fn_802B01AC((char*)&self->ts->players[thread], rate);
}

// Script (weapon, show)
void ShowBoneWeapon(CAvatar* self, int thread)
{
    int show = 1;
    if (!ts_PopInt(self->ts, thread)) show = 0;
    fn_80115440(self, ts_PopInt(self->ts, thread), show);
}
}

static inline bool IsGuised(U32 guise)
{
    bool guised = true;
    if (!guise) guised = false;
    return guised;
}
// The thread with the variables of the weapons.
static inline bool HasWeaponThread(ts_Actor* ts)
{
    bool has = true;
    if (!ts->threads[TS_THREAD_ANIM2]) has = false;
    return has;
}

extern "C" {
// Whether the avatar has a body that can use the thwark: its own, or that of Lok, Jibolba or the Dead Juju.
int fn_80115264(CAvatar* self)
{
    U32 guise = self->inventory->guise;
    int can = 0;
    if (IsGuised(guise)) {
        switch (guise) {
        case AVATAR_ITEM_LOK:
        case AVATAR_ITEM_JIBOLBA:
        case AVATAR_ITEM_DEAD_JUJU:
            can = 1;
        }
    } else
        can = 1;
    return can;
}

int fn_801152A8(CAvatar* self)
{
    if (!fn_80115264(self) || !HasWeaponThread(self->ts)) return 0;
    return AvatarGetScriptVarInt(self, "thwarkState", TS_THREAD_ANIM2);
}

// State 0 also ends the charge.
void fn_80115318(CAvatar* self, int state)
{
    if (!fn_80115264(self) || !HasWeaponThread(self->ts)) return;
    if (!state) self->charge = 0.0f;
    CActor_SetAnimScriptVarInt(self, "thwarkState", state, TS_THREAD_ANIM2);
}

// Puts the bolas away and ends the sound that a script started.
void fn_8011539C(CAvatar* self)
{
    if (!fn_80115264(self) || !HasWeaponThread(self->ts)) return;
    CActor_SetAnimScriptVarInt(self, "bolaState", 0, TS_THREAD_ANIM2);
    CActor_SetAnimScriptVarInt(self, "bolaMode", 0, TS_THREAD_ANIM2);
    if (self->scriptSound) {
        AvatarStopLoopSfx(self, 0);
        self->scriptSound = 0;
    }
}

// Shows or hides the bone of a weapon. The thwark cannot be hidden while it is in use; only the spirit cat has claws.
void fn_80115440(CAvatar* self, int weapon, int show)
{
    int thwarkState = fn_801152A8(self);
    int bone;
    switch (weapon) {
    case kShowThwark:
        if (!show && thwarkState) show = 1;
        bone = fn_8011551C(self);
        break;
    case kShowBolas:
        bone = self->bolasBone;
        break;
    case kShowClaws:
        bone = gGame->guise == kSpiritCat ? (int)self->clawsBone : kNoBone;
        break;
    default:
        bone = kNoBone;
        break;
    }
    if (bone != kNoBone) {
        fn_8023BD50((char*)self, bone, show);
        if (fn_80115264(self)) fn_802AE24C(fn_8023B9D0(self, bone));
    }
}

// Bone of the thwark, or of the Dreamshaker that takes its place from the Moon Juju Interlude on.
int fn_8011551C(CAvatar* self)
{
    switch (gWorld->setup->level) {
    case LEVEL_ST2MJINT:
    case LEVEL_ANMLTMPL:
    case LEVEL_ST2RAA:
    case LEVEL_ST2RWA:
    case LEVEL_ST2RAB:
    case LEVEL_ST2RWB:
    case LEVEL_ST2RWC:
    case LEVEL_ANMLPZZL:
    case LEVEL_ST2RR3:
    case LEVEL_DRMFORT:
    case LEVEL_HOLOJON:
        return self->dreamshakerBone;
    case LEVEL_FINAL:
        if (!lbl_80404E08) return self->dreamshakerBone;
    }
    return self->thwarkBone;
}

// Script (show)
void ShowSnowboard(CAvatar* self, int thread)
{
    int bone = self->snowboardBone;
    fn_8023BD50((char*)self, bone, ts_PopInt(self->ts, thread) != 0);
}

// Script (x, y, z): moves the avatar by a vector in its own space. The follow camera moves with it at once.
void OffsetActor(CAvatar* self, int thread)
{
    Vec3f offset;
    Vec3f* v = &offset;
    v->z = ts_PopFloat(self->ts, thread);
    v->y = ts_PopFloat(self->ts, thread);
    v->x = ts_PopFloat(self->ts, thread);
    self->pos += *v * self->rot;
    fn_800FE9B0(CameraList_Find(&self->camera->stack, kFollowCam));
    self->Actor_v17();
}

static inline void PopVector(CAvatar* self, int thread, Vec3f& v)
{
    v.z = ts_PopFloat(self->ts, thread);
    v.y = ts_PopFloat(self->ts, thread);
    v.x = ts_PopFloat(self->ts, thread);
}

// Script (x, y, z): the point for the camera, given in the space of the avatar.
void SetCamTarget(CAvatar* self, int thread)
{
    PopVector(self, thread, self->camTarget);
    self->camTarget = self->camTarget * self->rot;
    self->camTarget += self->pos;
}

void ClearTripTriggerFlag(CAvatar* self) { self->tripFlags &= ~1; }
}
