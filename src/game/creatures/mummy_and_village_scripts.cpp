// Script natives of the mummy, which loses its head, and of Pinz and Needlz in the village.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/floater.h"
#include "game/pickups.h"
#include "game/script.h"
#include "game/variables.h"
#include "game/weapons.h"
#include "game/world.h"

// Data of the event that an actor with an AI script sends itself when a weapon hits it (see Simple__GetWeaponHitInfo).
struct WeaponHitEvent {
    GP(Weapon) weapon;
    GP(S32) result;                 // 0x04, answer to the weapon
    GP(CActor) actor;               // 0x08, the one that was hit
    GP(Vec3f) point;                // 0x0C
    GP(Vec3f) vel;                  // 0x10, of the missile or of the actor that was hit
    GP(Model) model;                // 0x14, of the actor
    GP(Vec3f) normal;               // 0x18
};
SIZE_CHECK(WeaponHitEvent, 0x1C);

extern "C" {
extern S32 lbl_80405F88;                    // state of the random numbers
extern const F32 lbl_80406F74;              // pi / 4
extern const char* lbl_80390D14[15];        // bones of the mummy that a weapon can stick in

// Both attach something to the bone box that the ray from start along dir hits; life is in seconds, 0 for ever.
int AttachEmitterAtHit(const char* name, CActor* actor, const Vec3f* start, const Vec3f* dir, float life) asm("Attacher__AttachEmitterAtHit");
int AttachModelAtHit(Model* model, CActor* actor, const Vec3f* start, const Vec3f* dir, float life) asm("Attacher__AttachModelAtHit");
Vec3f GetBonePosition(CActor* actor, int bone) asm("CActor__GetBoneStartPos");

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

// Sticks the model of the weapon in a random place of a random bone.
void Mummy__AttachWeapon(ts_Actor* ts, int thread) {
    const char* name = lbl_80390D14[Rand__RangeInt(&lbl_80405F88, 0, 14)];
    WeaponHitEvent* hit = (WeaponHitEvent*)ts_PopInt(ts, thread);
    CActor* actor = hit->actor;
    Model* model = hit->weapon->model->model;
    Bone* bone = (Bone*)CActor__GetBoneByName(actor, name);
    Vec3f angles;
    Vec3f* a = &angles;
    angles.x = RandRange(&lbl_80405F88, 0.0f, lbl_80406F74);
    a->y = RandRange(&lbl_80405F88, 0.0f, lbl_80406F6C);
    a->z = RandRange(&lbl_80405F88, 0.0f, lbl_80406F74);
    Attacher__AttachModelToBone(model, actor, bone, RandRange(&lbl_80405F88, 0.0f, 1.0f), a, 0.0f);
}

// Throws the head up as a pickup and pushes it.
void Mummy__HeadFallOff(ts_Actor* ts, int thread) {
    CActor* self = ts->actorInfo.actor;
    U8 bone;
    CActor__GetBoneMatrix(self, "head", &bone);
    Vec3f pos = GetBonePosition(self, bone);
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

// The tuning table of a name, loaded from its .var file when it is first asked for.
template <class T> static inline T* GetTuningTable(TuningTableList* tables, const char* name, const char* extension) {
    T* table = (T*)TuningTable__FindByName(tables, name, sizeof(TVillageParameters));
    if (!table) {
        table = new T;
        TuningTable__Load(table, name, extension);
        TuningTableList__Add(tables, table);
    }
    return table;
}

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

static inline void MoveXZ(Vec3f& pos, const Vec3f& d) {
    pos.x += d.x;
    pos.z += d.z;
}

extern "C" {
// These two copy a tuning table to the script variables of the same names if the argument is not 0.
void TVillage__GetPinzParameters(ts_Actor* ts, int thread) {
    int wanted = ts_PopInt(ts, thread) != 0;
    if (wanted) SetVillageVariables(ts, thread, GetTuningTable<PinzTVillageVars>(gTuning, "PinzTVillageAI", "var")->values);
}

void TVillage__GetNeedlzParameters(ts_Actor* ts, int thread) {
    int wanted = ts_PopInt(ts, thread) != 0;
    if (wanted) SetVillageVariables(ts, thread, GetTuningTable<NeedlzTVillageVars>(gTuning, "NeedlzTVillageAI", "var")->values);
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
        CAvatar__JumpToWithHeight(avatar, &goal, 0.5f);
    }
}
}
