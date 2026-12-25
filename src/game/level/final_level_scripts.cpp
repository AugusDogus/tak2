// Script natives of the last levels: target list of the final fight, the spirit eagle, the attacks of Tlaloc, and small
// queries about the avatar and its weapons.
#define OWNS_8002BAB0
#include "game/functions.h"
#include "game/actor.h"
#include "game/array.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/engine.h"
#include "game/entity.h"
#include "game/events.h"
#include "game/floater.h"
#include "game/level.h"
#include "game/missile.h"
#include "game/path.h"
#include "game/script.h"
#include "game/simple.h"
#include "game/sound.h"
#include "game/weapons.h"
#include "game/world.h"

// Entry of the list that the script of the final fight keeps. Only the script knows what the numbers mean.
struct TgaiEntry {
    S32 a, b, c;
    F32 x, y, z;
};
typedef Array<TgaiEntry> TgaiList;

// Weapon numbers
enum {
    kWeaponGroundLightning = 0x66,
    kWeaponGroundPound = 0x67
};

// CGameMgr::guise: the animal spirit that the avatar can call.
enum SpiritAnimal {
    SPIRIT_JAGUAR = 1,
    SPIRIT_DRAGON = 2,
    SPIRIT_PIRANHA = 4,
    SPIRIT_EAGLE = 8
};

enum {
    EVENT_EAGLE_ATTACK = 0x13D,         // the sender is the eagle, the receiver its target
    EVENT_FIND_AIM_TARGET = 0x13E       // data: AimQuery
};

// Data of EVENT_FIND_AIM_TARGET: the nearest enemy inside a cone. The enemies fill in what they find.
struct AimQuery {
    Vec3f pos;
    F32 yaw;
    F32 pitch;
    F32 range;
    F32 bestDistSq;                     // of found, at first the square of the range
    F32 rangeSq;                        // limit for an enemy of a kind that goes before the kind of found
    F32 halfYaw;                        // half of the opening angles
    F32 halfPitch;
    CActor* found;
    S32 useKinds;                       // some kinds of enemies go before others, whatever the distance
};

// Copy of an AvatarRoamTrampoline.
struct TrampolineCopy {
    char base[0x110];
    F32 savedCameraDistance;
    char rest[0x1C];
};
SIZE_CHECK(TrampolineCopy, sizeof(AvatarRoamTrampoline));

extern "C" {
extern S32 lbl_80404E08;                // the final fight runs, set by Tlaloc__FinalFightParams
extern S32 lbl_80405F88;                // random seed
extern const F32 kTwoPi asm("lbl_80406F6C");    // must be const, unlike in math/geom.h

CSimple* CreateActor(const char* type, const char* model, const char*, const char* script, const Vec3f* pos, int visibilitySet, float yaw)
    asm("Simple__CreateFromType");
CMissile* FireMissile(WeaponDef* def, const Mtx33* rot, const Vec3f* pos, const Vec3f* velocity, const Vec3f* spin, CActor* owner,
                      Weapon* weapon, int, CActor* target) asm("ProjectileWeaponDef__FireMissile");
Weapon* CFighter_GetWeapon(CActor* fighter, int weapon) asm("CFighter__SelectWeapon");
int PlaySound3D(const char* name, CActor* actor, float volume, float, int) asm("Sfx__Play3D");
void SetScriptPointer(ts_Actor* ts, int thread, const char* name, void* value) asm("ts_SetVarInt");
}

static inline void SetCarrierDelta(CSimple* actor, const Vec3f& delta) { actor->carrierDelta = delta; }
static inline void SetMass(CRigidBody* body, float mass) {
    body->mass = mass;
    body->invMass = 1.0f / mass;
}
static inline float Sq(float r) { return r * r; }
static inline float Half(float a) { return a * 0.5f; }
static inline float Radians(float deg) { return lbl_80406F88 * deg; }
static inline Vec3f operator/(const Vec3f& v, float s) {
    float inv = 1.0f / s;
    return Vec3f(v.x * inv, v.y * inv, v.z * inv);
}
// PathFollower::HasPath with the test the other way round.
static inline int HasPath(const PathFollower& follower) {
    int has = 0;
    if (follower.path != 0) has = 1;
    return has;
}
static inline void FollowPoints(CFloater* floater, Vec3f* points, int count) {
    PathFollower& follower = *floater;
    PathFollower__SetPathFromPoints(&follower, points, count, 0);
    floater->followingPath = HasPath(follower);
}
static inline void SetPathSpeed(CFloater* floater, float speed) {
    floater->moveSpeed = speed;
    floater->PathFollower_v16(speed);
    floater->PathFollower_v15(speed);
}

extern "C" {
// Pushes a new list.
void Final__TGAIListCreate(ts_Actor* ts, int thread) {
    ts_PushInt(ts, thread, (int)new TgaiList(32, 8));
}

// Arguments: list, then the three integers and the three floats of the new entry.
void Final__TGAIListAdd(ts_Actor* ts, int thread) {
    TgaiList* list = (TgaiList*)ts_PopInt(ts, thread);
    int a = ts_PopInt(ts, thread);
    int b = ts_PopInt(ts, thread);
    int c = ts_PopInt(ts, thread);
    float x = ts_PopFloat(ts, thread);
    float y = ts_PopFloat(ts, thread);
    float z = ts_PopFloat(ts, thread);
    TgaiEntry entry;
    entry.a = a;
    entry.b = b;
    entry.c = c;
    entry.x = x;
    entry.y = y;
    entry.z = z;
    list->Add(entry);
}

// Arguments: list, index, which wraps around at both ends. Pushes the six values of the entry.
void Final__TGAIListGet(ts_Actor* ts, int thread) {
    TgaiList* list = (TgaiList*)ts_PopInt(ts, thread);
    TgaiEntry& entry = list->At(ts_PopInt(ts, thread));
    ts_PushInt(ts, thread, entry.a);
    ts_PushInt(ts, thread, entry.b);
    ts_PushInt(ts, thread, entry.c);
    ts_PushFloat(ts, thread, entry.x);
    ts_PushFloat(ts, thread, entry.y);
    ts_PushFloat(ts, thread, entry.z);
}

void Final__TGAIListDestroy(ts_Actor* ts, int thread) {
    TgaiList* list = (TgaiList*)ts_PopInt(ts, thread);
    if (list) {
        list->Clear();
        delete list;
    }
}

// Pushes the number of the weapon that the avatar holds, 0x5B to 0x5D, or -1.
void Final__AvatarGetHeldWeapon(ts_Actor* ts, int thread) {
    int weapon;
    switch (gWorld->GetPlayer(0)->unk_6374) {
    case 3: weapon = 0x5B; break;
    case 4: weapon = 0x5C; break;
    case 5: weapon = 0x5D; break;
    default: weapon = -1; break;
    }
    ts_PushInt(ts, thread, weapon);
}

void Missile__GetWeaponID(ts_Actor* ts, int thread) {
    CMissile* missile = (CMissile*)ts_PopActor(ts, thread, 0);
    ts_PushInt(ts, thread, missile->weapon->def->type);
}

// The next missile does not hit this actor: it counts as its owner.
void Missile__OverrideNextIgnoreActor(ts_Actor* ts, int thread) {
    lbl_80404F7C = ts_PopActor(ts, thread, 0);
}

// Arguments: actor, name of the string variable that receives the name of its model. Never frees the variable name.
void Simple__GetModelName(ts_Actor* ts, int thread) {
    CSimple* actor = (CSimple*)ts_PopActor(ts, thread, 0);
    int owned = 0;
    char* variable = ts_PopString(ts, thread, &owned);
    U8 flags = ts->threads[TS_THREAD_AI]->flags;
    ts->threads[TS_THREAD_AI]->flags |= TS_STARTED;
    Script__SetStringVariable(ts, TS_THREAD_AI, variable, actor->modelName);
    ts->threads[TS_THREAD_AI]->flags = flags;
}

// Raises the follow camera of the first player to a height of 5. The original saves the default height in a copy of the
// trampoline state, where it is lost.
void Avatar__SetTrampBounceCamera() {
    CAvatar* avatar = gWorld->GetPlayer(0);
    avatar->tripFlags |= 2;
    FollowCamera* camera = (FollowCamera*)CameraList__Find(&avatar->camera->stack, kFollowCam);
    TrampolineCopy trampoline;
    AvatarRoamTrampoline__CopyConstruct(&trampoline, &((AvatarModeRoam*)avatar->modes[AVATAR_MODE_ROAM])->trampoline);
    trampoline.savedCameraDistance = camera->defaultHeight;
    FollowCamera__SetHeight(camera, 0, 5.0f);
}

// Moves the second point of the eagle's path to 0.2 above its target when the target has moved.
// Pushes 2 when the eagle has come to that point, 1 when it is less than 0.37 seconds away, else 0.
void Eagle__AdjustPath(ts_Actor* ts, int thread) {
    Vec3f up;
    Vec3f* u = &up;
    CActor* target = ts_PopActor(ts, thread, 0);
    CFloater& self = *(CFloater*)ts->actorInfo.actor;
    PathFollower& follower = self;
    BezierPath* path = (BezierPath*)follower.path;
    Vec3f* point = &path->points[1];
    up.x = 0.0f;
    u->z = 0.0f;
    u->y = 1.0f;
    Vec3f aim;
    CEnemy__GetAimPoint(target, &aim);
    Vec3f d = *point - aim;
    if (d.Length() > 0.001f) {
        *point = aim + *u * 0.2f;
        SplinePath__BuildSegments(path);
        BezierPath__MeasureSegments(path);
    }
    int result = 0;
    float distance = follower.distance;
    float length = path->segments[0].length;
    if (distance + 0.1f > length) result = 2;
    else if (__builtin_fabsf(length - distance) < follower.speed * 0.37037036f) result = 1;
    ts_PushInt(ts, thread, result);
}

// Attaches an actor to a bone of the eagle by its aim point. Arguments: actor, name of the bone.
void Eagle__DirectionalAttachActor(ts_Actor* ts, int thread) {
    CSimple* actor = (CSimple*)ts_PopActor(ts, thread, 0);
    CActor* self = ts->actorInfo.actor;
    int owned;
    char* boneName = ts_PopString(ts, thread, &owned);
    U8 bone;
    CActor__GetBoneMatrix(self, boneName, &bone);
    Vec3f aim;
    CEnemy__GetAimPoint(actor, &aim);
    SetCarrierDelta(actor, actor->pos - aim);
    CSimple__SetCarrier(actor, self, bone, 1.0f);
    if (owned && boneName) delete[] boneName;
}

// Sends a spirit eagle at the enemy before the camera, up to 30 away in a cone of 80 by 50 degrees, or at a point 20
// ahead of the avatar if there is none. The eagle comes from a random side and flies off on the other one.
void Eagle__Create() {
    CAvatar* avatar = gWorld->GetPlayer(0);
    AimQuery query;
    query.pos = avatar->pos;
    query.useKinds = 1;
    query.found = 0;
    query.range = 30.0f;
    query.bestDistSq = Sq(30.0f);
    query.rangeSq = Sq(30.0f);
    query.yaw = Atan2(-gCameraMgr->rot.m[6], -gCameraMgr->rot.m[8]);
    query.pitch = 0.0f;
    query.halfYaw = Half(Radians(80.0f));
    query.halfPitch = Half(Radians(50.0f));
    Vec3f start;
    Vec3f aim;
    Vec3f end;
    CEventDispatcher__SendToAll(&gEvents, EVENT_TO_ACTORS | EVENT_FIND_AIM_TARGET, &query, 0);
    CActor* target = query.found;
    if (target) {
        CEnemy__GetAimPoint(target, &aim);
    } else {
        float yaw = Atan2(-gCameraMgr->rot.m[6], -gCameraMgr->rot.m[8]);
        Mtx33 heading;
        heading.SetRotY(yaw);
        Vec3f ahead;
        ZeroVec(ahead);
        SetZ(ahead, 1.0f);
        aim = avatar->pos + ahead * heading * 20.0f;
        aim.y = Y(avatar->pos) + 4.0f;
    }
    Vec3f unused = aim - avatar->pos;
    Vec3f up;
    ZeroVec(up);
    SetY(up, 1.0f);
    Vec3f side;
    ZeroVec(side);
    SetZ(side, 1.0f);
    float angle = RandRange(&lbl_80405F88, 0.0f, kTwoPi);
    Mtx33 turn;
    turn.SetRotY(angle);
    side = side * turn;
    if (target) {
        start = aim + side * 20.0f + up * 6.0f;
        end = aim + -side * 15.0f + up * 4.0f;
    } else {
        start = aim + side * 20.0f + up * 6.0f / 2.0f;
        end = aim + -side * 15.0f;
    }
    CFloater* eagle = (CFloater*)CreateActor("SpiritEagle", "SpiritEagle", "", "environ\\spiriteagle\\spiriteagle.adb", &start, -1, 0.0f);
    CSimple__SetAlpha(eagle, 0.0f);
    CSimple__AlphaToTarget(eagle, 0.7f, 1.5f, 0);
    eagle->excludeMask.v = kLayerAll.v;
    CSimple__RotateToFaceTarget(eagle, &aim, 0.0f, 0.0f);
    CSimple__RunAIScript(eagle);
    PlaySound3D("eagle_screach", eagle, 1.0f, 0.0f, 0);
    if (target) CEventDispatcher__SendTo(&gEvents, EVENT_TO_ACTORS | EVENT_EAGLE_ATTACK, 0, eagle, target);
    // The path goes through points 0, 3 and 6; the others are the handles of the curves between them.
    Vec3f path[7];
    memset(path, 0, sizeof(path));
    path[0] = start;
    path[1] = side * -5.0f + start;
    path[2] = side * 10.0f + aim;
    path[3] = aim + up * 0.2f;
    path[4] = side * -3.75f + aim;
    path[5] = side * 7.5f + end;
    path[6] = end;
    FollowPoints(eagle, path, 7);
    SetPathSpeed(eagle, 20.0f);
    SetScriptPointer(eagle->ts, TS_THREAD_AI, "pTarget", target);
}

// Pushes 0 if the check is asked for (second argument) and the actor is saved with its state, else 1.
void Eagle__RestoreSelfAndTarget(ts_Actor* ts, int thread) {
    CActor* actor = ts_PopActor(ts, thread, 0);
    int check = ts_PopInt(ts, thread) != 0;
    int restore = 1;
    if (check) {
        U32 saved = actor->saveKey & SAVE_GAME_STATE;
        restore = saved == 0;
    }
    ts_PushInt(ts, thread, restore);
}

void Avatar__StopSpiritAttack() {
    CAvatar* avatar = gWorld->GetPlayer(0);
    switch (gGame->guise) {
    case 0: break;
    case SPIRIT_DRAGON: CAvatar__StopDragonAttack((char*)avatar); break;
    case SPIRIT_PIRANHA: CAvatar__StopPiranhaAttack((char*)avatar); break;
    case SPIRIT_EAGLE: CAvatar__StopEagleAttack((char*)avatar); break;
    }
}

// Arguments: actor, alpha, seconds to get there, whether the actor is removed then.
void Simple__OtherSimpleAlphaToTarget(ts_Actor* ts, int thread) {
    CActor* actor = ts_PopActor(ts, thread, 0);
    float alpha = ts_PopFloat(ts, thread);
    float seconds = ts_PopFloat(ts, thread);
    int die = ts_PopInt(ts, thread) != 0;
    CSimple__AlphaToTarget(actor, alpha, seconds, die);
}

void FakeCredits__Roll() {
    ScrollingBanner__Start(&gWorld->banner);
}

// Fires a slow missile straight up from a point. Arguments: fighter that owns it, position.
void Tlaloc__FireGroundLightning(ts_Actor* ts, int thread) {
    Vec3f pos;
    Mtx33 rot;
    Vec3f spin;
    Vec3f velocity;
    Vec3f* v = &velocity;
    CActor* fighter = ts_PopActor(ts, thread, 0);
    CActor* target = 0;
    float x = ts_PopFloat(ts, thread);
    float y = ts_PopFloat(ts, thread);
    float z = ts_PopFloat(ts, thread);
    rot.SetIdentity();
    spin.x = 0.0f;
    spin.y = 0.0f;
    spin.z = 0.0f;
    v->x = 0.0f;
    v->y = 13.0f;
    v->z = 0.0f;
    CFighter__AddWeapon(fighter, kWeaponGroundLightning);
    Weapon* weapon = CFighter_GetWeapon(fighter, kWeaponGroundLightning);
    WeaponDef* def = weapon->def;
    pos.Set(x, y, z);
    CMissile* missile = FireMissile(def, &rot, &pos, v, &spin, fighter, weapon, 0, target);
    if (missile) {
        missile->target = target;
        SetMass(missile, 0.1f);
    }
}

// Blast with a radius of 20 around an actor, and a camera shake.
void Tlaloc__GroundPound(ts_Actor* ts, int thread) {
    CActor* actor = ts_PopActor(ts, thread, 0);
    BlastEvent blast;
    blast.kind = 2;
    blast.owner = kWeaponGroundPound;
    blast.pos = actor->pos;
    blast.innerRadius = 10.0f;
    float radius = 20.0f;
    blast.radius = radius;
    blast.power = 0.5f;
    CEventDispatcher__SendToAll(&gEvents, EVENT_TO_LEVEL | EVENT_TO_ACTORS | EVENT_TO_AVATARS | EVENT_BLAST, &blast, actor);
    Vec3f pos = actor->pos;
    CCameraMgr__ShakeFrom(0.6f, 0.25f, radius, 3.0f, 15.0f, gCameraMgr, &pos);
}

// Pushes whether the avatar carries the dream shaker: in the levels from the moon juju to the fortress, and in the
// last one until the final fight.
void Avatar__IsDreamShaker(ts_Actor* ts, int thread) {
    int has;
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
        has = 1;
        break;
    case LEVEL_FINAL:
        has = lbl_80404E08 == 0;
        break;
    default:
        has = 0;
        break;
    }
    ts_PushInt(ts, thread, has);
}

void Tlaloc__FinalFightParams(ts_Actor* ts, int thread) {
    lbl_80404E08 = ts_PopInt(ts, thread) != 0;
}

// Lets an avatar that lies on the ground stand up.
void Avatar__ExitProne(ts_Actor* ts, int thread) {
    CAvatar* avatar = (CAvatar*)ts_PopActor(ts, thread, 0);
    if (avatar->mode == AVATAR_MODE_ROAM) {
        AvatarMode** modes = avatar->modes;
        if (AvatarModeRoam__GetStateId(modes[AVATAR_MODE_ROAM]) == AVATAR_ROAM_WALL_SPLAT) AvatarModeRoam__StartStandard(modes[AVATAR_MODE_ROAM]);
    }
}

// Arguments: avatar, attack. Attack 0 needs a power level above 6, attack 1 one above 3. Both need an inventory that
// passes AvatarInventory__WantsPower, and the script flag 0x40000, which is set when the juju for the attack has been taken.
void IsJujuAttackAvailable(ts_Actor* ts, int thread) {
    CAvatar* avatar = (CAvatar*)ts_PopActor(ts, thread, 0);
    int available;
    switch (ts_PopInt(ts, thread)) {
    case 0:
        if (avatar->powerLevel <= 6) goto no;
        break;
    case 1:
        if (avatar->powerLevel <= 3) goto no;
        break;
    default:
        goto no;
    }
    if (AvatarInventory__WantsPower(avatar->inventory) == 0) goto no;
    available = 1;
    if (!(avatar->ts->scriptFlags & 0x40000)) {
    no:
        available = 0;
    }
    ts_PushInt(ts, thread, available);
}

// Does nothing in the Dinky games.
void Avatar__PlayVoiceOver(ts_Actor* ts, int thread) {
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    if (!(gLevels[gWorld->setup->level].flags & LEVEL_DINKY_GAME)) VoiceOverDB__Play(&gVoiceOver, name, 0);
    if (owned && name) delete[] name;
}
}
