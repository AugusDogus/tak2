// Script natives of single levels: actors found by name, the River Run woodies, the tower's gunk.
#include "game/functions.h"
#include "game/array.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/files.h"
#include "game/floater.h"
#include "game/menu.h"
#include "game/script.h"
#include "game/world.h"
#include "game/inline/animals.h"

extern "C" {
// Sends EVENT_GO to every actor whose name starts with <name><number>, so 1 also reaches 10.
void Level__EnvActorGoToSet(ts_Actor* ts, int thread) {
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    char number[16];
    int id = ts_PopInt(ts, thread);
    CActor* self = ts->actorInfo.actor;
    sprintf(number, "%d", id);
    int length = strlen(name);
    length += strlen(number);
    char* full = (char*)MemAlloc(length + 1, 8);
    strcpy(full, name);
    strcat(full, number);
    Array<CActor*>* actors = new Array<CActor*>(8, 8);
    int count = CActorMgr__FindSimplesByPrefix(actors, full);
    for (int i = 0; i < count; i++) CEventDispatcher__SendTo(&gEvents, EVENT_TO_ACTORS | EVENT_GO, 0, self, (CActor*)(*actors)[i]);
    if (owned && name) delete[] name;
    if (full) delete[] full;
    if (actors) {
        actors->Clear();
        delete actors;
    }
}

void Level__IsSubStringInNamedPtName(ts_Actor* ts, int thread) {
    char* point = (char*)ts_PopInt(ts, thread);
    int owned;
    char* text = ts_PopString(ts, thread, &owned);
    int same = strncasecmp(point + 0xC, text, strlen(text)) == 0;
    if (owned && text) delete[] text;
    ts_PushInt(ts, thread, same);
}

void Day2__Start() {
    CWorld* world = gWorld;
    CAvatar* avatar = 0;
    if (world->numPlayers) avatar = world->players[0];
    AvatarInteractState__Start(&((AvatarModeInteract*)(AvatarMode*)avatar->modes[AVATAR_MODE_INTERACT])->state, AVATAR_INTERACT_DAY_2);
}

void Day2__LowerBearPlatform() {
    CFloater* log = (CFloater*)CActorMgr__FindSimpleByName("log_017");
    if (log) {
        Vec3f pos = log->CActor::pos;
        Vec3f* p = &pos;
        p->y = p->y - 4.5f;
        log->MoveToPos(p, 1.0f);
    }
}

void RR1LevelEndMenu() {
    CWorld* world = gWorld;
    PauseMenu* menu = world->hud;
    CWorld__SetPaused(world, 1, 0, 1);
    menu->OpenChoice("End of Level", "Restart", "Quit", 0x113, 0x102, (PauseMenu::ResultFunction)PauseMenu__ResultCallback, menu);
}

void RR2_MarkAllWoodiesAsWeak() { CRiverRunWoody__MarkAllAsWeak(); }

void RR2_KillAllWoodies() { CRiverRunWoody__KillAll(); }

void RR2_GetWoodyCount(ts_Actor* ts, int thread) { ts_PushInt(ts, thread, CRiverRunWoody__GetCount(ts)); }

void RRWoody__RespawnOnSpline(ts_Actor* ts, int thread) { CRiverRunWoody__Respawn((CRiverRunWoody*)ts_PopActor(ts, thread, 0)); }

void RR_TakAttak(ts_Actor* ts, int thread) { CRiverRunWoody__AttackAll(ts_PopInt(ts, thread) != 0); }

void IsTakInABarrel(ts_Actor* ts, int thread) {
    int result = 0;
    int level = gWorld->setup->level;
    if (level == LEVEL_ST1RR1 || level == LEVEL_D_KUALIFIER) result = 1;
    ts_PushInt(ts, thread, result);
}

void IsTakInAKayak(ts_Actor* ts, int thread) {
    int result = 0;
    int level = gWorld->setup->level;
    if (level == LEVEL_ST1RR2 || level == LEVEL_ST2RR3 || level == LEVEL_D_KRASHKOURSE) result = 1;
    ts_PushInt(ts, thread, result);
}

void CreateFloatingBarrelBits() {}

void Dinky_ShouldRestartWhenOver(ts_Actor* ts, int thread) { ts_PushInt(ts, thread, 0); }

void Avatar__SetUseEvent(ts_Actor* ts, int thread) {
    CAvatar* avatar = (CAvatar*)ts_PopInt(ts, thread);
    avatar->useEvent = ts_PopInt(ts, thread);
}

// Fills the second array with the script variable ID, modulo 100, of each actor of the first.
void AnmlTmpl__CreateCollLayerList(ts_Actor* ts, int thread) {
    Array<CActor*>* actors = (Array<CActor*>*)ts_PopInt(ts, thread);
    Array<int>* layers = (Array<int>*)ts_PopInt(ts, thread);
    layers->Clear();
    int count = actors->count;
    for (int i = 0; i < count; i++) {
        int layer = ts_GetVarInt((*actors)[i]->ts, TS_THREAD_AI, "ID") % 100;
        layers->Add(layer);
    }
}

void Level__GetEnvActorByBaseNameAndID(ts_Actor* ts, int thread) {
    CActor* actor = 0;
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    char number[16];
    sprintf(number, "%d", ts_PopInt(ts, thread));
    int length = strlen(name);
    length += strlen(number);
    char* full = (char*)MemAlloc(length + 1, 8);
    strcpy(full, name);
    strcat(full, number);
    if (name && strcasecmp(name, "")) actor = CActorMgr__FindSimpleByName(full);
    if (owned && name) delete[] name;
    if (full) delete[] full;
    ts_PushInt(ts, thread, (int)actor);
}

void Level__MoverMoveToPosSeconds(ts_Actor* ts, int thread) {
    CMover* mover = (CMover*)ts_PopInt(ts, thread);
    Vec3f pos;
    Vec3f* p = &pos;
    float seconds = ts_PopFloat(ts, thread);
    p->x = ts_PopFloat(ts, thread);
    p->y = ts_PopFloat(ts, thread);
    p->z = ts_PopFloat(ts, thread);
    mover->gravity = 0.0f;
    CFloater__SetStationary(mover, 0);
    mover->MoveToPos(p, seconds);
}

// Stops a mover that has arrived; the result is whether it is still moving.
void Level__MoverMovingToPos(ts_Actor* ts, int thread) {
    CMover* mover = (CMover*)ts_PopInt(ts, thread);
    int moving = mover->movingToPos;
    if (!moving) {
        CFloater__SetStationary(mover, 1);
        mover->vel = Vec3f(0.0f, 0.0f, 0.0f);
    }
    ts_PushInt(ts, thread, moving);
}
}

// The bones of the gunk on the tower.
static const char* towerGunkBones[42] = {
    "gunk", "gunk1", "gunk2", "gunk3", "gunk4", "gunk5", "gunk6", "gunk7",
    "gunk8", "gunk9", "gunk10", "gunk11", "gunk12", "gunk13", "gunk14", "gunk15",
    "gunk16", "gunk17", "gunk18", "gunk19", "gunk20", "gunk21", "gunk22", "gunk23",
    "gunk24", "gunk25", "gunk26", "gunk27", "gunk28", "gunk29", "gunk30", "gunk31",
    "gunk32", "gunk33", "gunk34", "gunk35", "gunk36", "gunk37", "gunk38", "gunk39",
    "gunk40", "gunk41",
};

static inline const Vec3f& Pos(CActor* actor) { return actor->pos; }
static inline const Mtx33& Rot(CActor* actor) { return actor->rot; }
static inline void GetLocalPos(Vec3f& p, Bone* bone) {
    BoneDef* def = bone->def;
    p.Set(def->bind.m[3][0], def->bind.m[3][1], def->bind.m[3][2]);
}
static inline Bone* TowerBone(CActor* tower, int i) { return (Bone*)CActor__GetBoneByName(tower, towerGunkBones[i]); }
static inline void PushVec(ts_Actor* ts, int thread, Vec3f& p) {
    ts_PushFloat(ts, thread, p.x);
    ts_PushFloat(ts, thread, p.y);
    ts_PushFloat(ts, thread, p.z);
}

extern "C" {
// Finds the visible gunk bone nearest to a point and hides it if it is within range. Arguments: tower, point, square of the range.
// Pushes whether the bone was hidden already, and its place.
// The first bone's distance is taken without the actor's rotation (a bug).
void Planetarium__TowerFindGunkBonePosHide(ts_Actor* ts, int thread) {
    int nearest = 0;
    CActor* tower = ts_PopActor(ts, thread, 0);
    Vec3f p;
    Vec3f from;
    Vec3f d;
    from.x = ts_PopFloat(ts, thread);
    from.y = ts_PopFloat(ts, thread);
    from.z = ts_PopFloat(ts, thread);
    float range = ts_PopFloat(ts, thread);

    GetLocalPos(p, TowerBone(tower, 0));
    p += Pos(tower);
    d = from - p;
    float best = (d * d).Ref().Sum();
    Bone* bone;
    for (int i = 1; i <= 41; i++) {
        bone = TowerBone(tower, i);
        GetLocalPos(p, bone);
        p = p * Rot(tower);
        p += Pos(tower);
        d = from - p;
        float distance = (d * d).Ref().Sum();
        if (distance < best) {
            if (Bone__IsRenderable(bone)) {
                nearest = i;
                best = (d * d).Ref().Sum();
            }
        }
    }
    bone = TowerBone(tower, nearest);
    GetLocalPos(p, bone);
    p = p * Rot(tower);
    p += Pos(tower);
    int hidden = Bone__IsRenderable(bone) ^ 1;
    ts_PushInt(ts, thread, hidden);
    if (!hidden && best < range) Bone__SetVisible(bone, 0);
    PushVec(ts, thread, p);
}

// The same for hidden bones, which it shows again.
void Planetarium__TowerFindGunkBonePosShow(ts_Actor* ts, int thread) {
    int nearest = 0;
    CActor* tower = ts_PopActor(ts, thread, 0);
    Vec3f p;
    Vec3f from;
    Vec3f d;
    from.x = ts_PopFloat(ts, thread);
    from.y = ts_PopFloat(ts, thread);
    from.z = ts_PopFloat(ts, thread);
    float range = ts_PopFloat(ts, thread);

    GetLocalPos(p, TowerBone(tower, 0));
    p += Pos(tower);
    d = from - p;
    float best = (d * d).Ref().Sum();
    Bone* bone;
    for (int i = 1; i <= 41; i++) {
        bone = TowerBone(tower, i);
        GetLocalPos(p, bone);
        p = p * Rot(tower);
        p += Pos(tower);
        d = from - p;
        float distance = (d * d).Ref().Sum();
        if (distance < best) {
            if (!Bone__IsRenderable(bone)) {
                nearest = i;
                best = (d * d).Ref().Sum();
            }
        }
    }
    bone = TowerBone(tower, nearest);
    GetLocalPos(p, bone);
    p = p * Rot(tower);
    p += Pos(tower);
    int hidden = Bone__IsRenderable(bone) ^ 1;
    ts_PushInt(ts, thread, hidden);
    if (hidden && best < range) Bone__SetVisible(bone, 1);
    PushVec(ts, thread, p);
}

void Planetarium__TowerIsAllGunkClear(ts_Actor* ts, int thread) {
    int clear = 1;
    CActor* tower = ts_PopActor(ts, thread, 0);
    for (int i = 0; i < 42; i++) {
        if (Bone__IsRenderable(TowerBone(tower, i)) == 1) {
            clear = 0;
            break;
        }
    }
    ts_PushInt(ts, thread, clear);
}

void Planetarium__TowerHideAllGunk(ts_Actor* ts, int thread) {
    CActor* tower = ts_PopActor(ts, thread, 0);
    for (int i = 0; i < 42; i++) Bone__SetVisible(TowerBone(tower, i), 0);
}
}

static inline CSimple* SpawnMana(Vec3f pos) { return (CSimple*)CPickup__ctorFromKind(::operator new(0x648), 0xD, &pos, -2); }

extern "C" {
// Spawns mana at every point of the level whose name starts with this one.
void Night4__SpawnManaForSectionFromBasename(ts_Actor* ts, int thread) {
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    Array<NamedPoint*>* points = new Array<NamedPoint*>(8, 8);
    int count = 0;
    if (name && strcasecmp(name, "")) count = NamedPoint__FindAllByPrefix(&gDataPath, points, name, 0);
    for (int i = 0; i < count; i++) {
        CSimple* mana = SpawnMana((*points)[i]->pos);
        Flags mask(0x04000012);
        Flags layers;
        Flags all = kLayer1FBFFFFF | kLayer00400000;
        layers = all & mask;
        mana->collisionLayers = layers;
        CSimple__UpdateCollisionMask(mana);
    }
    if (points) {
        points->Clear();
        delete points;
    }
    if (owned && name) delete[] name;
}
}
