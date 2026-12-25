// The frame of the avatar: glide camera, the size of its box, death and return to a safe place, choice of the mode, steps.
#define OWNS_8010F578
#include "game/functions.h"
#include "game/avatar.h"
#include "game/camera.h"
#include "game/level.h"
#include "game/query.h"
#include "game/save.h"
#include "game/script.h"
#include "game/texture.h"
#include "game/variables.h"
#include "game/vtab.h"
#include "game/world.h"

extern "C" {
extern char lbl_803736A8[], lbl_80344EA0[];     // vtables of ObbObbPair and PooledObject
extern const U32 lbl_80407018;                  // ObbObbPair::done: the spheres were compared

void fn_8010FA04(CAvatar* self);
void fn_80110C5C(CAvatar* self, int notify);
void fn_801110C8(CAvatar* self);
void fn_80111158(CAvatar* self, int show);
void fn_80111894(CAvatar* self, Vec3f* pos, float heading);
void fn_80111B44(CAvatar* self);
void fn_80111B88(CAvatar* self, int on);

void SendEvent(CEventDispatcher* events, int id, void* data, void* sender, EventHandler* to) asm("CEventDispatcher_Send");
void SendEventToAll(CEventDispatcher* events, int id, void* data, void* sender) asm("fn_801CA8D4");
void SetLinkActors(LinkCamera* camera, CActor* target, CActor* other, int) asm("fn_8021764C");
void* FindEmitter(U32 id) asm("fn_80287730");
void ShowEmitter(U32 id, int show) asm("fn_8028741C");
int SetSoundVolume(int sound, float volume) asm("fn_801C0D58");
}

// First argument of the functions that change the distance, height and focal height of the follow camera.
enum {
    kCameraLock = 1,                    // sets the value and holds it: other changes wait
    kCameraUnlock = 2                   // sets the value, or the one that waited
};

// CAvatar::modes and the values from isOnGround on, as arrays inside a class: the compiler treats their addresses differently.
struct AvatarModeTable {
    GP(AvatarMode) all[12];
    AvatarMode* Get(int i) { return all[i]; }
};
struct AvatarValueTable {
    GP(LazyValueBase) all[19];
};

static inline int Level() { return gWorld->setup->level; }
static inline bool IsNonZero(float f) { return __builtin_fabsf(f) >= 1e-7f; }
static inline FollowCamera* GetFollowCamera(CCameraMgr* mgr) { return (FollowCamera*)CameraList_Find(&mgr->stack, kFollowCam); }

extern "C" {
// Adds camera distances for the glide (on), or removes those of the owner, a script. The last one added is used.
void fn_8010F578(CAvatar* self, int on, void* owner, float back, float height, float focalHeight)
{
    if (on) {
        AvatarCameraOverride* o = new AvatarCameraOverride;
        o->back = back;
        if (back > 0.0f) o->back = -back;
        o->height = height;
        o->distance = focalHeight;      // in spite of the name
        o->owner = owner;
        self->cameraOverrides.Add(o);
    } else {
        for (int i = 0; i < self->cameraOverrides.Count(); i++) {
            AvatarCameraOverride* o = self->cameraOverrides[i];
            if (o->owner == owner) {
                self->cameraOverrides.RemoveAt(i);
                delete o;
                return;
            }
        }
    }
}

// Gives the follow camera the distances for the glide, or restores the earlier ones. Zeros in an override change nothing.
void fn_8010F7AC(CAvatar* self, int on)
{
    CCameraMgr* mgr = self->camera;
    if (mgr->stack.CurrentId() != kFollowCam) return;
    FollowCamera* camera = GetFollowCamera(mgr);
    if (on && !self->cameraOverridden) {
        self->savedCameraBack = camera->distance;
        self->savedCameraHeight = camera->height;
        self->savedCameraDistance = camera->FocalHeight;
        gCameraMgr[self->playerIndex].blending = 1;
        int last = self->cameraOverrides.count - 1;
        if (last >= 0) {
            if (IsNonZero(self->cameraOverrides[last]->distance)) fn_800FE91C(camera, kCameraLock, self->cameraOverrides[last]->distance);
            if (IsNonZero(self->cameraOverrides[last]->height)) fn_800FE834(camera, kCameraLock, self->cameraOverrides[last]->height);
            if (IsNonZero(self->cameraOverrides[last]->back)) fn_800FE714(camera, kCameraLock, self->cameraOverrides[last]->back, 1.0f);
        } else {
            fn_800FE91C(camera, kCameraLock, 2.0f);
            if (Level() == LEVEL_D_GLIDE) fn_800FE834(camera, kCameraLock, 1.0f);
            else fn_800FE834(camera, kCameraLock, 3.0f);
            fn_800FE714(camera, kCameraLock, -3.0f, 1.0f);
        }
        gCameraMgr[self->playerIndex].blending = 0;
        self->cameraOverridden = 1;
    } else if (self->cameraOverridden && !on) {
        gCameraMgr[self->playerIndex].blending = 1;
        fn_800FE714(camera, kCameraUnlock, self->savedCameraBack, 1.0f);
        fn_800FE834(camera, kCameraUnlock, self->savedCameraHeight);
        fn_800FE91C(camera, kCameraUnlock, self->savedCameraDistance);
        gCameraMgr[self->playerIndex].blending = 0;
        self->cameraOverridden = 0;
    }
}

// Makes the box large enough for the body and for the smallest box that is allowed.
void fn_8010FA04(CAvatar* self)
{
    Vec3f lo, hi, minLo, minHi;
    self->tuning.Bounds(lo, hi);
    self->tuning.MinBounds(minLo, minHi);
    Vec3f newLo = MinN(lo, minLo);
    Vec3f newHi = MaxN(hi, minHi);
    self->SetBounds(newLo, newHi);
}
}

static inline void GetBounds(const CAvatar* self, Vec3f& lo, Vec3f& hi)
{
    const Aabb& box = self->box.box;
    box.At(self->center, lo, hi);
}

extern "C" {
// The next six move one side of the box, in the space of the avatar, and return where it is then. A side goes outward
// without a limit, but inward only to the smallest box.
float fn_8010FC70(CAvatar* self, float x)
{
    Vec3f lo, hi;
    GetBounds(self, lo, hi);
    if (x > X(lo) && x > -self->tuning.minExtents->halfWidth) {
        if (X(lo) > -self->tuning.minExtents->halfWidth) return X(lo);
        SetX(lo, -self->tuning.minExtents->halfWidth);
    } else {
        SetX(lo, x);
    }
    self->SetBounds(lo, hi);
    return X(lo);
}

float fn_8010FEBC(CAvatar* self, float x)
{
    Vec3f lo, hi;
    GetBounds(self, lo, hi);
    if (x < X(hi) && x < self->tuning.minExtents->halfWidth) {
        if (X(hi) < self->tuning.minExtents->halfWidth) return X(hi);
        SetX(hi, self->tuning.minExtents->halfWidth);
    } else {
        SetX(hi, x);
    }
    self->SetBounds(lo, hi);
    return X(hi);
}

float fn_80110104(CAvatar* self, float y)
{
    Vec3f lo, hi;
    GetBounds(self, lo, hi);
    if (y > Y(lo) && y > self->tuning.minExtents->bottom) {
        if (Y(lo) > self->tuning.minExtents->bottom) return Y(lo);
        SetY(lo, self->tuning.minExtents->bottom);
    } else {
        SetY(lo, y);
    }
    self->SetBounds(lo, hi);
    return Y(lo);
}

float fn_8011034C(CAvatar* self, float z)
{
    Vec3f lo, hi;
    GetBounds(self, lo, hi);
    if (z > Z(lo) && z > self->tuning.minExtents->back) {
        if (Z(lo) > self->tuning.minExtents->back) return Z(lo);
        SetZ(lo, self->tuning.minExtents->back);
    } else {
        SetZ(lo, z);
    }
    self->SetBounds(lo, hi);
    return Z(lo);
}

float fn_80110594(CAvatar* self, float z)
{
    Vec3f lo, hi;
    GetBounds(self, lo, hi);
    if (z < Z(hi) && z < self->tuning.minExtents->front) {
        if (Z(hi) < self->tuning.minExtents->front) return Z(hi);
        SetZ(hi, self->tuning.minExtents->front);
    } else {
        SetZ(hi, z);
    }
    self->SetBounds(lo, hi);
    return Z(hi);
}

// Only raises the bottom.
float fn_801107DC(CAvatar* self, float y)
{
    Vec3f lo, hi;
    GetBounds(self, lo, hi);
    if (y > Y(lo)) {
        if (y > self->tuning.minExtents->bottom) {
            if (Y(lo) > self->tuning.minExtents->bottom) return Y(lo);
            SetY(lo, self->tuning.minExtents->bottom);
        } else {
            SetY(lo, y);
        }
        self->SetBounds(lo, hi);
    }
    return Y(lo);
}

// Height of the center above the bottom of the box.
float fn_80110A24(CAvatar* self)
{
    Vec3f lo, hi;
    GetBounds(self, lo, hi);
    return Y(self->center) - Y(lo);
}
}

void CAvatar::Actor_v17()
{
    worldCenter = center * rot + pos;
    feet = feetOffset * rot + pos;
}

int CAvatar::Actor_v08()
{
    fn_801110C8(this);
    return 0;
}

// Ends the form (or other item) if it is in use, with the animation that goes with it.
static inline void EndForm(CAvatar* self, int item)
{
    if (self->inventory->Has(item)) {
        fn_8011BC54(self->inventory, item, 0, 1.0f);
        CAvatar_StartAnimation(self, 0x100, 1, 1, 0, 1);
    }
}
static inline void UseUp(AvatarInventory* inventory, int item) { fn_8011BC54(inventory, item, 0, inventory->slots[item].amount); }
static inline void MoveTo(CActor* actor, const Vec3f& pos)
{
    actor->pos = pos;
    actor->Actor_v17();
    actor->Actor_v20();
}

extern "C" {
// Death: ends the powers, puts the carried actor back, returns to the first safe place if there is one, and starts the dead
// mode with the head at its normal size. All handlers get event 0x39 if notify is set.
void fn_80110C5C(CAvatar* self, int notify)
{
    int player = self->playerIndex;
    EndForm(self, AVATAR_ITEM_BEAR);
    EndForm(self, AVATAR_ITEM_BOAR);
    EndForm(self, AVATAR_ITEM_FROG);
    EndForm(self, AVATAR_ITEM_SQUIRREL);
    EndForm(self, AVATAR_ITEM_CHICKEN_SUIT);
    if (self->inventory->Has(29)) UseUp(self->inventory, 29);
    if (self->powerEffect) {
        Emitter__Deactivate(FindEmitter((U32)self->powerEffect));
        ShowEmitter((U32)self->powerEffect, 0);
    }
    CActor* carried = self->carried;
    if (carried) {
        carried->Actor_v11(0);
        fn_8011BDD8(self->inventory, 0);
        MoveTo(carried, self->carriedPos);
    }
    if (self->guises.current != GUISE_GUARDIAN) fn_80111158(self, 0);
    if (self->powerSound) {
        SfxLoop_Stop(&self->powerSound);
        self->powerSound = 0;
    }
    if (notify) SendEventToAll(&gEvents, EVENT_TO_LEVEL | EVENT_TO_GAME | 0x39, &player, self);
    fn_8006CBE0(fn_80066874(), self->playerIndex);
    if (self->safeUsed[0] == 1) {
        CmdCon__PrintNotify(gConsole, "Fall To Death - SpawnActive TRUE");
        fn_80111894(self, &self->safePos[0], self->safeYaw[0]);
    }
    self->mode = AVATAR_MODE_NONE;
    self->headScale = 1.0f;
    self->headScaleRest = 1.0f;
    self->headScaleSpeed = 0.0f;
    if (Level() == LEVEL_ANMLPZZL) fn_8010F2C8((char*)self, -1.0f, 0.0f, 0.0f, &self->pos);
}

// The avatar dies. A cutscene that runs will give the view back to the follow camera. Outside the mini games the checkpoint
// is loaded.
void fn_801110C8(CAvatar* self)
{
    fn_8003C2D8((char*)gGame->cutscenePlayer);
    fn_8010F7AC(self, 0);
    fn_80115A54(self, 0.0f);
    fn_80110C5C(self, 1);
    if (!(gLevels[Level()].flags & LEVEL_DINKY_GAME)) fn_80071874((char*)gGame->saveGame);
}
}

static inline int EndPower(AvatarInventory* inventory, int item)
{
    fn_8011BC54(inventory, item, 0, 1.0f);
    return 1;
}

extern "C" {
// Ends all forms and guises. With show there is an effect and a sound if one was in use.
void fn_80111158(CAvatar* self, int show)
{
    int any = 0;
    if (self->inventory->Has(AVATAR_ITEM_BEAR)) any = EndPower(self->inventory, AVATAR_ITEM_BEAR);
    if (self->inventory->Has(AVATAR_ITEM_SQUIRREL)) any = EndPower(self->inventory, AVATAR_ITEM_SQUIRREL);
    if (self->inventory->Has(AVATAR_ITEM_FROG)) any = EndPower(self->inventory, AVATAR_ITEM_FROG);
    if (self->inventory->Has(AVATAR_ITEM_BOAR)) any = EndPower(self->inventory, AVATAR_ITEM_BOAR);
    if (self->inventory->Has(AVATAR_ITEM_CHICKEN_SUIT)) any = EndPower(self->inventory, AVATAR_ITEM_CHICKEN_SUIT);
    if (self->inventory->Has(AVATAR_ITEM_GUARDIAN)) any = EndPower(self->inventory, AVATAR_ITEM_GUARDIAN);
    if (self->inventory->Has(AVATAR_ITEM_LOK)) any = EndPower(self->inventory, AVATAR_ITEM_LOK);
    if (self->inventory->Has(AVATAR_ITEM_JIBOLBA)) any = EndPower(self->inventory, AVATAR_ITEM_JIBOLBA);
    if (self->inventory->Has(AVATAR_ITEM_DEAD_JUJU)) any = EndPower(self->inventory, AVATAR_ITEM_DEAD_JUJU);
    if (self->inventory->Has(AVATAR_ITEM_TLALOC)) any = EndPower(self->inventory, AVATAR_ITEM_TLALOC);
    if (show && any) {
        ParticleEffect_Spawn("transform", &self->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
        Sfx_Play3DAtPos("transform", &self->pos, 0);
    }
}

// Forgets the safe places.
void fn_801115B8(CAvatar* self)
{
    for (int i = 0; i < 20; i++) self->safeUsed[i] = 0;
}

// Makes the place where the avatar stands the first safe place. In some levels event 0x5D tells the actors.
void fn_801115D8(CAvatar* self)
{
    self->safeUsed[0] = 1;
    self->safePos[0] = self->pos;
    self->safeYaw[0] = self->yaw;
    switch (Level()) {
    case LEVEL_ST2RAA: case LEVEL_ST2RWA: case LEVEL_ST2RAB: case LEVEL_ST2RWB: case LEVEL_ST2RWC: case LEVEL_ST2RR3: case LEVEL_HOLOJON:
        SendEvent(&gEvents, EVENT_TO_ACTORS | 0x5D, &self->pos, self, 0);
    }
}

// The same for another place.
void fn_8011167C(CAvatar* self, Vec3f pos, float heading)
{
    self->safeUsed[0] = 1;
    self->safePos[0] = pos;
    self->safeYaw[0] = heading;
    switch (Level()) {
    case LEVEL_ST2RAA: case LEVEL_ST2RWA: case LEVEL_ST2RAB: case LEVEL_ST2RWB: case LEVEL_ST2RWC: case LEVEL_ST2RR3: case LEVEL_HOLOJON:
        SendEvent(&gEvents, EVENT_TO_ACTORS | 0x5D, &pos, self, 0);
    }
}

// Returns the avatar to the nearest safe place, 0 if there is none. A place less than 50 above the floor is lowered to it.
int fn_80111714(CAvatar* self)
{
    int best = -1;
    float bestDistance = 3.39e+38f;
    for (int i = 0; i < 20; i++) {
        if (self->safeUsed[i]) {
            float distance = LenSq(self->safePos[i] - self->Pos());
            if (distance < bestDistance) {
                bestDistance = distance;
                best = i;
            }
        }
    }
    if (best >= 0) {
        fn_80111894(self, &self->safePos[best], self->safeYaw[best]);
        F32 floor;
        self->floorHeight->Get(&floor);
        if (Y(self->safePos[best]) > floor && Y(self->safePos[best]) - floor < 50.0f) {
            SetY(self->safePos[best], floor);
            fn_80111894(self, &self->safePos[best], self->safeYaw[best]);
        }
        return 1;
    }
    return 0;
}

// Puts the avatar at a place, in the first mode that can start there.
void fn_80111894(CAvatar* self, Vec3f* pos, float heading)
{
    int i;
    AvatarValueTable& values = (AvatarValueTable&)self->isOnGround;
    for (i = 0; i < 19; i++) {
        if (values.all[i]) values.all[i]->valid = 0;
    }
    Bone* bone;
    if (Skeleton__FindBoneByName(self->ts->skeleton, &bone, "Tak")) {
        bone->local.SetIdentity();
        Bone__MarkTransformDirty(bone);
    }
    Task__KillMatching(0x1B000000, 0xFF000000);
    if (self->hotFootEffects[0]) ShowEmitter((U32)self->hotFootEffects[0], 0);
    if (self->hotFootEffects[1]) ShowEmitter((U32)self->hotFootEffects[1], 0);
    for (i = 0; i < 12; i++) {
        if (self->modes[i]->AcceptsStart(pos, heading)) {
            self->StartMode(i, pos, heading);
            break;
        }
    }
    self->Actor_v17();
    self->Actor_v20();
    fn_800FC350(&((CWorld*)fn_80066874())->followCameras[self->playerIndex]);
    fn_8023D070(self);
}

void fn_80111B00(CAvatar* self) { self->CurrentMode()->AvatarMode_v04(); }

void fn_80111B44(CAvatar* self) { self->CurrentMode()->AvatarMode_v05(); }

// Fades the sound of the juju power in or out, 0.05 in a frame.
void fn_80111B88(CAvatar* self, int on)
{
    if (on) {
        int sound = self->powerSound;
        if (sound == 0) {
            Sfx_Play3D("Juju_loop", self, self->powerSoundVolume, 0.0f, (int*)&self->powerSound);
        } else {
            self->powerSoundVolume = MinN(self->powerSoundVolume + 0.05f, 1.0f);
            SetSoundVolume(sound, self->powerSoundVolume);
        }
    } else {
        int sound = self->powerSound;
        if (sound == 0) return;
        self->powerSoundVolume = MaxN(self->powerSoundVolume - 0.05f, 0.0f);
        SetSoundVolume(sound, self->powerSoundVolume);
        if (self->powerSoundVolume > 0.0f) return;
        SfxLoop_Stop(&self->powerSound);
        self->powerSound = 0;
    }
}
}

static inline int HasGuise(const AvatarInventory* inventory)
{
    int has = 1;
    if (inventory->guise == 0) has = 0;
    return has;
}
static inline bool IsNotZero(float f)
{
    bool r = true;
    if (f == 0.0f) r = false;
    return r;
}
static inline AvatarMode* ModeOf(CAvatar* self, int i) { return ((AvatarModeTable*)self->modes)->Get(i); }
static inline float MoveCost(const AvatarTuning& tuning) { return tuning.jujuMoveCostPerSecond; }
static inline float ReplenishAmount(const AvatarTuning& tuning) { return tuning.jujuReplenishAmountPerSecond; }
static inline void SwitchCamera(CCameraMgr* mgr, int type) { if (mgr->stack.SetCurrent(type)) mgr->BlendFromHere(); }

// Updates the juju power and its displays, chooses the mode, changes the camera if the mode or a script asked for it,
// collects the pickups near the avatar and lets the state read the pad.
void CAvatar::Actor_v14()
{
    int i;
    inWorld = fn_8029B7F4(&pos);
    if (!inWorld) return;
    if ((S16)ts_GetCurrentScript((char*)ts, 0) == 1) fn_801110C8(this);
    fn_80116428(this);
    fn_8011B3E8(inventory);
    if (!(inventory->guise >= AVATAR_ITEM_BEAR && inventory->guise <= AVATAR_ITEM_BOAR) && fn_8011A730(inventory)) {
        float cost = MoveCost(tuning);
        if (fn_80182684(inventory, AVATAR_ITEM_JUJU) >= cost) {
            if (powerEffect) {
                ShowEmitter((U32)powerEffect, 1);
                Emitter__Activate(FindEmitter((U32)powerEffect));
            }
            fn_80111B88(this, 1);
        } else {
            if (powerEffect) Emitter__Deactivate(FindEmitter((U32)powerEffect));
            fn_80111B88(this, 0);
        }
    } else {
        if (!HasGuise(inventory) || inventory->guise == AVATAR_ITEM_LOK || inventory->guise == AVATAR_ITEM_JIBOLBA
            || inventory->guise == AVATAR_ITEM_DEAD_JUJU)
            fn_8011B154(inventory, 0, ReplenishAmount(tuning) * gTime.dt);
        if (powerEffect) Emitter__Deactivate(FindEmitter((U32)powerEffect));
        fn_80111B88(this, 0);
    }
    float juju = inventory->JujuShare(2000.0f);
    fn_80052178(playerIndex, fn_8011A730(inventory), juju);
    if (gGame->guise) fn_80052884(inventory->slots[AVATAR_ITEM_JUJU].amount);
    if ((mode == AVATAR_MODE_ROAM && fn_8013D230(ModeOf(this, AVATAR_MODE_ROAM)) == 15) || mode == AVATAR_MODE_DEAD || Level() == LEVEL_ST1N1) {
        fn_8005241C(playerIndex, 1);
        if (gGame->guise) fn_80052A6C(1);
    }
    if (input) fn_80119978((char*)input);
    for (i = 0; i < 12; i++) ModeOf(this, i)->Update(gTime.dt);
    if (Level() == LEVEL_D_VINE) pos.z = 0.0f;
    for (i = 0; i < 12; i++) {
        if (ModeOf(this, i)->WantsControl()) {
            if (i != mode) {
                if (mode <= AVATAR_MODE_ROAM) ModeOf(this, mode)->End();
                state = ModeOf(this, i)->Begin();
                mode = i;
                if (input) fn_80119978((char*)input);
            } else {
                state = ModeOf(this, i)->Continue();
            }
            break;
        }
    }
    AvatarValueTable& values = (AvatarValueTable&)isOnGround;
    for (i = 0; i < 19; i++) {
        if (values.all[i]) values.all[i]->valid = 0;
    }
    if (nextCamera && cameraState != state) {
        fn_80215158(camera, 1.0f);
        if (nextCamera == kFollowCam) fn_800FC350(GetFollowCamera(camera));
        SwitchCamera(camera, nextCamera);
        nextCamera = 0;
    }
    int current = gCameraMgr->stack.cur->Camera_v04();
    if (cameraRequest) {
        int next = -1;
        switch (current) {
        case kLinkCam:
            if (!unk_64B0) {
                next = kFollowCam;
            } else {
                // The receivers may change it, 0 for nothing to look at.
                CActor* other = ((LinkCamera*)CameraList_Find(&gCameraMgr->stack, kLinkCam))->other;
                SendEvent(&gEvents, EVENT_TO_ACTORS | 0x3, &other, this, 0);
                if (other) next = kLinkCam;
            }
            break;
        case kFollowCam:
            if (unk_64B0) next = kLinkCam;
            break;
        }
        if (next == kLinkCam) {
            FindNearestEvent event;
            event.pos = pos;
            event.found = 0;
            SendEvent(&gEvents, EVENT_TO_ACTORS | 0x4, &event, this, 0);
            SetLinkActors((LinkCamera*)CameraList_Find(&gCameraMgr->stack, kLinkCam), this, event.found, 0);
        }
        if (next != -1) SwitchCamera(gCameraMgr, next);
        cameraRequest = 0;
    }
    if (!(gLevels[Level()].flags & LEVEL_DINKY_GAME) || Level() == LEVEL_D_HEAD || Level() == LEVEL_D_GLIDE
        || (Level() == LEVEL_D_FRENZY && unk_6540 > 0.0f))
        fn_801188B0(this, 3.0f);
    if (gWorld->GetLevel() == LEVEL_D_FRENZY && unk_6540 > 0.0f) unk_6540 -= gTime.dt;
    fn_80111B44(this);
    if (IsNotZero(invulnerableTime)) Approach(invulnerableTime, 0.0f, gTime.dt);
    fn_8011DA3C(&weapons);
    state->Think();
    fn_8011D460((char*)&tuning);
}

// The states do not get the length of the step here, unlike in the next two.
struct StepStarter {
    S32 unk_0;
    VS8(unused) virtual void BeginStep();
};

// Keeps the values from before the step.
void CAvatar::Protagonist_v25(F32 dt)
{
    if (!inWorld) return;
    fn_8010FA04(this);
    stepYaw = yaw;
    stepPos = pos;
    stepRot.Assign(rot);
    stepVel = vel;
    stepAngVel = angVel;
    ((StepStarter*)(AvatarState*)state)->BeginStep();
}

void CAvatar::Protagonist_v26(F32 dt)
{
    if (inWorld) {
        state->Step(dt);
        worldCenter = center * rot + pos;
        feet = feetOffset * rot + pos;
    }
}

void CAvatar::Protagonist_v27(F32 dt)
{
    if (inWorld) state->EndStep(dt);
}

// ObbObbPair with an inline destructor, for a test on the stack.
struct LocalPooled {
    GP(MarkPool) pool;
    S32 links[3];
    GP(char) vtable;
    LocalPooled(MarkPool* p) { vtable = lbl_80344EA0; pool = p; }
    ~LocalPooled() { vtable = lbl_80344EA0; }
};
struct LocalPair : LocalPooled {
    S32 kind;                           // CollisionPairKind
    GP(ObbShape) a;
    GP(ObbShape) b;
    LocalPair(MarkPool* p, char* v, const int& k, ObbShape* x, ObbShape* y) : LocalPooled(p) { kind = k; vtable = v; a = x; b = y; }
};
struct LocalObbPair : LocalPair {
    U32 done;                           // 0x20
    S32 spheresHit;
    char unk_28[0x150];
    Vec3f points[48];                   // 0x178
    char unk_3B8[0x28];
    LocalObbPair(ObbShape* x, ObbShape* y) : LocalPair(0, lbl_803736A8, kPairObbObb, x, y) { done = 0; }
    // Whether the bounding spheres touch.
    int SpheresTouch()
    {
        if (!(done & lbl_80407018)) {
            Vec3f d = a->Pos() - b->Pos();
            float r = a->radius + b->radius;
            spheresHit = LenSq(d.Ref()) < r * r;
            done |= lbl_80407018;
        }
        return spheresHit;
    }
};
SIZE_CHECK(LocalObbPair, 0x3E0);

// Moves the size of the head toward its rest size, like on a spring. From 8 times the normal size on it drops to a tenth.
static inline void UpdateHeadScale(CAvatar* self)
{
    self->headScaleSpeed += (self->headScale - self->headScaleRest) * -0.2f + self->headScaleSpeed * -0.1f;
    self->headScale += self->headScaleSpeed;
    if (self->headScale >= 8.0f) {
        self->headScaleRest = 0.1f;
        self->headScale = 0.1f;
        self->headScaleSpeed = 0.0f;
    }
}

static inline int Cast(CQueryXZ& query, RayHit& hit) { return hit.Fill(query.GetRay(), gCollision->Find(&query)); }

// After the steps: size of the head, health shown by the texture of the feathers, end of the time without collision
// with an actor, the place of the carried actor, light from the ground, and the point before the camera.
void CAvatar::Actor_v16()
{
    if (!inWorld) return;
    UpdateHeadScale(this);
    char* head = fn_8023B9F8(this, "head");
    if (head) fn_802AD470(head, headScale);
    fn_80119034(this);
    TextureAnim* feathers = ts->textureAnim;
    if (feathers) {
        // The second half of the frames is for the other color.
        unsigned count = (U32)feathers->file->count >> 1;
        if (hasFeatherColor) TextureAnim__SetFrame(feathers, (U16)(health / maxHealth * (float)(count - 1) + (float)count));
        else TextureAnim__SetFrame(feathers, (U16)(health / maxHealth * (float)(count - 1)));
    }
    state->AfterSteps();
    fn_8023BFA4(this);
    CActor* other = (CActor*)fn_8010F4E0((char*)this);
    if (other) {
        if (!other->collision) {
            fn_8010F520((char*)this, 0);
        } else {
            ObbShape* shape = (ObbShape*)((ActorInterface*)(CollisionInterface*)other->collision)->ActorInterface_v14();
            if (shape) {
                LocalObbPair pair(shape, &box);
                if (!pair.SpheresTouch()) fn_8010F520((char*)this, 0);
            }
        }
    }
    if (carried && (carried->ts->flags & 1)) carried->pos = pos;
    if (light.source == 1) {
        gCollision->pool.Rewind();
        CQueryXZ query;
        query.excludeMask = kLayer02000000;
        query.Above(pos, 1.0f);
        RayHit hit;
        if (!Cast(query, hit)) fn_8023C578(this, 0xFFFF);
        else if (hit.actor) fn_8023C734((char*)this, &hit.actor->light.color);
        else fn_8023C578(this, hit.material);
    }
    if (lookOn) {
        Vec3f offset(0.0f, 0.0f, -10.0f);
        look = camera->pos + offset * camera->rot;
    }
}

void CAvatar::Actor_v21() { state->AvatarState_v12(); }
