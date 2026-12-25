// Script natives of the avatar: health, placement, weapons, inventory, spawn points, sheep and the door timer.
#define OWNS_800186A8
#include "game/functions.h"
#include "math/geom.h"
#include "math/mtx.h"
#include "game/avatar.h"
#include "game/camera.h"
#include "game/floater.h"
#include "game/offset.h"
#include "game/path.h"
#include "game/query.h"
#include "game/script.h"
#include "game/weapons.h"
#include "game/world.h"

// Entry of the item wheel (AvatarInventory::wheelA).
struct ItemWheelEntry {
    U32 flags;
    S32 icon;                       // -1 for none
    F32 cost;                       // juju mana
};
SIZE_CHECK(ItemWheelEntry, 0xC);

extern "C" {
// Bone of the thwark, or of the dreamshaker in some levels. It takes the avatar, but Avatar__LaunchWeapon does not pass it.
int GetWeaponBone() asm("Avatar__GetThwarkBone");
}

static inline CAvatar* PopAvatar(ts_Actor* ts, int thread) { return (CAvatar*)ts_PopActor(ts, thread, 0); }

// The state that runs in the roam mode, for callers that know that it is the sheep state.
static inline AvatarRoamSheep* RoamState(AvatarMode* roam) { return OFF(AvatarRoamSheep*, roam, 0x638); }

// Product of two rotations, element by element.
static inline void Multiply(Mtx33& r, const Mtx33& a, const Mtx33& b) {
    r.m[0] = a.m[0] * b.m[0] + a.m[1] * b.m[3] + a.m[2] * b.m[6];
    r.m[1] = a.m[0] * b.m[1] + a.m[1] * b.m[4] + a.m[2] * b.m[7];
    r.m[2] = a.m[0] * b.m[2] + a.m[1] * b.m[5] + a.m[2] * b.m[8];
    r.m[3] = a.m[3] * b.m[0] + a.m[4] * b.m[3] + a.m[5] * b.m[6];
    r.m[4] = a.m[3] * b.m[1] + a.m[4] * b.m[4] + a.m[5] * b.m[7];
    r.m[5] = a.m[3] * b.m[2] + a.m[4] * b.m[5] + a.m[5] * b.m[8];
    r.m[6] = a.m[6] * b.m[0] + a.m[7] * b.m[3] + a.m[8] * b.m[6];
    r.m[7] = a.m[6] * b.m[1] + a.m[7] * b.m[4] + a.m[8] * b.m[7];
    r.m[8] = a.m[6] * b.m[2] + a.m[7] * b.m[5] + a.m[8] * b.m[8];
}

static inline float Amount(AvatarInventory* inventory, int item) { return inventory->slots[item].amount; }

static inline void SetShotDirection(CAvatar* avatar, Vec3f direction) { avatar->weapons.shotDirection = direction; }

extern "C" {
// Asks for the standard state of the roam mode for the first player.
void Avatar__RequestStandardRoam() {
    CAvatar* avatar = gWorld->GetPlayer(0);
    if (avatar->mode == AVATAR_MODE_ROAM) AvatarModeRoam__StartStandard(avatar->modes[AVATAR_MODE_ROAM]);
}

// Pushes the label of the animation thread. The second argument is not used.
void Avatar__GetAction(ts_Actor* ts, int thread) {
    CAvatar* avatar = PopAvatar(ts, thread);
    ts_PopInt(ts, thread);
    ts_PushInt(ts, thread, avatar->ts->threads[TS_THREAD_ANIM]->label);
}

// The same for thread number i. The last argument is not used.
void Avatar__GetSecondaryAction(ts_Actor* ts, int thread) {
    CAvatar* avatar = PopAvatar(ts, thread);
    int i = ts_PopInt(ts, thread);
    ts_PopInt(ts, thread);
    ts_PushInt(ts, thread, avatar->ts->threads[i]->label);
}

// Pushes the distance along a path of its point nearest to the avatar.
void Avatar__GetProximityToPath(ts_Actor* ts, int thread) {
    CAvatar* avatar = PopAvatar(ts, thread);
    Path* path = (Path*)ts_PopInt(ts, thread);
    ts_PushFloat(ts, thread, path->GetNearestDistance(avatar->pos));
}

// Items 1 and 2 stay in the hand.
void Avatar__RemoveHandItem(ts_Actor* ts, int thread) {
    CAvatar* avatar = PopAvatar(ts, thread);
    int quick = ts_PopInt(ts, thread);
    AvatarInventory* inventory = avatar->inventory;
    int item = inventory->handItem;
    if (item == 2) {
    } else if (item == 1) {
    } else {
        AvatarInventory__ClearHand(inventory, quick ? 1 : 0);
    }
}

void Avatar__SetHealth(ts_Actor* ts, int thread) {
    CAvatar* avatar = PopAvatar(ts, thread);
    CAvatar__SetHealth(avatar, ts_PopFloat(ts, thread));
}

void Avatar__ReduceHealth(ts_Actor* ts, int thread) {
    CAvatar* avatar = PopAvatar(ts, thread);
    CAvatar__AdjustHealth(avatar, -ts_PopFloat(ts, thread));
}

// Pushes the health as a share of the maximum.
void Avatar__GetHealth(ts_Actor* ts, int thread) {
    CAvatar* avatar = PopAvatar(ts, thread);
    ts_PushFloat(ts, thread, avatar->health / avatar->maxHealth);
}

void Avatar__EnableControls(ts_Actor* ts, int thread) {
    CAvatar* avatar = PopAvatar(ts, thread);
    CAvatar__EnableControl(avatar, ts_PopInt(ts, thread) == 1);
}

void Avatar__Hide(ts_Actor* ts, int thread) {
    CAvatar* avatar = PopAvatar(ts, thread);
    if (ts_PopInt(ts, thread) == 1) avatar->Actor_v11(1);
    else avatar->Actor_v11(0);
}

void Avatar__GetSelectedWeaponID(ts_Actor* ts, int thread) {
    ts_PushInt(ts, thread, WeaponInventory__GetCurrentType(&PopAvatar(ts, thread)->weapons.inventory));
}

// Always asks the first player.
void Avatar__IsOnGround(ts_Actor* ts, int thread) {
    int onGround = 0;
    gWorld->GetPlayer(0)->isOnGround->Get(&onGround);
    if (onGround) ts_PushInt(ts, thread, 1);
    else ts_PushInt(ts, thread, 0);
}

// Arguments: avatar, point, heading in degrees.
void Avatar__PlaceInWorld(ts_Actor* ts, int thread) {
    CAvatar* avatar = PopAvatar(ts, thread);
    Vec3f* pos = (Vec3f*)ts_PopInt(ts, thread);
    CAvatar__PlaceAt(avatar, pos, Rad(ts_PopFloat(ts, thread)));
}

void Avatar__PlaceInWorldXYZ(ts_Actor* ts, int thread) {
    CAvatar* avatar = PopAvatar(ts, thread);
    float x = ts_PopFloat(ts, thread);
    float y = ts_PopFloat(ts, thread);
    float z = ts_PopFloat(ts, thread);
    float heading = ts_PopFloat(ts, thread);
    Vec3f pos(x, y, z);
    CAvatar__PlaceAt(avatar, &pos, Rad(heading));
}

// The heading is in radians here.
void Avatar__GetHeading(ts_Actor* ts, int thread) { ts_PushFloat(ts, thread, PopAvatar(ts, thread)->yaw); }

void Avatar__SetHeading(ts_Actor* ts, int thread) {
    CAvatar* avatar = PopAvatar(ts, thread);
    avatar->yaw = ts_PopFloat(ts, thread);
}

void Avatar__AddWeapon(ts_Actor* ts, int thread) {
    CAvatar* avatar = PopAvatar(ts, thread);
    int id = ts_PopInt(ts, thread);
    WeaponInventory__Add((char*)&avatar->weapons.inventory, id);
}
}

static inline void SelectWeapon(AvatarWeapons* weapons, int id, int hand) {
    WeaponInventory__Select(&weapons->inventory, id);
    weapons->hand = hand;
}

// Puts the weapon away and selects none.
static inline void DropWeapon(CAvatar* avatar) {
    AvatarWeapons* weapons = &avatar->weapons;
    AvatarWeapons__Hide(weapons, 0);
    SelectWeapon(weapons, kWeaponNone, 1);
}

extern "C" {
void Avatar__SelectWeapon(ts_Actor* ts, int thread) {
    CAvatar* avatar = PopAvatar(ts, thread);
    AvatarWeapons* weapons = &avatar->weapons;
    SelectWeapon(weapons, ts_PopInt(ts, thread), 1);
}

// Also empties the hand and takes the guise off.
void Avatar__RemoveWeapon(ts_Actor* ts, int thread) {
    CAvatar* avatar = PopAvatar(ts, thread);
    DropWeapon(avatar);
    AvatarInventory__AddItem(avatar->inventory, AVATAR_ITEM_NONE, 0, 1.0f);
    AvatarInventory__TakeInHand(avatar->inventory, AVATAR_ITEM_NONE, 0);
}

// The next shot goes along the z axis of a bone.
void Avatar__SetWeaponShotDirToBone(ts_Actor* ts, int thread) {
    Mtx33 boneRot;
    Vec3f direction;
    unsigned char bone;
    int owned;
    CAvatar* avatar = PopAvatar(ts, thread);
    char* name = ts_PopString(ts, thread, &owned);
    CActor__GetBoneMatrix(avatar, name, &bone);
    CActor__GetBoneRotation(avatar, bone, &boneRot);
    Mtx33 rot;
    {
        Mtx33 product;
        Multiply(product, boneRot, avatar->rot);
        rot = product;
    }
    direction = rot.Fwd();
    SetShotDirection(avatar, direction);
    if (owned && name) delete[] name;
}

// Launches the weapon in this frame along the avatar's facing. If the bone that holds the weapon is hidden, and unk_6374
// is not set, the weapon is dropped instead.
void Avatar__LaunchWeapon(ts_Actor* ts, int thread) {
    CAvatar* avatar = PopAvatar(ts, thread);
    if (!avatar->unk_6374 && !CActor__IsBoneRenderable(avatar, GetWeaponBone())) {
        DropWeapon(avatar);
    } else {
        AvatarWeapons* weapons = &avatar->weapons;
        Vec3f direction;
        Vec3f* d = &direction;
        *d = avatar->rot.Fwd();
        weapons->hasTarget = 0;
        SetShotDirection(avatar, *d);
        weapons->launch = 1;
    }
}

// Launches without the test of the bone.
void Avatar__LaunchWeaponSpecial(ts_Actor* ts, int thread) {
    CAvatar* avatar = PopAvatar(ts, thread);
    AvatarWeapons* weapons = &avatar->weapons;
    Vec3f direction;
    Vec3f* d = &direction;
    *d = avatar->rot.Fwd();
    weapons->hasTarget = 0;
    SetShotDirection(avatar, *d);
    weapons->launch = 1;
}

// Keeps the shot direction that was set before.
void Avatar__LaunchWeaponNoShotDir(ts_Actor* ts, int thread) {
    CAvatar* avatar = PopAvatar(ts, thread);
    if (!avatar->unk_6374 && !CActor__IsBoneRenderable(avatar, Avatar__GetThwarkBone(avatar))) {
        DropWeapon(avatar);
    } else {
        AvatarWeapons* weapons = &avatar->weapons;
        weapons->hasTarget = 0;
        weapons->launch = 1;
    }
}

// Arguments: avatar, target position, scale of the weapon.
void Avatar__LaunchWeaponAtTarget(ts_Actor* ts, int thread) {
    CAvatar* avatar = PopAvatar(ts, thread);
    float x = ts_PopFloat(ts, thread);
    float y = ts_PopFloat(ts, thread);
    float z = ts_PopFloat(ts, thread);
    float scale = ts_PopFloat(ts, thread);
    if (!avatar->unk_6374 && !CActor__IsBoneRenderable(avatar, Avatar__GetThwarkBone(avatar))) {
        DropWeapon(avatar);
    } else {
        AvatarWeapons* weapons = &avatar->weapons;
        Vec3f direction;
        Vec3f target;
        Vec3f* d = &direction;
        *d = avatar->rot.Fwd();
        target.x = x;
        target.y = y;
        target.z = z;
        avatar->weapons.target = target;
        weapons->scale = scale;
        weapons->hasTarget = 1;
        SetShotDirection(avatar, *d);
        weapons->launch = 1;
    }
}

void Avatar__WeaponHand(ts_Actor* ts, int thread) {
    CAvatar* avatar = PopAvatar(ts, thread);
    avatar->weapons.hand = ts_PopInt(ts, thread);
}

void Avatar__ShowWeapon(ts_Actor* ts, int thread) { AvatarWeapons__Show(&PopAvatar(ts, thread)->weapons, 1); }

void Avatar__HideWeapon(ts_Actor* ts, int thread) { AvatarWeapons__Hide(&PopAvatar(ts, thread)->weapons, 1); }

// State 0 also ends the effect of the charged thwark.
void Avatar__SetAnim2ThwarkState(ts_Actor* ts, int thread) {
    CAvatar* avatar = PopAvatar(ts, thread);
    int state = ts_PopInt(ts, thread);
    if (!state) {
        int emitter = AvatarGetScriptVarInt((char*)avatar, "thwarkChargeEmitterHandle", 0);
        if (emitter) {
            Attacher__FreeById((void*)emitter);
            CActor__SetAnimScriptVarInt((char*)avatar, "thwarkChargeEmitterHandle", 0, 0);
        }
    }
    Avatar__SetThwarkState(avatar, state);
}

// Sets the label of the second animation thread, not while a guise is worn.
void Avatar__SetAnim2Action2(ts_Actor* ts, int thread) {
    CAvatar* avatar = PopAvatar(ts, thread);
    int label = ts_PopInt(ts, thread);
    int guised = 1;
    if (!avatar->inventory->guise) guised = 0;
    if (!guised) {
        ts_Actor* model = avatar->ts;
        int has = 1;
        int thread2 = TS_THREAD_ANIM2;
        if (!model->threads[thread2]) has = 0;
        if (has) model->threads[TS_THREAD_ANIM2]->label = label;
    }
}

void Avatar__IsActorAvatar(ts_Actor* ts, int thread) {
    CActor* actor = ts_PopActor(ts, thread, 1);
    if (actor) ts_PushInt(ts, thread, IsType(actor, kClass_Avatar));
    else ts_PushInt(ts, thread, 0);
}

void Avatar__GetAvatarID(ts_Actor* ts, int thread) { ts_PushInt(ts, thread, PopAvatar(ts, thread)->playerIndex); }

void Avatar__AddItemToInventory(ts_Actor* ts, int thread) {
    CAvatar* avatar = PopAvatar(ts, thread);
    int item = ts_PopInt(ts, thread);
    AvatarInventory__AddItem(avatar->inventory, item, 0, 1.0f);
}

// The last argument is not used. The name is not freed, as in the original.
void Avatar__GetInventoryIdFromPickupName(ts_Actor* ts, int thread) {
    CAvatar* avatar = PopAvatar(ts, thread);
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    ts_PopInt(ts, thread);
    ts_PushInt(ts, thread, PickupIdFromName(avatar->inventory, name));
}

// Uses up one of the item.
void Avatar__RemoveItemFromInventory(ts_Actor* ts, int thread) {
    CAvatar* avatar = PopAvatar(ts, thread);
    int item = ts_PopInt(ts, thread);
    if (avatar->inventory->Has(item)) AvatarInventory__UseItem(avatar->inventory, item, 0, 1.0f);
}

void Avatar__CheckForInventoryItem(ts_Actor* ts, int thread) {
    CAvatar* avatar = PopAvatar(ts, thread);
    int item = ts_PopInt(ts, thread);
    if (avatar->inventory->Has(item)) ts_PushInt(ts, thread, 1);
    else ts_PushInt(ts, thread, 0);
}

void Avatar__CheckForInventoryHandItem(ts_Actor* ts, int thread) {
    CAvatar* avatar = PopAvatar(ts, thread);
    int item = ts_PopInt(ts, thread);
    if (avatar->inventory->handItem == item) ts_PushInt(ts, thread, 1);
    else ts_PushInt(ts, thread, 0);
}

void Avatar__Respawn(ts_Actor* ts, int thread) {
    ts_PopActor(ts, thread, 0);
    CWorld__RespawnPlayer(gWorld, 0);
}

void Avatar__Kill(ts_Actor* ts, int thread) { CAvatar__Kill(PopAvatar(ts, thread), 1); }

// Arguments: avatar, point, heading in radians.
void Avatar__SetSpawnPoint(ts_Actor* ts, int thread) {
    CAvatar* avatar = PopAvatar(ts, thread);
    Vec3f* point = (Vec3f*)ts_PopInt(ts, thread);
    float heading = ts_PopFloat(ts, thread);
    Vec3f pos;
    Vec3f* p = &pos;
    pos.x = point->x;
    p->y = point->y;
    p->z = point->z;
    CAvatar__SetSafePlace(avatar, pos, heading);
}

// The avatar is the last argument here.
void Avatar__SetSpawnPointPos(ts_Actor* ts, int thread) {
    Vec3f pos;
    Vec3f* p = &pos;
    p->x = ts_PopFloat(ts, thread);
    p->y = ts_PopFloat(ts, thread);
    p->z = ts_PopFloat(ts, thread);
    float heading = ts_PopFloat(ts, thread);
    CAvatar* avatar = PopAvatar(ts, thread);
    CAvatar__SetSafePlace(avatar, *p, heading);
}

// Takes the cost of the item selected in the wheel.
void Avatar__DeductJujuMana(ts_Actor* ts, int thread) {
    AvatarInventory* inventory = PopAvatar(ts, thread)->inventory;
    AvatarInventory__TakeJuju(inventory, ((ItemWheelEntry*)inventory->wheelA)[inventory->selectedA].cost);
}

void Avatar__StartAnimation(ts_Actor* ts, int thread) {
    CAvatar* avatar = PopAvatar(ts, thread);
    CAvatar__StartAnimation(avatar, (unsigned short)ts_PopInt(ts, thread), 0, 0, 0, 1);
}

void Avatar__IsCarryingSheep(ts_Actor* ts, int thread) {
    CAvatar* avatar = PopAvatar(ts, thread);
    int carrying = 0;
    if (avatar->mode == AVATAR_MODE_ROAM) carrying = AvatarModeRoam__GetStateId(avatar->modes[AVATAR_MODE_ROAM]) == AVATAR_ROAM_SHEEP;
    ts_PushInt(ts, thread, carrying);
}

// Plays the healing effect on the six bones bigf!1 to bigf!6.
void Avatar__HealingFeathers(ts_Actor* ts, int thread) {
    int i;
    CAvatar* avatar = PopAvatar(ts, thread);
    char name[16] = "bigf!x";
    for (i = 1; i <= 6; i++) {
        name[5] = '0' + i;
        char* bone = CActor__GetBoneByName(avatar, name);
        if (bone) Attacher__AttachEmitterToBone("Healed", (char*)avatar, bone, 1.5f, 0.0f);
    }
}

void Avatar__GetInventoryItemCount(ts_Actor* ts, int thread) {
    CAvatar* avatar = PopAvatar(ts, thread);
    int item = ts_PopInt(ts, thread);
    int count = 0;
    if (avatar->inventory->Has(item)) count = (int)Amount(avatar->inventory, item);
    ts_PushInt(ts, thread, count);
}

// Arguments: avatar, actor, place. For the avatar itself: 1 if it is in the sheep state, otherwise 1 if its heading is
// more than 45 degrees away from the heading of the place minus 90 degrees. For the sheep that it holds: 1 if flag 8 of
// the state is set, otherwise 0, and the sheep's walk (flag 0x10) is stopped.
void Avatar__IsRoamSheep(ts_Actor* ts, int thread) {
    CAvatar* avatar = PopAvatar(ts, thread);
    CActor* actor = ts_PopActor(ts, thread, 1);
    CSimple* place = (CSimple*)ts_PopActor(ts, thread, 0);
    if (avatar->mode == AVATAR_MODE_ROAM) {
        if (AvatarModeRoam__GetStateId(avatar->CurrentMode()) == AVATAR_ROAM_SHEEP) {
            if (RoamState(avatar->CurrentMode())->flags & 8) {
                if (avatar->held == actor || avatar == actor) {
                    ts_PushInt(ts, thread, 1);
                    return;
                }
            } else if (avatar == actor) {
                ts_PushInt(ts, thread, 1);
                return;
            } else if (avatar->held == actor && IsType(actor, kClass_Simple)) {
                Vec3f zero(0.0f, 0.0f, 0.0f);
                if (IsType(actor, kClass_Mover)) {
                    actor->vel = zero;
                    actor->Actor_v20();
                    actor->Actor_v17();
                    RoamState(avatar->CurrentMode())->flags &= ~0x10;
                }
            }
        }
    }
    if (avatar == actor) {
        float turn = WrapPiN(place->angles.y + Rad(-90.0f) - avatar->yaw);
        if (Abs(turn) > Rad(45.0f)) ts_PushInt(ts, thread, 1);
        else ts_PushInt(ts, thread, 0);
    } else {
        ts_PushInt(ts, thread, 0);
    }
}

void Avatar__IsRoamSheepMode(ts_Actor* ts, int thread) {
    CAvatar* avatar = PopAvatar(ts, thread);
    if (avatar->mode == AVATAR_MODE_ROAM && AvatarModeRoam__GetStateId(avatar->modes[AVATAR_MODE_ROAM]) == AVATAR_ROAM_SHEEP)
        ts_PushInt(ts, thread, 1);
    else ts_PushInt(ts, thread, 0);
}

void Avatar__IsSwimming(ts_Actor* ts, int thread) {
    ts_PushInt(ts, thread, PopAvatar(ts, thread)->mode == AVATAR_MODE_SWIM);
}

void Avatar__Dying(ts_Actor* ts, int thread) { ts_PushInt(ts, thread, PopAvatar(ts, thread)->healthState > 2); }

void Avatar__IsCurrentGuise(ts_Actor* ts, int thread) {
    CAvatar* avatar = PopAvatar(ts, thread);
    int item = ts_PopInt(ts, thread);
    ts_PushInt(ts, thread, avatar->inventory->guise == item);
}

// Pushes the speed of a jump from one height to another.
void Avatar__YVelocityToReachHeight(ts_Actor* ts, int thread) {
    CAvatar* avatar = PopAvatar(ts, thread);
    float from = ts_PopFloat(ts, thread);
    float to = ts_PopFloat(ts, thread);
    ts_PushFloat(ts, thread, MathUtil__YVelocityToReachHeight(from, to, -avatar->tuning.Gravity));
}

// Sets camera distances that hold until the same script calls this with on = 0.
void Avatar__SetGlideCameraParms(ts_Actor* ts, int thread) {
    CAvatar* avatar = PopAvatar(ts, thread);
    int on = ts_PopInt(ts, thread);
    float back = ts_PopFloat(ts, thread);
    float height = ts_PopFloat(ts, thread);
    float distance = ts_PopFloat(ts, thread);
    CAvatar__SetGlideCameraOverride(avatar, on ? 1 : 0, ts, back, height, distance);
}

// Turns the first player by a share (0 to 1) of the way toward the follow camera.
void Avatar__TurnTowardCamera(ts_Actor* ts, int thread) {
    float share = ts_PopFloat(ts, thread);
    FollowCamera* camera = (FollowCamera*)CameraList__Find(&gCameraMgr->stack, kFollowCam);
    Vec3f eye = camera->eye;
    Vec3f* p = &eye;
    CAvatar* avatar = gWorld->GetPlayer(0);
    float goal = WrapPiN(Atan2N(eye.x - avatar->pos.x, p->z - avatar->pos.z));
    float yaw = avatar->yaw;
    avatar->yaw = (goal - yaw) * share + yaw;
}

// Sets a variable in the animation script of the first player. The name is not freed, as in the original.
void Avatar__SetAnimScriptVarInt(ts_Actor* ts, int thread) {
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    int value = ts_PopInt(ts, thread);
    CActor__SetAnimScriptVarInt((char*)gWorld->GetPlayer(0), name, value, 0);
}

}

extern "C" {
extern char CStageEntity__vtable[];
extern char CQuery__vtable[];
extern char lbl_80384B20[];                         // vtable of CQueryXZ
}

// CStageEntity, CQuery and CQueryXZ with one difference: the layers are cleared before they are set. The code of
// Avatar__BodyFall needs that.
struct ClearedEntity {
    TypeId type;
    Flags category, includeMask, includeLacking, excludeMask, excludeLacking;
    S32 selectShape;
    GP(CActor) ignoreActor;
    GP(void) shape;
    GP(char) vtable;

    ClearedEntity(const TypeId& id) {
        vtable = CStageEntity__vtable;
        type = id;
        category.Clear(); includeMask.Clear(); includeLacking.Clear(); excludeMask.Clear(); excludeLacking.Clear();
        category = kLayerNone;
        includeMask = kLayerAll;
        includeLacking = kLayerNone;
        excludeMask = kLayerNone;
        excludeLacking = kLayerNone;
        selectShape = 1;
        ignoreActor = 0;
        shape = 0;
    }
};
SIZE_CHECK(ClearedEntity, sizeof(CStageEntity));

struct ClearedQueryBase : ClearedEntity {
    ClearedQueryBase(const TypeId& id) : ClearedEntity(id) { vtable = CQuery__vtable; }
};

struct ClearedQuery : ClearedQueryBase {
    S32 ownShape;
    SingleShapeInterface single;
    GP(IgnoreList) ignored;
    S32 ownsIgnored;
    PoolMark mark;

    ClearedQuery(const TypeId& id) : ClearedQueryBase(id) {
        category |= kLayer20000000;
        ignored = 0;
        ownsIgnored = 0;
        selectShape = 1;
        ignoreActor = 0;
        ownShape = 0;
    }
    void ApplyIgnored() {
        if (ignored == 0) {
            selectShape = 0;
            ignoreActor = 0;
            return;
        }
        int n = ignored->count;
        if (n > 1) {
            selectShape = 1;
        } else {
            selectShape = 0;
            if (n == 1) ignoreActor = ignored->data[0];
            else ignoreActor = 0;
        }
    }
};
SIZE_CHECK(ClearedQuery, sizeof(CQuery));

struct ClearedQueryXZBase : ClearedQuery {
    ClearedQueryXZBase(const TypeId& id) : ClearedQuery(id) { vtable = lbl_80384B20; }
};

struct ClearedQueryXZ : ClearedQueryXZBase {
    RayShape ray;
    Vec3f end;

    void SetTop(float y) { ray.Start().y = y; ray.Dir().Set(0.0f, -1.0f, 0.0f); }
    void SetXZ(float x, float z) { ray.Start().x = x; ray.Start().z = z; }
    void Set(float x, float y, float z) { SetTop(y); SetXZ(x, z); }
    void Above(const Vec3f& p, float h) { Set(p.x, p.y + h, p.z); }
    RayShape& GetRay() { return ray; }

    ClearedQueryXZ(const TypeId& id = kClass_68000000[0]) : ClearedQueryXZBase(id) {
        selectShape = 0;
        ownShape = 1;
        shape = &ray;
        single.SetShape(&ray);
        ApplyIgnored();
        ray.Init(kRayNearest, 0.0f, lbl_80405908);
        SetTop(lbl_80405900);
        SetXZ(0.0f, 0.0f);
    }
};
SIZE_CHECK(ClearedQueryXZ, sizeof(CQueryXZ));

// Casts the query and reads its nearest hit, 0 if there is none.
static inline int Cast(ClearedQueryXZ& query, RayHit& hit) {
    gCollision->pool.Rewind();
    return hit.Fill(query.GetRay(), gCollision->Find((CStageEntity*)&query));
}

extern "C" {
// Starts an animation of the avatar's table on the weapon. The second argument is not used.
void Avatar__AnimateWeapon(ts_Actor* ts, int thread) {
    CAvatar* avatar = PopAvatar(ts, thread);
    ts_PopInt(ts, thread);
    int id = ts_PopInt(ts, thread);
    int flags = ts_PopInt(ts, thread);
    void* weapon = WeaponInventory__GetCurrent((char*)&avatar->weapons.inventory, 1);
    Weapon__StartAnimation(weapon, (void*)AnimationTable__GetById(avatar->ts->animations, id), flags, 0);
}

// Plays the effect of a falling body on grass, sand or any other ground below the avatar.
void Avatar__BodyFall(ts_Actor* ts, int thread) {
    CAvatar* avatar = PopAvatar(ts, thread);
    ClearedQueryXZ query;
    query.includeMask = kLayerC0000000;
    RayHit hit;
    query.Above(avatar->pos, 0.2f);
    if (Cast(query, hit)) {
        if (hit.surface == CSurfaceTable__FindType(gSurfaces, "grass", -1))
            ParticleEffect__Spawn("Body_Fall_Grass", &hit.pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
        else if (hit.surface == CSurfaceTable__FindType(gSurfaces, "sand", -1))
            ParticleEffect__Spawn("Body_Fall_Sand", &hit.pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
        else
            ParticleEffect__Spawn("Body_Fall", &hit.pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    }
    CQuery__dtor(&query, 2);
}

// Pushes 1 if the second actor is within 14 degrees (cosine 0.97) of the first one's facing. Nothing in between is tested.
void Avatar__IsActorInLineOfSight(ts_Actor* ts, int thread) {
    CActor* viewer = ts_PopActor(ts, thread, 0);
    CActor* target = ts_PopActor(ts, thread, 0);
    Vec3f facing = viewer->rot.Fwd();
    Vec3f direction = target->pos - viewer->pos;
    NormFast(direction);
    ts_PushInt(ts, thread, Dot(direction, facing) > 0.97f);
}

// Arguments: avatar, an actor that is not used, time.
void Avatar__StartDoorTimer(ts_Actor* ts, int thread) {
    CAvatar* avatar = PopAvatar(ts, thread);
    CActor* door = ts_PopActor(ts, thread, 0);
    CAvatar__StartDoorTimer(avatar, door, ts_PopFloat(ts, thread));
}

void Avatar__ResetDoorTimer(ts_Actor* ts, int thread) { CAvatar__ResetDoorTimer(PopAvatar(ts, thread)); }

void Avatar__MountRide(ts_Actor* ts, int thread) {
    CAvatar* avatar = PopAvatar(ts, thread);
    CActor* ride = ts_PopActor(ts, thread, 0);
    if (IsType(ride, kClass_Protagonist)) CAvatar__MountRide(avatar, ride);
}
}
