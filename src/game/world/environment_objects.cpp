// Objects of the level file that are not actors: water, sounds, start positions and wind. Each stands at an instance of the
// level and reads the name of it first, then its settings.
#include "game/functions.h"
#include "math/geom.h"
#include "game/files.h"
#include "game/model.h"
#include "game/water.h"
#include "game/world.h"

struct EnvironmentObjectType {
    GP(const char) name;
    GFN(void, load, ());
};
SIZE_CHECK(EnvironmentObjectType, 0x8);

static EnvironmentObjectType gEnvironmentObjectTypes[] = {
    { "SoundEmitter", SoundEmitter__InitializeFromProperties },
    { "SoundField", EnvLoad_SoundField },
    { "StartPos", EnvLoad_StartPos },
    { "Water", EnvLoad_Water },
    { "GlobalWind", EnvLoad_GlobalWind },
    { "WindGust", EnvLoad_WindGust },
    { "VortexWind", VortexWind__InitializeFromProperties }
};
enum { kNumEnvironmentObjectTypes = sizeof(gEnvironmentObjectTypes) / sizeof(gEnvironmentObjectTypes[0]) };

// A macro: as an inline function it changes the code of EnvLoad_GlobalWind.
#define READ_FLOAT(key) Attr__ReadFloat(&gAttrReader, key, "unsupported_key")

static inline Instance* FindInstance(char* name) { return LoadContext__FindInstanceByName(&gDataPath, name, 0, 0); }

extern "C" {
// Reads one object if name is the name of a type in the table. Returns 0 if it is not, then it is an actor.
int Environment__LoadObject(const char* name, int, int)
{
    EnvironmentObjectType* found = 0;
    EnvironmentObjectType* type = gEnvironmentObjectTypes;
    EnvironmentObjectType* end = type + kNumEnvironmentObjectTypes;
    // The addresses are compared as signed numbers.
    for (; (int)type < (int)end; type++)
        if (strcasecmp(type->name, name) == 0) {
            found = type;
            break;
        }
    int known;
    if (found) {
        found->load();
        known = 1;
    } else
        known = 0;
    return known;
}

// A water pool that fills the box of its instance. Its other settings are in the file varFile of the level directory. The
// textures repeat every `wrap` metres, apart from the layers that distort.
void EnvLoad_Water()
{
    char* name = PropertyStream__ReadInstanceName(&gAttrReader);
    if (!name) return;
    Instance* instance = FindInstance(name);
    if (!instance) return;
    char* poolName = instance->info->name;
    Aabb& box = instance->box;
    char* file = Attr__ReadString(&gAttrReader, "varFile", "unsupported_key");
    float wrap = READ_FLOAT("wrap");
    WaterPoolDef def;
    char path[256];
    Water__ResetPoolDef(&def);
    strcpy(path, "worlds\\");
    strcat(path, CWorld__GetLevelDir(gWorld));
    strcat(path, "\\");
    if (!Water__LoadPoolDef(path, file, &def)) return;
    def.position.x = box.Lo().x;
    def.position.y = (box.Hi().y + box.Lo().y) * 0.5f;
    def.position.z = box.Lo().z;
    def.cellSizeX = box.Hi().x - box.Lo().x;
    def.cellSizeZ = box.Hi().z - box.Lo().z;
    def.angle = 0.0f;
    float uWrap = def.cellSizeX / wrap;
    float vWrap = def.cellSizeZ / wrap;
    for (int i = 0; i < 5; i++) {
        if (strcmp(def.layers[i].mapType, "DISTORT")) {
            def.layers[i].uWrap = def.layers[i].uWrap * uWrap;
            def.layers[i].vWrap = def.layers[i].vWrap * vWrap;
        }
    }
    Water__AddPool(gSplashes, &def, poolName);
}

// No longer makes a sound: it only reads its settings and prints a warning.
void SoundEmitter__InitializeFromProperties()
{
    char* name = PropertyStream__ReadInstanceName(&gAttrReader);
    if (!name) return;
    Instance* instance = FindInstance(name);
    if (!instance) return;
    char* sound = Attr__ReadString(&gAttrReader, "soundName", "unsupported_key");
    READ_FLOAT("distanceNoVolume");
    READ_FLOAT("soundVolume");
    Sound__GetEnvPlayer();
    volatile Vec3f origin(0.0f, 0.0f, 0.0f);
    volatile Vec3f pos = instance->mtx.Transform((Vec3f&)origin);
    if (sound && *sound) DebugPrintf("Obsolete sound emitter used %s\n", sound);
}

// Does nothing with its instance.
void EnvLoad_SoundField()
{
    char* name = PropertyStream__ReadInstanceName(&gAttrReader);
    if (name) FindInstance(name);
}

// Where a player starts: the place of the instance and the heading of its z axis. The setting avatarID is the player.
void EnvLoad_StartPos()
{
    char* name = PropertyStream__ReadInstanceName(&gAttrReader);
    if (name == 0) return;
    Instance* instance = FindInstance(name);
    if (instance == 0) return;
    Vec3f origin(0.0f, 0.0f, 0.0f);
    Vec3f dir;
    Vec3f forward(0.0f, 0.0f, 1.0f);
    Mtx44& mtx = instance->mtx;
    Vec3f pos = mtx.TransformOnce(origin);
    dir = mtx.Fwd();
    SetY(dir, 0.0f);
    if (LenSq(dir) < 0.00001f) dir.Set(0.0f, 0.0f, 1.0f);
    NormFast(dir);
    int player = Attr__ReadInt(&gAttrReader, "avatarID", "unsupported_key");
    if (player > 1) player = 0;
    CWorld* world = gWorld;
    world->startPos[player] = pos;
    world->startRot[player] = ACos(Dot(dir, forward));
    if (dir.x < 0.0f) gWorld->startRot[player] = -gWorld->startRot[player];
}

// Wind along the z axis of the instance, whose strength can swing. The matrix of the instance loses its translation.
void EnvLoad_GlobalWind()
{
    char* name = PropertyStream__ReadInstanceName(&gAttrReader);
    if (!name) return;
    Instance* instance = FindInstance(name);
    if (!instance) return;
    float strength = READ_FLOAT("strength");
    float speed = READ_FLOAT("strength");
    float damping = READ_FLOAT("damping");
    float lifetime = READ_FLOAT("lifetime");
    float sinAngleStart = READ_FLOAT("sinAngleStart");
    float sinAngleInc = READ_FLOAT("sinAngleInc");
    float sinAngleMin = READ_FLOAT("sinAngleMin");
    float sinAngleMax = READ_FLOAT("sinAngleMax");
    Vec3f origin, forward;
    forward.Set(0.0f, 0.0f, 1.0f);
    origin.Set(0.0f, 0.0f, 0.0f);
    Mtx44& mtx = instance->mtx;
    mtx.SetPos(origin);
    Vec3f wind = forward * speed * mtx;
    GlobalWind__Spawn(&wind, strength, sinAngleStart, sinAngleInc, sinAngleMin, sinAngleMax, damping, lifetime, 0, 0, 0);
}

// A sphere of wind that starts at the instance, moves along its z axis and blows in that direction, with breaks of `delay`
// seconds. The matrix of the instance loses its translation.
void EnvLoad_WindGust()
{
    char* name = PropertyStream__ReadInstanceName(&gAttrReader);
    if (name == 0) return;
    Instance* instance = FindInstance(name);
    if (instance == 0) return;
    float velocity = READ_FLOAT("velocity");
    float strength = READ_FLOAT("strength");
    float radius = READ_FLOAT("radius");
    float delay = READ_FLOAT("delay");
    float lifetime = READ_FLOAT("lifetime");
    Vec3f origin;
    Vec3f forward(0.0f, 0.0f, 1.0f);
    origin.Set(0.0f, 0.0f, 0.0f);
    Mtx44& mtx = instance->mtx;
    Vec3f pos = mtx.TransformOnce(origin);
    mtx.SetPos(origin);
    Vec3f vel = mtx.TransformOnce(forward * velocity);
    Vec3f force = mtx.TransformOnce(forward * strength);
    WindGust__Spawn(&pos, &vel, &force, 0, radius, delay, lifetime, 0.0f);
}

// A ring of wind that grows around the instance.
void VortexWind__InitializeFromProperties()
{
    char* name = PropertyStream__ReadInstanceName(&gAttrReader);
    if (!name) return;
    Instance* instance = FindInstance(name);
    if (!instance) return;
    float startRadius = READ_FLOAT("startRadius");
    float range = READ_FLOAT("range");
    float radiusVelocity = READ_FLOAT("radiusVelocity");
    float radiusAcceleration = READ_FLOAT("radiusAcceleration");
    float amplitude = READ_FLOAT("amplitude");
    float damping = READ_FLOAT("damping");
    float lifetime = READ_FLOAT("lifetime");
    volatile Vec3f origin(0.0f, 0.0f, 0.0f);
    Vec3f pos = instance->mtx.Transform((Vec3f&)origin);
    VortexWind__Spawn(&pos, startRadius, range, radiusVelocity, radiusAcceleration, amplitude, damping, lifetime, 0, 0, 0);
}
}

#undef READ_FLOAT
