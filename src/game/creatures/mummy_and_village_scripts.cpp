// Script natives of the mummy, which loses its head, and of Pinz and Needlz in the village.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/engine.h"
#include "game/floater.h"
#include "game/pickups.h"
#include "game/script.h"
#include "game/tuning.h"
#include "game/variables.h"
#include "game/weapons.h"
#include "game/world.h"

extern "C" {
// Both attach something to the bone box that the ray from start along dir hits; life is in seconds, 0 for ever.
int AttachEmitterAtHit(const char* name, CActor* actor, const Vec3f* start, const Vec3f* dir, float life) asm("Attacher__AttachEmitterAtHit");
int AttachModelAtHit(Model* model, CActor* actor, const Vec3f* start, const Vec3f* dir, float life) asm("Attacher__AttachModelAtHit");

// Pushes 1 for a hit by a melee weapon of type 0 or 2, nothing for other melee weapons and 0 for the rest. A projectile
// sets fire to the mummy and sticks in it.
void Mummy__ShouldHeBeBonked(ts_Actor* ts, int thread) {
    WeaponHitEvent* hit = (WeaponHitEvent*)ts_PopInt(ts, thread);
    Weapon* weapon = hit->weapon;
    if (weapon->def->GetKind() == kWeaponMelee) {
        int type = weapon->def->type;
        if (type == 2 || type == 0) ts_PushInt(ts, thread, 1);
    } else if (weapon->def->GetKind() == kWeaponProjectile) {
        Vec3f* point = hit->point;
        Vec3f* dir = hit->vel;
        AttachEmitterAtHit("Mummy_Fire_Small", hit->actor, point, dir, 0.0f);
        AttachModelAtHit(weapon->model->model, hit->actor, point, dir, 0.0f);
        ts_PushInt(ts, thread, 0);
    } else {
        ts_PushInt(ts, thread, 0);
    }
}

// Bones of the mummy that a weapon can stick in.
static const char* mummyBones[15] = {
    "pelvis", "spine1", "spine2", "spine3", "neck1", "bicepright", "forearmright", "handright", "thighright",
    "calfright", "bicepleft", "forearmleft", "handleft", "thighleft", "calfleft"
};

// Sticks the model of the weapon in a random place of a random bone.
void Mummy__AttachWeapon(ts_Actor* ts, int thread) {
    const char* name = mummyBones[Rand__RangeInt(&gRandomSeed, 0, 14)];
    WeaponHitEvent* hit = (WeaponHitEvent*)ts_PopInt(ts, thread);
    CActor* actor = hit->actor;
    Model* model = hit->weapon->model->model;
    Bone* bone = (Bone*)CActor__GetBoneByName(actor, name);
    Vec3f angles;
    Vec3f* a = &angles;
    angles.x = RandRange(&gRandomSeed, 0.0f, kQuarterPI);
    a->y = RandRange(&gRandomSeed, 0.0f, kTwoPI);
    a->z = RandRange(&gRandomSeed, 0.0f, kQuarterPI);
    Attacher__AttachModelToBone(model, actor, bone, RandRange(&gRandomSeed, 0.0f, 1.0f), a, 0.0f);
}

// Throws the head up as a pickup and pushes it.
void Mummy__HeadFallOff(ts_Actor* ts, int thread) {
    CActor* self = ts->actorInfo.actor;
    U8 bone;
    CActor__FindBoneId(self, "head", &bone);
    Vec3f pos = CActor__GetBoneStartPos(self, bone);
    CPickup* head = new CPickup("mumhead", pos);
    head->category |= kLayer01000000;
    head->allowDisplace = 1;
    head->vel.Set(0.0f, 5.0f, 0.0f);
    ts_PushInt(ts, thread, (int)head);
}

// Pushes whether the head, the argument, is gone or was picked up.
void Mummy__ShouldFollowDave(ts_Actor* ts, int thread) {
    CPickup* head = (CPickup*)ts_PopActor(ts, thread, 1);
    if (head) {
        if (head->taken) ts_PushInt(ts, thread, 1);
        else ts_PushInt(ts, thread, 0);
    } else {
        ts_PushInt(ts, thread, 1);
    }
}

// Removes the head that lies around. The vector is not used.
void Mummy__HeadReAttach(ts_Actor* ts, int thread) {
    Vec3f offset(0.0f, 0.3f, 0.0f);
    CActor__MarkForDeath(ts_PopActor(ts, thread, 0), 0.0f);
}
}

// Section NAME of a .var file with values for Pinz or Needlz.
struct TVillageParameters {
    F32 RotateSpeed;
    F32 GetAmmoRunSpeed;
    F32 AmmoPickupDistSquared;
    S32 AmmoRefuel;
    F32 AttackRunSpeed;
    F32 AttackTimeout;
    F32 AttackThrowDist;
    F32 AttackThrowVel;
    F32 WeGotHitTimeout;
    F32 HeadSizeSpringK;
    F32 HeadSizeDampen;
    S32 HitsUntilDeath;
};
struct PinzParameters : TVillageParameters {};
struct NeedlzParameters : TVillageParameters {};

static inline void SetVillageVariables(ts_Actor* ts, int thread, TVillageParameters& values) {
    ts_SetVarFloat(ts, thread, "RotateSpeed", values.RotateSpeed);
    ts_SetVarFloat(ts, thread, "GetAmmoRunSpeed", values.GetAmmoRunSpeed);
    ts_SetVarFloat(ts, thread, "AmmoPickupDistSquared", values.AmmoPickupDistSquared);
    ts_SetVarInt(ts, thread, "AmmoRefuel", values.AmmoRefuel);
    ts_SetVarFloat(ts, thread, "AttackRunSpeed", values.AttackRunSpeed);
    ts_SetVarFloat(ts, thread, "AttackTimeout", values.AttackTimeout);
    ts_SetVarFloat(ts, thread, "AttackThrowDist", values.AttackThrowDist);
    ts_SetVarFloat(ts, thread, "AttackThrowVel", values.AttackThrowVel);
    ts_SetVarFloat(ts, thread, "WeGotHitTimeout", values.WeGotHitTimeout);
    ts_SetVarFloat(ts, thread, "HeadSizeSpringK", values.HeadSizeSpringK);
    ts_SetVarFloat(ts, thread, "HeadSizeDampen", values.HeadSizeDampen);
    ts_SetVarInt(ts, thread, "HitsUntilDeath", values.HitsUntilDeath);
}

// The tuning table of a name, loaded from its .var file when it is first asked for.
template <class T> static inline T& GetTuningValues(TuningTableList* tables, const char* name, const char* extension) {
    TuningTableOf<T>* table = (TuningTableOf<T>*)TuningTable__FindByName(tables, name, sizeof(T));
    if (!table) {
        table = new TuningTableOf<T>;
        TuningTable__Load(table, name, extension);
        TuningTableList__Add(tables, table);
    }
    return table->values;
}

template <> inline void TuningTableOf<PinzParameters>::Register() {
    TuningTable__AddFloat(this, &values.RotateSpeed, "RotateSpeed", 0.1f, 0.0f, 20.0f, -1);
    TuningTable__AddFloat(this, &values.GetAmmoRunSpeed, "GetAmmoRunSpeed", 3.0f, 0.0f, 20.0f, -1);
    TuningTable__AddFloat(this, &values.AmmoPickupDistSquared, "AmmoPickupDistSquared", 0.4f, 0.0f, 20.0f, -1);
    DataVarInt(this, &values.AmmoRefuel, "AmmoRefuel", 1, 0, 10, -1);
    TuningTable__AddFloat(this, &values.AttackRunSpeed, "AttackRunSpeed", 3.0f, 0.0f, 20.0f, -1);
    TuningTable__AddFloat(this, &values.AttackTimeout, "AttackTimeout", 3.0f, 0.0f, 20.0f, -1);
    TuningTable__AddFloat(this, &values.AttackThrowDist, "AttackThrowDist", 4.0f, 0.0f, 20.0f, -1);
    TuningTable__AddFloat(this, &values.AttackThrowVel, "AttackThrowVel", 10.0f, 0.0f, 20.0f, -1);
    TuningTable__AddFloat(this, &values.WeGotHitTimeout, "WeGotHitTimeout", 1.0f, 0.0f, 20.0f, -1);
    TuningTable__AddFloat(this, &values.HeadSizeSpringK, "HeadSizeSpringK", 0.2f, 0.0f, 20.0f, -1);
    TuningTable__AddFloat(this, &values.HeadSizeDampen, "HeadSizeDampen", -0.1f, 0.0f, 20.0f, -1);
    DataVarInt(this, &values.HitsUntilDeath, "HitsUntilDeath", 0, 0, 20, -1);
}
template <> inline void TuningTableOf<NeedlzParameters>::Register() {
    TuningTable__AddFloat(this, &values.RotateSpeed, "RotateSpeed", 0.1f, 0.0f, 20.0f, -1);
    TuningTable__AddFloat(this, &values.GetAmmoRunSpeed, "GetAmmoRunSpeed", 3.0f, 0.0f, 20.0f, -1);
    TuningTable__AddFloat(this, &values.AmmoPickupDistSquared, "AmmoPickupDistSquared", 0.4f, 0.0f, 20.0f, -1);
    DataVarInt(this, &values.AmmoRefuel, "AmmoRefuel", 1, 0, 10, -1);
    TuningTable__AddFloat(this, &values.AttackRunSpeed, "AttackRunSpeed", 3.0f, 0.0f, 20.0f, -1);
    TuningTable__AddFloat(this, &values.AttackTimeout, "AttackTimeout", 3.0f, 0.0f, 20.0f, -1);
    TuningTable__AddFloat(this, &values.AttackThrowDist, "AttackThrowDist", 4.0f, 0.0f, 20.0f, -1);
    TuningTable__AddFloat(this, &values.AttackThrowVel, "AttackThrowVel", 10.0f, 0.0f, 20.0f, -1);
    TuningTable__AddFloat(this, &values.WeGotHitTimeout, "WeGotHitTimeout", 1.0f, 0.0f, 20.0f, -1);
    TuningTable__AddFloat(this, &values.HeadSizeSpringK, "HeadSizeSpringK", 0.2f, 0.0f, 20.0f, -1);
    TuningTable__AddFloat(this, &values.HeadSizeDampen, "HeadSizeDampen", -0.1f, 0.0f, 20.0f, -1);
    DataVarInt(this, &values.HitsUntilDeath, "HitsUntilDeath", 0, 0, 20, -1);
}

static inline void MoveXZ(Vec3f& pos, const Vec3f& d) {
    pos.x += d.x;
    pos.z += d.z;
}

extern "C" {
// These two copy a tuning table to the script variables of the same names if the argument is not 0.
void TVillage__GetPinzParameters(ts_Actor* ts, int thread) {
    int wanted = ts_PopInt(ts, thread) != 0;
    if (wanted) SetVillageVariables(ts, thread, GetTuningValues<PinzParameters>(gTuning, "PinzTVillageAI", "var"));
}

void TVillage__GetNeedlzParameters(ts_Actor* ts, int thread) {
    int wanted = ts_PopInt(ts, thread) != 0;
    if (wanted) SetVillageVariables(ts, thread, GetTuningValues<NeedlzParameters>(gTuning, "NeedlzTVillageAI", "var"));
}

// Makes the avatar jump away from the actor if it is near enough. Arguments: square of the range, length of the jump.
void TVillage__ThrowAvatar(ts_Actor* ts, int thread) {
    float rangeSq = ts_PopFloat(ts, thread);
    float distance = ts_PopFloat(ts, thread);
    CActor* self = ts->actorInfo.actor;
    CAvatar* avatar = gWorld->GetPlayer(0);
    Vec3f goal = avatar->pos;
    Vec3f away = avatar->pos - self->pos;
    if (LenSq(away) < rangeSq) {
        Vec3f d = avatar->pos - self->pos;
        d.Normalize();
        d *= distance;
        MoveXZ(goal, d);
        CAvatar__JumpToWithHeight(avatar, goal, 0.5f);
    }
}
}
