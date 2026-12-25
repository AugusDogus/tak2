// Manager of the water pools (gSplashes): loads the pools of a level and passes on what happens to one of them.
#include "game/functions.h"
#include "game/camera.h"
#include "game/effect.h"
#include "game/engine.h"
#include "game/files.h"
#include "game/variables.h"
#include "game/water.h"
#include "game/water_waves.h"

enum {
    kMaxWaterPools = 16,             // files waterp%d.var of a level
    kMaxWaterEffects = 16,           // files watere%d.var
    kSectionWaterPools = 0x610
};

// Pool in the level database.
struct WaterPoolRecord {
    char name[0x20];
    char settings[0x20];             // name of the .var file
    F32 textureSize;                 // 0x40, the texture wraps of the settings are for a pool of this size
    Vec3f position;                  // 0x44
    F32 sizeX;                       // 0x50
    F32 unk_54;
    F32 sizeZ;                       // 0x58
    F32 angle;                       // 0x5C
};
SIZE_CHECK(WaterPoolRecord, 0x60);

CSplashMgr* gSplashes;

// Names of the values of CSplashMgr::flags; nothing uses them.
static char gWaterModeNormal[] = "Normal";
static char gWaterModeUpdateOff[] = "Update off";
static char gWaterModeRenderOff[] = "Render off";
static char gWaterModeAllOff[] = "All off";

// Both lists own their elements.
CSplashMgr::CSplashMgr() : pools(8, 8, 1), effects(1, 1, 1) { flags = 0; }

extern "C" {
// Default settings.
void Water__ResetPoolDef(WaterPoolDef* def) { WaterPoolDef__SetDefaults(def); }

// Settings from a .var file.
int Water__LoadPoolDef(const char* directory, const char* name, WaterPoolDef* def)
{
    return Water__ExecutePoolScript(directory, name, def);
}

// Adds a pool made from settings. A water surface with the same name shows its ripples.
WaterPool* Water__AddPool(CSplashMgr* self, WaterPoolDef* def, const char* name)
{
    WaterPool* pool = new WaterPool;
    if (!WaterPool__Init(pool, def, name)) {
        delete pool;
        return 0;
    }
    if (!self->pools.Add(pool)) {
        delete pool;
        return 0;
    }
    strcpy(pool->name, name);
    int id = Water__FindPoolByName(gSplashes, name);
    WaterMesh* surface = Water__FindSurfaceByName(gWater, name);
    if (surface) surface->pool = id;
    pool->id = id;
    return pool;
}

// The same with the settings of a .var file. A pool whose file fails is not deleted.
WaterPool* Water__AddPoolFromFile(CSplashMgr* self, const char* directory, const char* name)
{
    WaterPool* pool = new WaterPool;
    if (!WaterPool__InitFromFile(pool, directory, name)) return 0;
    if (!self->pools.Add(pool)) {
        delete pool;
        return 0;
    }
    pool->name = new char[strlen(name) + 1];
    strcpy(pool->name, name);
    int id = Water__FindPoolByName(gSplashes, name);
    WaterMesh* surface = Water__FindSurfaceByName(gWater, name);
    if (surface) surface->pool = id;
    pool->id = id;
    return pool;
}

// Loads the splash effects and the pools of a level: those in its database, or else those with .var files.
int Water__LoadPools(CSplashMgr* self, char* directory)
{
    char name[0x20];
    char path[0x100];
    int i;
    for (i = 0; i < kMaxWaterEffects; i++) {
        LoadIdleCallback();
        sprintf(name, "watere%d", i);
        Water__JoinPath("var", name, path);
        if (CmdCon__VarFileExists(gConsole, path))
            self->effects.Add(new SpriteEffect(name, "var"));
    }
    DatabaseTable* table = (DatabaseTable*)dblFindSection(kSectionWaterPools, "1000", gDataPath.database, 0);
    if (table) {
        for (unsigned k = 0; k < table->count; k++) {
            LoadIdleCallback();
            WaterPoolRecord* record = (WaterPoolRecord*)dblGetItem(table, k);
            if (record) {
                WaterPoolDef def;
                Water__ResetPoolDef(&def);
                if (Water__LoadPoolDef(directory, record->settings, &def)) {
                    def.position = record->position;
                    def.cellSizeX = record->sizeX;
                    def.cellSizeZ = record->sizeZ;
                    def.angle = record->angle;
                    def.disableVisRegion = 1;
                    float scaleU = def.cellSizeX / record->textureSize;
                    float scaleV = def.cellSizeZ / record->textureSize;
                    for (int j = 0; j < 5; j++) {
                        if (strcmp(def.layers[j].mapType, "DISTORT") != 0) {
                            def.layers[j].uWrap *= scaleU;
                            def.layers[j].vWrap *= scaleV;
                        }
                    }
                    Water__AddPool(gSplashes, &def, record->name);
                }
            }
        }
    } else {
        for (i = 0; i < kMaxWaterPools; i++) {
            LoadIdleCallback();
            sprintf(name, "waterp%d", i);
            Water__JoinPath(directory, name, path);
            if (CmdCon__VarFileExists(gConsole, path)) Water__AddPoolFromFile(self, directory, name);
        }
    }
    return 1;
}

// Frame update of all pools.
void Water__UpdatePools(CSplashMgr* self, CCameraMgr* camera)
{
    float dt = gTime.dt;
    unsigned count = self->pools.Count();
    for (unsigned i = 0; i < count; i++) WaterPool__Update(self->pools.Get(i), dt, camera);
}

// First pool that a segment hits, -1 if there is none. The pools have no current: *flow is set to 0.
int Water__CastSegmentPools(CSplashMgr* self, const Segment* seg, Vec3f* hit, Vec3f* flow)
{
    unsigned count = self->pools.Count();
    for (unsigned i = 0; i < count; i++) {
        if (WaterPool__CastSegment(self->pools.At(i), seg, hit)) {
            if (flow) flow->Zero();
            return i;
        }
    }
    return -1;
}

// The functions named Dropped stand for functions that retail does not have: its linker dropped what nothing calls, but kept their
// constants. The constants are retail's, the code is a guess.
// Level of a pool, -1 if there is none.
float Water__Dropped2(CSplashMgr* self, int pool)
{
    if (pool < 0 || pool >= self->pools.Count()) return -1.0f;
    float level = self->pools.At(pool)->level;
    if (level < 0.0f) level = -level;
    return level;
}

// Something that floats and makes wakes in every pool.
void Water__AddWakeActor(CSplashMgr* self, WaterPoolFloater* floater)
{
    unsigned count = self->pools.Count();
    for (unsigned i = 0; i < count; i++) WaterPool__AddWakeActor(self->pools.Get(i), floater);
}

// Starts a ring at a point of a pool.
void Water__StartRing(CSplashMgr* self, int pool, Vec3f pos)
{
    if (pool >= 0 && pool < gSplashes->pools.Count()) WaterPool__StartRing(self->pools.At(pool), pos);
}

// Shows a splash effect (number of the file watere%d.var) in a pool.
void Water__SpawnSplash(CSplashMgr* self, int effect, int pool, Vec3f* pos, Vec3f* vel)
{
    if (pool >= 0 && pool < gSplashes->pools.Count() && effect >= 0 && effect < self->effects.Count())
        SpriteEffect__Spawn(self->effects.Get(effect), pool, pos, vel);
}

WaterPool* Water__GetPool(CSplashMgr* self, int pool) { return self->pools.At(pool); }

// Number of the pool with this name, or -1.
int Water__FindPoolByName(CSplashMgr* self, const char* name)
{
    int count = self->pools.Count();
    for (int i = 0; i < count; i++) {
        WaterPool* pool = self->pools.At(i);
        if (pool->name && strcmp(pool->name, name) == 0) return i;
    }
    return -1;
}
}
