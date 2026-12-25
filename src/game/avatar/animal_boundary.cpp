// AvatarItemUse, shared by the animal forms: the totems that change the avatar into an animal, and the path around the area
// in which it may stay one.
#define OWNS_80154C30
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/devices.h"
#include "game/engine.h"
#include "game/entity.h"
#include "game/events.h"
#include "game/level.h"
#include "game/path.h"
#include "game/script.h"
#include "game/world.h"
#include "math/geom.h"

enum {
    kInputUse = 5,                  // AvatarInputMap::handlers
    kHintTotem = 17
};

extern "C" {
PathManager* Paths() asm("GetPathMgr");
BezierPath* FindPath(PathManager* paths, const char* name, int groupMask) asm("PathManager__FindPath");
int SpawnEffect(const char* name, const Vec3f* pos, const Vec3f* dir, int, int, float, float, int, float, float, int, int, int, int)
    asm("ParticleEffect_Spawn");

int fn_80154CB8(AvatarItemUse* self);
int fn_801550A4(CAvatar* avatar);
void fn_801553CC(AvatarItemUse* self);
}

AvatarItemUse::AvatarItemUse(CAvatar* avatar, AvatarInputMap* inputs)
{
    this->inputs = inputs;
    this->avatar = avatar;
    item = 0;
}

static inline BezierPath* Boundary(AvatarItemUse* self) { return (BezierPath*)self->item; }
static inline void Swap(F32& a, F32& b) { float t = b; b = a; a = t; }
static inline void ShowMast(const Vec3f& pos, const Vec3f& dir)
{
    SpawnEffect("WarpMast", &pos, &dir, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
}

extern "C" {
// Takes the path of this name as the boundary, if the avatar is inside it.
int fn_80154C48(AvatarItemUse* self, const char* name)
{
    self->item = 0;
    BezierPath* path = FindPath(Paths(), name, -1);
    self->item = path;
    if (path) {
        if (fn_80154CB8(self)) return 1;
        self->item = 0;
    }
    return 0;
}

// Whether the avatar is on the inner side of the boundary, also if there is none. Shows masts at the nearest point of the
// boundary and 2 units before and behind it.
int fn_80154CB8(AvatarItemUse* self)
{
    int inside = 1;
    if (self->item) {
        fn_8026BB30(self->item, 0);
        float near = Boundary(self)->GetNearestDistance(self->avatar->CActor::pos);
        Vec3f at = Boundary(self)->EvaluateAtDistance(near);
        Vec3f toNear = at - self->avatar->CActor::pos;
        Vec3f ahead = Boundary(self)->EvaluateAtDistance(near + 2.0f);
        Vec3f toAhead = ahead - self->avatar->CActor::pos;
        // The effect takes the tangents with x and z exchanged.
        Vec3f dir = Boundary(self)->GetTangentAtDistance(near);
        Swap(dir.z, dir.x);
        ShowMast(at, dir);
        Vec3f dirAhead = Boundary(self)->GetTangentAtDistance(near + 2.0f);
        Swap(dirAhead.z, dirAhead.x);
        ShowMast(ahead, dirAhead);
        Vec3f behind = Boundary(self)->EvaluateAtDistance(near - 2.0f);
        Vec3f dirBehind = Boundary(self)->GetTangentAtDistance(near - 2.0f);
        Swap(dirBehind.z, dirBehind.x);
        ShowMast(behind, dirBehind);
        Boundary(self)->DebugDrawCurve(0.25f);
        fn_801BDB48(&at, 6, 0.2f);
        fn_801BDB48(&ahead, 6, 0.2f);
        fn_801BDB48(&behind, 6, 0.2f);
        return Cross(toNear, toAhead).y <= 0.0f;
    }
    return inside;
}

void fn_80155080(AvatarItemUse* self, const char* name) { fn_80154C48(self, name); }

void fn_801550A0(AvatarItemUse* self) {}

// Whether the avatar can change its form now.
int fn_801550A4(CAvatar* avatar)
{
    int can = 0;
    if (avatar->mode != AVATAR_MODE_INTERACT && avatar->ts->threads[TS_THREAD_ANIM]->label != 0x200 && avatar->healthState <= 2)
        can = avatar->stunTime <= 0.0f;
    return can;
}

static inline int Level() { return gWorld->setup->level; }
static inline bool HasJuju(CAvatar* avatar, float amount) { return fn_80182684(avatar->inventory, AVATAR_ITEM_JUJU) >= amount; }
static inline int WearsGuise(AvatarInventory* inventory) { return inventory->guise != 0; }
static inline void EndGuise(CAvatar* avatar, int guise) { fn_8011BC54(avatar->inventory, guise, 0, 1.0f); }

// Every frame. The button changes the avatar into the animal of the totem that it stands at, or changes it back, which is not
// possible in the dinky games. The form also ends outside the boundary, on sliding ice (except for the bear) and without juju,
// of which it costs jujuAnimalGuiseCost * costScale per second. A squirrel that changes back loses its updraft.
void fn_801550F8(AvatarItemUse* self, float costScale)
{
    int wasUsed = self->avatar->unk_228;
    self->avatar->unk_228 = 0;
    int used = 0;
    fn_801553CC(self);
    if (!fn_801550A4(self->avatar)) return;
    int oldGuise = self->avatar->inventory->guise;
    if (!wasUsed && self->active && fn_80119C38((char*)(AvatarInput*)self->avatar->input, kInputUse)) {
        used = 1;
        fn_80086FA8(self->avatar->unk_64DC, (char*)(CAvatar*)self->avatar);
        fn_8011B9B8(self->avatar->inventory, ((CDevice*)(CActor*)self->avatar->unk_64DC)->id, 0, 1.0f);
    }
    int guise = self->avatar->inventory->guise;
    if (WearsGuise(self->avatar->inventory)) {
        if (!wasUsed && !used && fn_80119C38((char*)(AvatarInput*)self->avatar->input, kInputUse)
            && !(gLevels[Level()].flags & LEVEL_DINKY_GAME)) {
            EndGuise(self->avatar, guise);
            used = 1;
        }
        if (!fn_80154CB8(self)) EndGuise(self->avatar, guise);
        S32 onGround;
        self->avatar->isOnGround->Get(&onGround);
        if (guise != AVATAR_ITEM_BEAR && onGround && self->avatar->mode == AVATAR_MODE_ROAM
            && ((AvatarModeRoam*)(AvatarMode*)self->avatar->modes[AVATAR_MODE_ROAM])->surface == (int)(char*)gWorld->surfaceIceSlide)
            EndGuise(self->avatar, guise);
        if (self->avatar->inventory->unk_208 != guise) {
            if (HasJuju(self->avatar, self->avatar->tuning.jujuAnimalGuiseCost * costScale))
                fn_8011B0F8(self->avatar->inventory, 1, self->avatar->tuning.jujuAnimalGuiseCost * gTime.dt * costScale);
            else
                EndGuise(self->avatar, guise);
        }
    }
    if (oldGuise == AVATAR_ITEM_SQUIRREL && self->avatar->inventory->guise != AVATAR_ITEM_SQUIRREL) {
        fn_8010F7AC(self->avatar, 0);
        fn_8010F2C8((char*)(CAvatar*)self->avatar, -1.0f, 100.0f, 1000.0f, &self->avatar->CActor::pos);
    }
    if (used) self->avatar->unk_228 = 1;
}

static inline void SetHandler(AvatarInputMap* map, int input, Functor* pressed) { map->handlers[input][0] = pressed; }

// Looks for a totem within 5 units that gives another form than the present one, and shows the hint for it.
void fn_801553CC(AvatarItemUse* self)
{
    float seconds = 0.0f;
    int hint = 0;
    self->active = 0;
    if (fn_801169A4(self->avatar, kClass_Device, DEVICE_ANIMAL_TOTEM, (char*)&self->avatar->unk_64DC, 5.0f, Rad(360.0f), 0, 5.0f)
        && fn_80087078((char*)(CActor*)self->avatar->unk_64DC)
        && ((CDevice*)(CActor*)self->avatar->unk_64DC)->id != self->avatar->inventory->guise && fn_801550A4(self->avatar)) {
        self->active = 1;
        hint = kHintTotem;
    } else {
        SetHandler(self->inputs, kInputUse, 0);
    }
    SetHandler(self->inputs, kInputUse, 0);
    CGameMgr_ShowHint((char*)&gGame->hints, hint, seconds, 0);
}

// Tells the script of the dinky game Glide Ride that the avatar is no squirrel any more.
void fn_801554D0(AvatarItemUse* self)
{
    if (Level() == LEVEL_D_GLIDE) {
        CAvatar* avatar = self->avatar;
        if (avatar->inventory->guise != AVATAR_ITEM_SQUIRREL)
            CEventDispatcher_Send((char*)&gEvents, EVENT_TO_LEVEL | 0x58, 0xDEADBEEF, avatar, 0);
    }
}
}
