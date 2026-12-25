// Script natives of actors: bones, hits by weapons and pickups, level settings, the catapult, the nearest avatar or actor.
// "Arguments" gives them in the order in which they are popped, the last one of the call first.
#include "game/functions.h"
#include "game/actor.h"
#include "game/actor_mgr.h"
#include "game/actor_types.h"
#include "game/devices.h"
#include "game/effect.h"
#include "game/events.h"
#include "game/files.h"
#include "game/pickups.h"
#include "game/query.h"
#include "game/script.h"
#include "game/simple.h"
#include "game/weapons.h"
#include "game/world.h"
#include "game/inline/helpers.h"

static inline void PushVec(ts_Actor* ts, int thread, const Vec3f& v) {
    ts_PushFloat(ts, thread, v.x);
    ts_PushFloat(ts, thread, v.y);
    ts_PushFloat(ts, thread, v.z);
}
static inline void PushNegated(ts_Actor* ts, int thread, const Vec3f& v) {
    ts_PushFloat(ts, thread, -v.x);
    ts_PushFloat(ts, thread, -v.y);
    ts_PushFloat(ts, thread, -v.z);
}


extern "C" {
// Arguments: the actor, the name of the bone, 1 to hide or 0 to show it.
void Actor__HideBone(ts_Actor* ts, int thread) {
    CActor* actor = ts_PopActor(ts, thread, 0);
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    int hide = ts_PopInt(ts, thread) == 1;
    U8 bone;
    CActor__FindBoneId(actor, name, &bone);
    CActor__ShowBone(actor, bone, !hide);
    if (owned && name) delete[] name;
}

void Actor__GetInstance(ts_Actor* ts, int thread) {
    CActor* actor = ts_PopActor(ts, thread, 0);
    ts_PushInt(ts, thread, (int)(ts_Actor*)actor->ts);
}

// Pushes the reaction of an actor to a weapon hit: for an avatar 1, 3, 4 or 5 by the type of the weapon, for a squirrel 4,
// for the others 0.
void Actor__WeaponHitType(ts_Actor* ts, int thread) {
    CActor* actor = ts_PopActor(ts, thread, 0);
    WeaponHitEvent* hit = (WeaponHitEvent*)ts_PopInt(ts, thread);
    int reaction = 0;
    if (IsType(actor, kClass_Avatar)) {
        Weapon* weapon;
        Simple__GetWeaponHitInfo(hit, &weapon, 0, 0, 0, 0, 0, 0);
        switch ((U32)weapon->def->type) {
        // The original lists more types that do the same as the default; some of these are guesses.
        case kWeaponHappyShot: case kWeaponFireBall:
        case kWeaponGrapnelBola:
        case 0x2D: case 0x2E: case 0x30: case 0x31: case kWeaponGroundBlow: case 0x33: case 0x34:
        case kWeaponSkull:
        default:
            reaction = 1;
            break;
        case kWeaponThwarkThrow:
        case kWeaponThwarkThrow2:
            reaction = 5;
            break;
        case kWeaponThwarkShot:
        case kWeaponThwarkCharged:
            reaction = 3;
            break;
        case kWeaponReturnedAcorn:
            reaction = 4;
            break;
        }
    } else if (IsType(actor, kClass_Simple) && ((CSimple*)actor)->actorType == ACTOR_SQUIRREL) {
        reaction = 4;
    }
    ts_PushInt(ts, thread, reaction);
}

// Reads the flow from the colour of the nearest triangle within 16 units above or below an actor, with collision layer 1
// switched on in place of layer 0. Pushes the flow (the negated colour), the point, and whether there is one.
void Actor__QueryFlowVector(ts_Actor* ts, int thread) {
    CActor* actor = ts_PopActor(ts, thread, 0);
    gCollision->pool.Rewind();
    Vec3f height(0.0f, 16.0f, 0.0f);
    CQueryLine up;
    CQueryLine down;
    up.GetRay().SetSegment(actor->pos, actor->pos + height);
    down.GetRay().SetSegment(actor->pos, actor->pos - height);
    up.includeMask = kLayerTerrain;
    down.includeMask = kLayerTerrain;
    up.GetRay().SetMode(RayShape::kNearest);
    down.GetRay().SetMode(RayShape::kNearest);
    RayHit above;
    RayHit below;
    SetY(above.pos, -10000.0f);
    above.surface = kNoSurface;
    SetY(below.pos, -10000.0f);
    below.surface = kNoSurface;
    gCollision->pool.Rewind();
    CCollisionMgr__SetLayer(gCollision, 0, 0);
    CCollisionMgr__SetLayer(gCollision, 1, 1);
    Cast(up, above);
    Cast(down, below);
    CCollisionMgr__SetLayer(gCollision, 1, 0);
    CCollisionMgr__SetLayer(gCollision, 0, 1);
    if (above.actor) above.surface = kNoSurface;
    if (below.actor) below.surface = kNoSurface;
    RayHit* hit;
    if (above.surface == kNoSurface) hit = &below;
    else if (below.surface == kNoSurface) hit = &above;
    else if (above.t < below.t) hit = &above;
    else hit = &below;
    if (hit->surface == kNoSurface) {
        ts_PushFloat(ts, thread, 0.0f);
        ts_PushFloat(ts, thread, 0.0f);
        ts_PushFloat(ts, thread, 0.0f);
        ts_PushFloat(ts, thread, 0.0f);
        ts_PushFloat(ts, thread, 0.0f);
        ts_PushFloat(ts, thread, 0.0f);
        ts_PushInt(ts, thread, 0);
    } else {
        PushNegated(ts, thread, hit->color);
        PushVec(ts, thread, hit->pos);
        ts_PushInt(ts, thread, 1);
    }
}

// Leaks the name if it is a temporary string.
void Actor__SetInstanceName(ts_Actor* ts, int thread) {
    CActor* actor = ts_PopActor(ts, thread, 0);
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    if (name) {
        strncpy(actor->ts->info->name, name, sizeof(actor->ts->info->name));
        actor->ts->info->name[sizeof(actor->ts->info->name) - 1] = 0;
    }
}

void Simple__GetAlpha(ts_Actor* ts, int thread) { ts_PushFloat(ts, thread, CSimple__GetAlpha((CSimple*)ts->actorInfo.actor)); }

void Simple__GetHiddenFromActor(ts_Actor* ts, int thread) {
    CActor* actor = ts_PopActor(ts, thread, 0);
    ts_PushInt(ts, thread, actor->ts->flags & kInstanceHidden);
}

// These three only take their argument from the stack.
void Simple__ConfirmCategoryNoSupport(ts_Actor* ts, int thread) { ts_PopInt(ts, thread); }

void Simple__ConfirmCategoryRhinoTarget(ts_Actor* ts, int thread) { ts_PopInt(ts, thread); }

void Simple__ConfirmCategoryCanGrabPickup(ts_Actor* ts, int thread) { ts_PopInt(ts, thread); }

// Pushes the weapon, its type, the point that it hit and the normal there.
void Simple__GetWeaponHitMessageInfo(ts_Actor* ts, int thread) {
    WeaponHitEvent* hit = (WeaponHitEvent*)ts_PopInt(ts, thread);
    Vec3f pos, normal, hitVel;
    Weapon* weapon;
    S32* result;
    CSimple* target;
    Model* model;
    Simple__GetWeaponHitInfo(hit, &weapon, &result, &target, &pos, &normal, &hitVel, &model);
    ts_PushInt(ts, thread, (int)weapon);
    ts_PushInt(ts, thread, weapon->def->type);
    Vec3f* p = &pos;
    ts_PushFloat(ts, thread, p->x);
    ts_PushFloat(ts, thread, p->y);
    ts_PushFloat(ts, thread, p->z);
    ts_PushFloat(ts, thread, normal.x);
    ts_PushFloat(ts, thread, normal.y);
    ts_PushFloat(ts, thread, normal.z);
}

// Answers the message with a number, if the sender waits for one.
void Simple__SetWeaponHitResponse(ts_Actor* ts, int thread) {
    WeaponHitEvent* hit = (WeaponHitEvent*)ts_PopInt(ts, thread);
    int value = ts_PopInt(ts, thread);
    S32* result = 0;
    Simple__GetWeaponHitInfo(hit, 0, &result, 0, 0, 0, 0, 0);
    if (result) *result = value;
}

// Pushes the type of the weapon.
void Simple__GetWeaponHitID(ts_Actor* ts, int thread) {
    Weapon* weapon;
    Simple__GetWeaponHitInfo((WeaponHitEvent*)ts_PopInt(ts, thread), &weapon, 0, 0, 0, 0, 0, 0);
    ts_PushInt(ts, thread, weapon->def->type);
}

void Simple__GetWeaponDamage(ts_Actor* ts, int thread) {
    Weapon* weapon;
    Simple__GetWeaponHitInfo((WeaponHitEvent*)ts_PopInt(ts, thread), &weapon, 0, 0, 0, 0, 0, 0);
    ts_PushFloat(ts, thread, weapon->GetDamage());
}

// Pushes the pickup, the place of the touch and the direction up.
void Simple__GetPickupHitMessageInfo(ts_Actor* ts, int thread) {
    PickupTouch* touch = (PickupTouch*)ts_PopInt(ts, thread);
    Vec3f pos, up;
    CPickup* pickup = 0;
    S32* result;
    Vec3f* p = &pos;
    Pickup__GetHitResponseData(touch, &pickup, p, &up, &result);
    ts_PushInt(ts, thread, (int)pickup);
    ts_PushFloat(ts, thread, p->x);
    ts_PushFloat(ts, thread, p->y);
    ts_PushFloat(ts, thread, p->z);
    ts_PushFloat(ts, thread, up.x);
    ts_PushFloat(ts, thread, up.y);
    ts_PushFloat(ts, thread, up.z);
}

// Pushes a PickupKind.
void Simple__GetPickupHitType(ts_Actor* ts, int thread) {
    PickupTouch* touch = (PickupTouch*)ts_PopInt(ts, thread);
    Vec3f pos, up;
    CPickup* pickup = 0;
    S32* result;
    Pickup__GetHitResponseData(touch, &pickup, &pos, &up, &result);
    ts_PushInt(ts, thread, pickup->kind);
}

// Answers the message: whether the pickup is taken.
void Simple__SetPickupHitResponse(ts_Actor* ts, int thread) {
    PickupTouch* touch = (PickupTouch*)ts_PopInt(ts, thread);
    int taken = 1;
    if (!ts_PopInt(ts, thread)) taken = 0;
    Vec3f pos, up;
    CPickup* pickup = 0;
    S32* result;
    Pickup__GetHitResponseData(touch, &pickup, &pos, &up, &result);
    *result = taken;
}
}

// The next six natives read one value from the level settings of the actor. Their arguments are the names of a section
// and a key, but the reader ignores both and gives the value at its position.
static inline void OpenSettings(ts_Actor* ts, const char* section) {
    PropertyStream__SetArgs(&gAttrReader, ((CSimple*)ts->actorInfo.actor)->readerArg0, 0);
    PropertyStream__OnRead(&gAttrReader);
    AttribReader_BeginSection(&gAttrReader, section);
}

extern "C" {
void Simple__GetComboBoxSelection(ts_Actor* ts, int thread) {
    int owned;      // of the second string only, but it decides about both
    char* section = ts_PopString(ts, thread, &owned);
    char* key = ts_PopString(ts, thread, &owned);
    OpenSettings(ts, section);
    char* text = Attr__ReadString(&gAttrReader, key, 0);
    int value;
    if (text) value = atoi(text);
    else value = 0;
    if (owned) {
        if (section) delete[] section;
        if (key) delete[] key;
    }
    ts_PushInt(ts, thread, value);
}

void Simple__GetCheckBoxSelection(ts_Actor* ts, int thread) {
    int owned;
    char* section = ts_PopString(ts, thread, &owned);
    char* key = ts_PopString(ts, thread, &owned);
    OpenSettings(ts, section);
    char* text = Attr__ReadString(&gAttrReader, key, 0);
    int value;
    if (text) value = strcasecmp(text, "True") == 0;
    else value = 0;
    if (owned) {
        if (section) delete[] section;
        if (key) delete[] key;
    }
    ts_PushInt(ts, thread, value);
}

void Simple__GetFloatSelection(ts_Actor* ts, int thread) {
    float value = 0.0f;
    int ownsSection, ownsKey;
    char* section = ts_PopString(ts, thread, &ownsSection);
    char* key = ts_PopString(ts, thread, &ownsKey);
    OpenSettings(ts, section);
    char* text = Attr__ReadString(&gAttrReader, key, 0);
    if (text) sscanf(text, "%f", &value);
    if (ownsSection && section) delete[] section;
    if (ownsKey && key) delete[] key;
    ts_PushFloat(ts, thread, value);
}

static char emptyString[] = "";

// Pushes a copy of the text on the heap, "" for an empty one and null for none.
void Simple__GetStringAttribute(ts_Actor* ts, int thread) {
    int ownsSection, ownsKey;
    char* section = ts_PopString(ts, thread, &ownsSection);
    char* key = ts_PopString(ts, thread, &ownsKey);
    OpenSettings(ts, section);
    char* text = Attr__ReadString(&gAttrReader, key, 0);
    if (ownsSection && section) delete[] section;
    if (ownsKey && key) delete[] key;
    if (!text) {
        ScriptPushPointer(ts, thread, 0, 0, 0);
    } else if (!*text) {
        ScriptPushPointer(ts, thread, emptyString, 0, 0);
    } else {
        char* copy = (char*)MemAlloc(strlen(text) + 1, 8);
        strcpy(copy, text);
        ScriptPushPointer(ts, thread, copy, 0, 1);
    }
}

void Simple__GetIntSelection(ts_Actor* ts, int thread) {
    int ownsSection, ownsKey;
    char* section = ts_PopString(ts, thread, &ownsSection);
    char* key = ts_PopString(ts, thread, &ownsKey);
    OpenSettings(ts, section);
    int value = Attr__ReadInt(&gAttrReader, key, 0);
    if (ownsSection && section) delete[] section;
    if (ownsKey && key) delete[] key;
    ts_PushInt(ts, thread, value);
}

// Here the key comes first.
void Simple__GetRadioSelection(ts_Actor* ts, int thread) {
    int owned;
    char* key = ts_PopString(ts, thread, &owned);
    char* section = ts_PopString(ts, thread, &owned);
    OpenSettings(ts, section);
    char* text = Attr__ReadString(&gAttrReader, key, 0);
    int value;
    if (text) value = atoi(text);
    else value = 0;
    if (owned) {
        if (section) delete[] section;
        if (key) delete[] key;
    }
    ts_PushInt(ts, thread, value);
}

// World position of a bone of the actor that runs the script.
void Simple__GetBonePosition(ts_Actor* ts, int thread) {
    CActor* self = ts->actorInfo.actor;
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    U8 bone;
    CActor__FindBoneId(self, name, &bone);
    Vec3f pos = CActor__GetBoneStartPos(self, bone);
    ts_PushFloat(ts, thread, pos.x);
    ts_PushFloat(ts, thread, pos.y);
    ts_PushFloat(ts, thread, pos.z);
    if (owned && name) delete[] name;
}

// Arguments: position and heading. Nobody drives the new catapult.
void Catapult__Create(ts_Actor* ts, int thread) {
    Vec3f pos;
    Vec3f* p = &pos;
    p->x = ts_PopFloat(ts, thread);
    p->y = ts_PopFloat(ts, thread);
    p->z = ts_PopFloat(ts, thread);
    float heading = ts_PopFloat(ts, thread);
    CCatapult* catapult = new CCatapult(0, 0, 0, gShadows, gWorld->shadowModel, &gWorld->weapons, p,
                                        heading, -1);
    Cast__AddProtagonist(gActorMgr, catapult);
    catapult->deleteWhenUnlisted = 1;
    ts_PushInt(ts, thread, (int)catapult);
}

void Catapult__ShowWeapon(ts_Actor* ts) { CCatapult__ShowWeapon((CCatapult*)(CActor*)ts->actorInfo.actor); }

void Catapult__LaunchWeapon(ts_Actor* ts) { CCatapult__LaunchWeapon((CCatapult*)(CActor*)ts->actorInfo.actor); }
}

// Asks all avatars; the nearest one to event->pos enters itself. The range that the callers set is no limit.
static inline void SendFindAvatar(ts_Actor* ts, FindNearestEvent* event) {
    CEventDispatcher__Send(&gEvents, EVENT_TO_AVATARS | EVENT_FIND_NEAREST_AVATAR, event, ts->actorInfo.actor, 0);
}
// The number of the script that its animation thread runs.
static inline int GetAction(CActor* actor) { return actor->ts->threads[TS_THREAD_ANIM]->label; }
static inline void PopVec(Vec3f* v, ts_Actor* ts, int thread) {
    v->x = ts_PopFloat(ts, thread);
    v->y = ts_PopFloat(ts, thread);
    v->z = ts_PopFloat(ts, thread);
}

extern "C" {
// Pushes the avatar or null, its position, and the square of its distance.
void GetNearestAvatar(ts_Actor* ts, int thread) {
    FindNearestEvent event;
    event.found = 0;
    event.distanceSq = 100000.0f;
    event.pos = ts->mtx.Pos();
    SendFindAvatar(ts, &event);
    Vec3f pos;
    if (event.found) pos = event.found->pos;
    else pos.Zero();
    ts_PushInt(ts, thread, (int)(CActor*)event.found);
    ts_PushFloat(ts, thread, pos.x);
    ts_PushFloat(ts, thread, pos.y);
    ts_PushFloat(ts, thread, pos.z);
    ts_PushFloat(ts, thread, event.distanceSq);
}

// The angle by which the nearest avatar has to turn to face a point, -pi to pi. Crashes if there is no avatar.
void GetNearestAvatarAngleToPos(ts_Actor* ts, int thread) {
    Vec3f goal;
    PopVec(&goal, ts, thread);
    FindNearestEvent event;
    event.found = 0;
    event.distanceSq = 100000.0f;
    Vec3f v = ts->mtx.Pos();
    Vec3f* p = &v;
    event.pos = *p;
    SendFindAvatar(ts, &event);
    CActor* avatar = event.found;
    *p = avatar->rot.Fwd();
    float yaw = Atan2(v.x, v.z);
    Vec3f* g = &goal;
    float angle = Atan2(g->x - avatar->pos.x, g->z - avatar->pos.z) - yaw;
    ts_PushFloat(ts, thread, WrapPi(angle));
}

// Pushes the action of the nearest avatar with its sub-action in the low byte, 0 without an avatar.
void GetNearestAvatarAction(ts_Actor* ts, int thread) {
    FindNearestEvent event;
    event.found = 0;
    event.distanceSq = 100000.0f;
    event.pos = ts->mtx.Pos();
    SendFindAvatar(ts, &event);
    int action;
    if (event.found) action = GetAction(event.found);
    else action = 0;
    ts_PushInt(ts, thread, action);
}

void GetNearestAvatarSubAction(ts_Actor* ts, int thread) {
    FindNearestEvent event;
    event.found = 0;
    event.distanceSq = 100000.0f;
    event.pos = ts->mtx.Pos();
    SendFindAvatar(ts, &event);
    int action;
    if (event.found) action = GetAction(event.found);
    else action = 0;
    ts_PushInt(ts, thread, (U8)action);
}

void GetNearestAvatarActionNoSubAction(ts_Actor* ts, int thread) {
    FindNearestEvent event;
    event.found = 0;
    event.distanceSq = 100000.0f;
    event.pos = ts->mtx.Pos();
    SendFindAvatar(ts, &event);
    int action;
    if (event.found) action = GetAction(event.found);
    else action = 0;
    ts_PushInt(ts, thread, action & 0xFF00);
}

// Arguments: the name of an actor type and an actor to leave out, or null. The nearest actor of that type which the actor
// of the script can use, for example a pickup that is not taken.
void GetNearestEnvActorByName(ts_Actor* ts, int thread) {
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    CActor* exclude = ts_PopActor(ts, thread, 1);
    CActor* self = ts->actorInfo.actor;
    S32 type = ActorTypeIdFromName(name);
    CActor* nearest = CActorMgr__FindNearestOfTypes(&type, 1, self, exclude, 1);
    if (owned && name) delete[] name;
    ts_PushInt(ts, thread, (int)nearest);
}

void GetNearestEnvActorByNameNoConditions(ts_Actor* ts, int thread) {
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    CActor* exclude = ts_PopActor(ts, thread, 0);
    CActor* self = ts->actorInfo.actor;
    S32 type = ActorTypeIdFromName(name);
    CActor* nearest = CActorMgr__FindNearestOfTypes(&type, 1, self, exclude, 0);
    if (owned && name) delete[] name;
    ts_PushInt(ts, thread, (int)nearest);
}
}
