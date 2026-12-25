// The actors of a level: the table of actor types, the factory, and the environment, which loads the level file (.env).
#define OWNS_80086B0C
#include "game/functions.h"
#include "game/actor_types.h"
#include "game/array.h"
#include "game/devices.h"
#include "game/floater.h"
#include "game/pickups.h"
#include "game/script.h"
#include "game/simple.h"
#include "game/variables.h"
#include "game/world.h"

// Reader of the level settings, a list of values without names: a setting is found by its position alone.
struct AttribReader {
    GP(char) pos;               // next value, 0 without a level file
    GP(char) start;
    S32 unk_08;                 // 0 while the passes read, no reader is known
    S32 unk_0C;

    int IsOpen() const { return pos != 0; }
    char* Pos() const { return pos; }
};

// The actor reads its settings in four passes: when it is created, for its AI script, when that starts, and when all others exist.
enum { kNumSettingsPasses = 4 };

struct EnvironmentActor {
    GP(CSimple) actor;
    GP(char) settings[kNumSettingsPasses];          // 0x04, what each pass read, in the level file
    S32 settingsSize[kNumSettingsPasses];           // 0x14, bytes
};
SIZE_CHECK(EnvironmentActor, 0x24);

// CWorld::environment
struct Environment {
    GP(Array<EnvironmentActor>) actors;
    S32 loaded;

    Environment();
    ~Environment();
};
SIZE_CHECK(Environment, 0x8);

extern "C" {
extern AttribReader gAttrReader;
extern S32 lbl_8040706C;                // CProtagonist::pushHint: 1
extern char lbl_803BF66C[16];           // "ENV:" and the type of the actor that was created last

// Without the varargs flag of memcpy in game/array.h.
void* CopyBytes(void* to, const void* from, unsigned size) asm("memcpy");

ActorTypeInfo* FindActorTypeInfo(const char* name);
int ActorTypeIdFromName(const char* name);
Flags fn_80087624(const char* name);
CSimple* CreateActorByTypeName(const char* name);
void fn_80088368(Environment* self, CSimple* actor);
int Environment__InitializeTypeProperties(const char* name, int, int);
void fn_80088748(SplashSpawner* self, int level, int unused);

// Row of the type table, 0 for an unknown name. The first call sorts the table by name.
ActorTypeInfo* FindActorTypeInfo(const char* name)
{
    if (!lbl_80404FA8) {
        lbl_80404FA8 = kNumActorTypeNames;
        lbl_80404FAC = 1;
        do lbl_80404FAC = lbl_80404FAC + lbl_80404FAC;
        while (lbl_80404FAC - 1 < lbl_80404FA8);
        lbl_80404FAC = lbl_80404FAC / 2 - 1;
        for (int i = 0; i < lbl_80404FA8; i++) {
            int at = 0;
            while (at < i && strcasecmp(lbl_80374730[i].name, lbl_803BF238[at]->name) > 0) at++;
            for (int k = i - 1; k >= at; k--) lbl_803BF238[k + 1] = lbl_803BF238[k];
            lbl_803BF238[at] = &lbl_80374730[i];
        }
    }
    int pos = lbl_80404FAC;
    int step = pos + 1;
    while (step) {
        step /= 2;
        if (pos < lbl_80404FA8) {
            int order = strcasecmp(name, lbl_803BF238[pos]->name);
            if (order == 0) return lbl_803BF238[pos];
            if (!(order < 0)) {
                pos += step;
                continue;
            }
        }
        pos -= step;
    }
    return 0;
}

// ActorType, -1 for an unknown name.
int ActorTypeIdFromName(const char* name)
{
    ActorTypeInfo* info = FindActorTypeInfo(name);
    if (info) return info->type;
    return -1;
}

// First name of the type, 0 for an unknown one.
const char* ActorTypeNameFromId(int type)
{
    ActorTypeInfo* info = lbl_80374730;
    for (int i = 0; i < kNumActorTypeNames; i++, info++)
        if (info->type == type) return info->name;
    return 0;
}

// Layers that an actor of this type is in (CStageEntity::category).
Flags fn_80087624(const char* name)
{
    ActorTypeInfo* info = FindActorTypeInfo(name);
    if (info) return Flags(info->category);
    return kLayerNone;
}

// Creates an actor by the name of its type. 0 for an unknown name and for the types without a class.
CSimple* CreateActorByTypeName(const char* name)
{
    ActorTypeInfo* info = FindActorTypeInfo(name);
    if (!info) {
        CmdCon__PrintNotify(gConsole, "!!!!! InitializeEnvironment: Unknown entity type: \"%s\" <<<<<<<<<<<<<<<<<<<<<<<<<\n", name);
        return 0;
    }
    strcpy(lbl_803BF66C, "ENV:");
    CSimple* actor = 0;
    strncat(lbl_803BF66C, name, sizeof(lbl_803BF66C) - 1 - strlen(lbl_803BF66C));
    switch (info->actorClass) {
    case ACTOR_CLASS_SIMPLE: actor = new CSimple; break;
    case ACTOR_CLASS_FLOATER: actor = new CFloater; break;
    case ACTOR_CLASS_MOVER: actor = new CMover; break;
    case ACTOR_CLASS_TEETER: actor = new CTeeter; break;
    case ACTOR_CLASS_TRAMPOLINE: actor = new CTrampoline; break;
    case ACTOR_CLASS_PICKUP: actor = new CPickup; break;
    case ACTOR_CLASS_ROPE: actor = new CRope; break;
    case ACTOR_CLASS_PLANT: actor = new CPlant; break;
    case ACTOR_CLASS_FIGHTER: actor = new CFighter; break;
    case ACTOR_CLASS_DEVICE: actor = new CDevice; break;
    case ACTOR_CLASS_TRIGGER_BOX: actor = new CTriggerBox; break;
    case ACTOR_CLASS_EXPLODER: actor = new CExploder; break;
    case ACTOR_CLASS_VOL_TRIGGER: actor = new CVolTrigger; break;
    case ACTOR_CLASS_ZIPLINE: actor = new CZipline; break;
    case ACTOR_CLASS_SUSPENSION_BRIDGE: actor = new CSuspensionBridge; break;
    case ACTOR_CLASS_ENEMY: actor = new CEnemy; break;
    case ACTOR_CLASS_BEE_SWARM: actor = new CBeeSwarm; break;
    case ACTOR_CLASS_TIPPY_DISC: actor = new CTippyDisc; break;
    case ACTOR_CLASS_RIVER_RUN_WOODY: actor = new CRiverRunWoody; break;
    case ACTOR_CLASS_RIVER_FLOATER: actor = new CRiverFloater; break;
    case ACTOR_CLASS_POWER_CANNON: actor = new CPowerCannon; break;
    case ACTOR_CLASS_NUTCRACKER: actor = new CNutcracker; break;
    case ACTOR_CLASS_NONE: break;
    default: break;
    }
    if (actor) {
        fn_8020206C((char*)actor, name);
        actor->actorType = info->type;
        Flags layers(info->layers);
        actor->collisionLayers = layers.Only(kLayer1FBFFFFF.Plus(kLayer00400000));
        CSimple_UpdateCollisionMask(actor);
    }
    return actor;
}
}

Environment::Environment() { actors = 0; }

Environment::~Environment() { delete actors; }

extern "C" {
static inline int IsNull(void* p) { return p == 0; }

// Creates all actors of a level and takes them through the passes. Those that the current phase of the game does not have
// are removed at the end. Returns 0 if there is no level file.
int fn_80087A0C(Environment* self, char* level)
{
    CSimple* actor;
    int i;
    self->actors = new Array<EnvironmentActor>(128);
    if (!fn_801E1C78((char*)&gAttrReader, level)) return 0;
    self->loaded = gAttrReader.IsOpen();
    int phase = CPersistentData_GetInt((char*)&gGame->persistentData, "phase");

    gAttrReader.unk_08 = 0;
    char* name = fn_801E1D38((char*)&gAttrReader);
    if (name) {
        do {
            LoadIdleCallback();
            if (!Environment__InitializeTypeProperties(name, 0, 0)) {
                EnvironmentActor entry;
                entry.settings[0] = name;
                actor = CreateActorByTypeName(name);
                if (actor) {
                    fn_801E1DDC(&gAttrReader, actor);
                    int created = actor->Simple_v45();
                    actor->category |= fn_80087624(name);
                    if (created) {
                        entry.actor = actor;
                        entry.settingsSize[0] = gAttrReader.pos - entry.settings[0];
                        self->actors->Add(entry);
                    } else {
                        delete actor;
                    }
                }
            }
            name = PropertyStream__ReadEnvName(&gAttrReader);
        } while (!IsNull(name));
    }
    gAttrReader.unk_08 = 1;
    fn_801E1C98(&gAttrReader);
    for (i = 0; i < self->actors->Count(); i++) fn_80088368(self, self->actors->At(i).actor);

    gAttrReader.unk_08 = 0;
    for (i = 0; i < self->actors->Count(); i++) {
        LoadIdleCallback();
        actor = self->actors->At(i).actor;
        self->actors->At(i).settings[1] = gAttrReader.Pos();
        fn_8020496C((char*)actor, 0);
        if (actor->ts->threads[TS_THREAD_AI]) {
            actor->ts->threads[TS_THREAD_AI]->flags |= TS_STARTED;
            fn_80204A28(actor);
            actor->ts->threads[TS_THREAD_AI]->flags &= ~TS_STARTED;
        }
        self->actors->At(i).settingsSize[1] = gAttrReader.Pos() - self->actors->At(i).settings[1];
    }

    gAttrReader.unk_08 = 0;
    for (i = 0; i < self->actors->Count(); i++) {
        LoadIdleCallback();
        actor = self->actors->At(i).actor;
        self->actors->At(i).settings[2] = gAttrReader.Pos();
        if (actor->ts->threads[TS_THREAD_AI]) fn_80204A04(actor);
        self->actors->At(i).settingsSize[2] = gAttrReader.Pos() - self->actors->At(i).settings[2];
    }

    gAttrReader.unk_08 = 0;
    for (i = 0; i < self->actors->Count(); i++) {
        LoadIdleCallback();
        actor = self->actors->At(i).actor;
        self->actors->At(i).settings[3] = gAttrReader.Pos();
        actor->Simple_v46();
        self->actors->At(i).settingsSize[3] = gAttrReader.Pos() - self->actors->At(i).settings[3];
    }
    gAttrReader.unk_08 = 1;
    PropertyStream__Close((int*)&gAttrReader, level);

    for (i = 0; i < self->actors->Count(); i++) {
        LoadIdleCallback();
        actor = self->actors->At(i).actor;
        if (!actor->phaseEnabled[phase]) {
            delete actor;
            self->actors->RemoveAt(i);
            i--;
        }
    }
    // An alligator that leaps out of the water needs the splashes.
    for (i = 0; i < self->actors->Count(); i++) {
        LoadIdleCallback();
        actor = self->actors->At(i).actor;
        if (actor->actorType == ACTOR_GATOR && ts_GetVarInt(actor->ts, TS_THREAD_AI, "bLeaper") == 1) {
            fn_80088748(gWorld->splashes, CGameMgr_FindLevel(gGame, level), 1);
            break;
        }
    }
    return 1;
}

// Sets the type of an actor from its name. Chickens are pushed in another way than the rest.
void fn_80088368(Environment*, CSimple* actor)
{
    int type = ActorTypeIdFromName(actor->name);
    actor->actorType = type;
    if (type == ACTOR_CHICKEN) actor->pushHint = lbl_8040706C;
}

// Index of an actor, -1 if it is not from the level file.
int fn_800883AC(Environment* self, CSimple* actor)
{
    for (int i = 0; i < self->actors->Count(); i++)
        if (actor == self->actors->Get(i).actor) return i;
    return -1;
}

// Bytes that fn_80088498 copies.
int fn_80088418(Environment* self, int index)
{
    if (index == -1 || !self->loaded) return 0;
    EnvironmentActor& entry = self->actors->At(index);
    int size = 0;
    for (int i = 0; i < kNumSettingsPasses; i++) size += entry.settingsSize[i];
    return size;
}

// Copies the settings of an actor in the order of the passes, for the save game. fn_8008855C creates the actor from them.
int fn_80088498(Environment* self, int index, char* out)
{
    if (index == -1 || !self->loaded) return 0;
    EnvironmentActor& entry = self->actors->At(index);
    int size = 0;
    for (int i = 0; i < kNumSettingsPasses; i++) {
        if (entry.settingsSize[i]) {
            CopyBytes(out, entry.settings[i], entry.settingsSize[i]);
            out += entry.settingsSize[i];
        }
        size += entry.settingsSize[i];
    }
    return size;
}

// Creates one actor from settings that fn_80088498 copied.
CSimple* fn_8008855C(Environment* self, char* settings, int)
{
    fn_801E1D20((char*)&gAttrReader, (int)settings);
    char* name = Attr_ReadString((char*)&gAttrReader, 0, 0);
    CSimple* actor = CreateActorByTypeName(name);
    if (!actor) return 0;
    actor->hasAttributes = 1;
    if (!actor->Simple_v45()) {
        delete actor;
        fn_801E1D20((char*)&gAttrReader, 0);
        return 0;
    }
    Flags category = fn_80087624(name);
    actor->category |= category;
    fn_80088368(self, actor);
    fn_8020496C((char*)actor, 0);
    ts_Thread* thread = actor->ts->threads[TS_THREAD_AI];
    if (thread) {
        thread->flags |= TS_STARTED;
        fn_80204A28(actor);
        actor->ts->threads[TS_THREAD_AI]->flags &= ~TS_STARTED;
        if (actor->ts->threads[TS_THREAD_AI]) fn_80204A04(actor);
    }
    actor->Simple_v46();
    fn_801E1D20((char*)&gAttrReader, 0);
    return actor;
}

// Forgets the actors, which belong to the actor manager.
void Environment__ClearEntityList(Environment* self)
{
    if (self->actors) {
        delete self->actors;
        self->actors = 0;
    }
}

// Called in every frame.
void fn_80088718(Environment*) {}
}
