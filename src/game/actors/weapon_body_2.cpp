// CWeapon, the rigid body that comes from a weapon: its save record and its type name.
#define OWNS_800846A0
#include "game/functions.h"
#include "game/avatar.h"
#include "game/missile.h"
#include "game/model.h"
#include "game/weapons.h"
#include "game/world.h"

// Part of a saved game, after the record of CRigidBody.
struct WeaponBodyRecord {
    S32 surfaceType;
    S32 weaponType;                 // -1: no weapon to restore
};

extern "C" {
int fn_800862D4(WeaponInventory* self, int type);
Weapon* fn_80086358(WeaponInventory* self, int type);
}

static inline CAvatar* Player(CWorld* world, unsigned i) { return i < world->numPlayers ? world->players[i] : 0; }

// Restoring gives the weapon to the first player and takes the body's weapon and model from there.
int CWeapon::Actor_v23(void* record, int save)
{
    // A second variable for the record gives other code.
    record = (char*)record + CRigidBody::Actor_v23(record, save);
    if (save) {
        ((WeaponBodyRecord*)record)->surfaceType = surfaceType;
        ((WeaponBodyRecord*)record)->weaponType = weapon->def->type;
    } else {
        surfaceType = ((WeaponBodyRecord*)record)->surfaceType;
        if (((WeaponBodyRecord*)record)->weaponType != -1) {
            WeaponInventory* inventory = &Player(gWorld, 0)->weapons.inventory;
            fn_800862D4(inventory, ((WeaponBodyRecord*)record)->weaponType);
            weapon = fn_80086358(inventory, ((WeaponBodyRecord*)record)->weaponType);
        }
        WeaponDef* def = weapon->def;
        ModelRef model;
        if (def) model.model = (Model*)def->modelId;
        else model.model = (Model*)def;
        model.lods = 0;
        CProtagonist::Actor_v07(&model);
    }
    return CWeapon::Actor_v22();
}

// CWeapon::GetTypeName
extern "C" const char* fn_80084780(CWeapon*) { return "Weapon"; }
