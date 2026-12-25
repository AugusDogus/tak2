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

int Avatar__CanUseThwark(CAvatar* self);
void Avatar__ShowWeaponBone(CAvatar* self, int weapon, int show);
int Avatar__GetThwarkBone(CAvatar* self);

// Makes a function callable from the scripts; it gets the owner as its last argument. `unused` is always 0. Like the
// next one it is declared int and returns nothing.
int AvatarRegisterScriptFunction(CAvatar* self, void* function, const char* name, void* owner, int unused)
{
    ts_RegisterNative(function, name, (int)owner);
}

// The same for a method, called through a functor.
int AvatarRegisterScriptMethod(CAvatar* self, Functor* method, const char* name, int unused)
{
    ts_RegisterNative((void*)MemberFunctorCallback, name, (int)method);
}

// Script stack and variables of the avatar.
void AvatarPushInt(CAvatar* self, int value, int thread) { ts_PushInt(self->ts, thread, value); }
int AvatarPopInt(CAvatar* self, int thread) { return ts_PopInt(self->ts, thread); }
float AvatarPopFloat(CAvatar* self, int thread) { return ts_PopFloat(self->ts, thread); }

void CActor__SetAnimScriptVarInt(CActor* self, const char* name, int value, int thread) { ts_SetVarInt(self->ts, thread, name, value); }
void AvatarSetScriptVarFloat(CAvatar* self, const char* name, float value, int thread) { ts_SetVarFloat(self->ts, thread, name, value); }
int AvatarGetScriptVarInt(CAvatar* self, const char* name, int thread) { return ts_GetVarInt(self->ts, thread, name); }
float AvatarGetScriptVarFloat(CAvatar* self, const char* name, int thread) { return ScriptGetVariableFloat((char*)self->ts, thread, name); }

// Script (rate): speed of the animation of the calling thread.
void SetAnimationRate(CAvatar* self, int thread)
{
    float rate = ts_PopFloat(self->ts, thread);
    AnimPlayer__SetRate((char*)&self->ts->players[thread], rate);
}

// Script (weapon, show)
void ShowBoneWeapon(CAvatar* self, int thread)
{
    int show = 1;
    if (!ts_PopInt(self->ts, thread)) show = 0;
    Avatar__ShowWeaponBone(self, ts_PopInt(self->ts, thread), show);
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
int Avatar__CanUseThwark(CAvatar* self)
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

int Avatar__GetThwarkState(CAvatar* self)
{
    if (!Avatar__CanUseThwark(self) || !HasWeaponThread(self->ts)) return 0;
    return AvatarGetScriptVarInt(self, "thwarkState", TS_THREAD_ANIM2);
}

// State 0 also ends the charge.
void Avatar__SetThwarkState(CAvatar* self, int state)
{
    if (!Avatar__CanUseThwark(self) || !HasWeaponThread(self->ts)) return;
    if (!state) self->charge = 0.0f;
    CActor__SetAnimScriptVarInt(self, "thwarkState", state, TS_THREAD_ANIM2);
}

// Puts the bolas away and ends the sound that a script started.
void Avatar__ResetBolas(CAvatar* self)
{
    if (!Avatar__CanUseThwark(self) || !HasWeaponThread(self->ts)) return;
    CActor__SetAnimScriptVarInt(self, "bolaState", 0, TS_THREAD_ANIM2);
    CActor__SetAnimScriptVarInt(self, "bolaMode", 0, TS_THREAD_ANIM2);
    if (self->scriptSound) {
        AvatarStopLoopSfx(self, 0);
        self->scriptSound = 0;
    }
}

// Shows or hides the bone of a weapon. The thwark cannot be hidden while it is in use; only the spirit cat has claws.
void Avatar__ShowWeaponBone(CAvatar* self, int weapon, int show)
{
    int thwarkState = Avatar__GetThwarkState(self);
    int bone;
    switch (weapon) {
    case kShowThwark:
        if (!show && thwarkState) show = 1;
        bone = Avatar__GetThwarkBone(self);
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
        CActor__ShowBone((char*)self, bone, show);
        if (Avatar__CanUseThwark(self)) Bone__GetWorldMatrix(CActor__GetBoneById(self, bone));
    }
}

// Bone of the thwark, or of the Dreamshaker that takes its place from the Moon Juju Interlude on.
int Avatar__GetThwarkBone(CAvatar* self)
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
    CActor__ShowBone((char*)self, bone, ts_PopInt(self->ts, thread) != 0);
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
    FollowCamera__ResetTargetPoints((FollowCamera*)CameraList__Find(&self->camera->stack, kFollowCam));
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
