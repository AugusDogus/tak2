#ifndef GAME_LIGHT_H
#define GAME_LIGHT_H

#include "port/types.h"
#include "math/vec.h"
#include "math/mtx.h"
#include "math/color.h"
#include "game/array.h"
#include "game/check.h"
#include "game/list.h"
#include "game/pool.h"
#include "game/texture.h"

class CActor;
struct Bone;
struct Instance;
struct PooledFrustum;            // game/scene.h
struct PooledMatrix;             // game/particle.h

// Light::type
enum LightType {
    kLight_Point = 0,
    kLight_Directional = 4,
    kLight_Ambient = 5
};

// Light::flags
enum LightFlag {
    kLight_On = 1,
    kLight_Jitter = 2,           // moves about `base` by up to `jitter` along each axis
    kLight_JitterWidth = 4          // the same by up to half of `jitterWidth`, unless kLight_Jitter is set
};

// Light of the level file (section 0x200) or made by a script (name from the script functions Light__*).
struct Light {
    ColorF color;
    Vec3f pos;                   // 0x10
    Vec3f base;                  // 0x1C
    Vec3f dir;                   // 0x28
    Vec3f local;                 // 0x34, place on the actor or bone it is attached to
    Vec3f offset;                // 0x40, added in world space
    U32 type;                    // 0x4C, LightType
    F32 constantAttenuation;     // 0x50
    F32 linearAttenuation;
    F32 quadraticAttenuation;    // 0x58
    F32 unk_5C;
    F32 intensity;               // 0x60
    F32 intensityNoise;          // 0x64, part of the intensity that is random
    F32 jitter;                  // 0x68
    F32 jitterWidth;                // 0x6C
    U32 flags;                   // 0x70, LightFlag
    char name[0x40];             // 0x74
    CActor* actor;               // 0xB4, attached to it
    Bone* bone;                  // 0xB8, or to a bone of it

    const Vec3f& Pos() const { return pos; }
    const Vec3f& Base() const { return base; }
    const Vec3f& Local() const { return local; }
    const Vec3f& Offset() const { return offset; }
    void SetPos(const Vec3f& v) { pos = v; }
    void SetAttenuation(float c, float l, float q)
    {
        constantAttenuation = c;
        linearAttenuation = l;
        quadraticAttenuation = q;
    }
    int IsAttached() const { return actor ? 1 : 0; }
};
SIZE_CHECK(Light, 0xBC);
OFFSET_CHECK(Light, pos, 0x10);
OFFSET_CHECK(Light, dir, 0x28);
OFFSET_CHECK(Light, type, 0x4C);
OFFSET_CHECK(Light, intensity, 0x60);
OFFSET_CHECK(Light, flags, 0x70);
OFFSET_CHECK(Light, name, 0x74);
OFFSET_CHECK(Light, actor, 0xB4);

// Section 0x200 of a level file.
struct LightChunk {
    U16 count;
    Light* lights[1];            // 0x04
};

// Lights of the level and lights made while it runs (name as in the recovered function names).
class LightMgr {
public:
    U32 count;                   // lights of the level
    U32 dynamicCount;            // 0x04
    U32 ambientCount;            // 0x08, lights of the level of each type
    U32 directionalCount;        // 0x0C
    U32 pointCount;              // 0x10
    Light** lights;              // 0x14
    Array<Light*> dynamicLights; // 0x18
    S32 loaded;                  // 0x30
    S32 dynamicSerial;           // 0x34, number in the name of the next dynamic light
    S32 enabled;                 // 0x38

    LightMgr();
    ~LightMgr();
    int IsActive() const { return loaded && enabled; }
    Light*& Dynamic(int i) { return dynamicLights.data[i]; }
};
SIZE_CHECK(LightMgr, 0x3C);
OFFSET_CHECK(LightMgr, lights, 0x14);
OFFSET_CHECK(LightMgr, dynamicLights, 0x18);
OFFSET_CHECK(LightMgr, loaded, 0x30);

// Light and its squared distance to the place that is lit.
struct LightRef {
    Light* light;
    F32 dist;
};

// LightSet::flags
enum LightSetFlag {
    kLightSet_Ambient = 1,       // these lights are chosen and stay
    kLightSet_Point = 2,
    kLightSet_Directional = 4,
    kLightSet_Filled = 8         // LightSet__Fill has filled the set
};

// The nearest lights of an instance (name descriptive).
struct LightSet {
    S32 unk_00;
    U32 ambientCount;            // 0x04
    LightRef ambient[2];
    U32 pointCount;              // 0x18
    LightRef point[3];
    U32 directionalCount;        // 0x34
    LightRef directional[3];
    U32 flags;                   // 0x50, LightSetFlag

    LightSet();
    ~LightSet();
};
SIZE_CHECK(LightSet, 0x54);
OFFSET_CHECK(LightSet, pointCount, 0x18);
OFFSET_CHECK(LightSet, directionalCount, 0x34);
OFFSET_CHECK(LightSet, flags, 0x50);

// HwLight::flags
enum HwLightFlag {
    kHwLight_On = 1,
    kHwLight_Point = 2,
    kHwLight_Directional = 4,
    kHwLight_Projected = 8       // drawn as a projected texture
};

// Light for one of the GX light slots (name as in the recovered function names).
struct HwLight {
    U32 flags;                   // HwLightFlag
    Vec3f pos;                   // 0x04, position, or direction of a directional light
    F32 falloffStart;            // 0x10, never read
    F32 falloff;                 // 0x14, distance at which a point light has 1% of its brightness
    Vec3f color;                 // 0x18
    Vec3f viewPos;               // 0x24, pos turned by the view matrix, without its translation
    S32 unk_30;
};
SIZE_CHECK(HwLight, 0x34);
OFFSET_CHECK(HwLight, color, 0x18);
OFFSET_CHECK(HwLight, viewPos, 0x24);

// Record of SceneLights.
struct SceneLight {
    SceneLight* next;
    HwLight light;               // 0x04
    union {
        U32 id;                  // handle: index in the high half
        struct { S16 index; U16 serial; } part;
    } handle;                    // 0x38
    PooledFrustum* frustum;      // 0x3C, a projected light looks at the scene like a camera
    PooledMatrix* projection;    // 0x40
    PooledMatrix* view;          // 0x44
    PooledMatrix* world;         // 0x48
    S32 texture;                 // 0x4C
    char unk_50[0x0C];
};
SIZE_CHECK(SceneLight, 0x5C);
OFFSET_CHECK(SceneLight, handle, 0x38);
OFFSET_CHECK(SceneLight, texture, 0x4C);

// Hardware lights of the scene (name as in the recovered function names).
class SceneLights {
public:
    S32 count;
    SceneLight* records;         // 0x04
    GfxSList<SceneLight> free;   // 0x08
    GfxSList<SceneLight> used;   // 0x14
    GfxSList<SceneLight> suspended;      // 0x20, directional lights that are switched off for a while
    U16 serial;                  // 0x2C
    Vec3f ambient;               // 0x30
    Vec3f savedAmbient;          // 0x3C, from SceneLights__SaveAmbientColor
    F32 scale;                   // 0x48, of all colours
    S32 changed;                 // 0x4C
    S32 hasProjected;            // 0x50
    HwLight* shadowLight;        // 0x54, the light that casts shadows
    HwLight fixedShadowLight;    // 0x58
    S32 useFixedShadowLight;     // 0x8C
};
SIZE_CHECK(SceneLights, 0x90);
OFFSET_CHECK(SceneLights, used, 0x14);
OFFSET_CHECK(SceneLights, serial, 0x2C);
OFFSET_CHECK(SceneLights, ambient, 0x30);
OFFSET_CHECK(SceneLights, scale, 0x48);
OFFSET_CHECK(SceneLights, shadowLight, 0x54);
OFFSET_CHECK(SceneLights, useFixedShadowLight, 0x8C);

// One light of the level settings; `infinite`, `color`, `falloffStart` and `falloff` are the names of the settings.
struct WorldLight {
    S32 on;
    S32 infinite;                // directional
    Vec3f pos;                   // 0x08
    Vec3f color;                 // 0x14
    F32 falloffStart;            // 0x20
    F32 falloff;
    WorldLight() {}
};
SIZE_CHECK(WorldLight, 0x28);

// Sky, fog and light settings of a level (class name as in the recovered function names; the fields up to
// `ambient` have the names of the settings).
class WorldLighting {
public:
    Vec3f skyColor;              // 0..255, like the other colours up to shadowColor
    F32 clipNear, clipFar;       // 0x0C
    F32 fogDensity;              // 0x14
    F32 fogStart, fogEnd;        // 0x18, parts of clipFar
    Vec3f fogColor;              // 0x20
    Vec3f shadowColor;           // 0x2C
    F32 shadowAlpha;             // 0x38
    Vec3f ambient;               // 0x3C, 0..1
    WorldLight lights[5];        // 0x48
    HwLight hwLights[5];         // 0x110
    S32 handles[5];              // 0x214, of the SceneLights

    WorldLighting();
    ~WorldLighting() {}
};
SIZE_CHECK(WorldLighting, 0x228);
OFFSET_CHECK(WorldLighting, fogDensity, 0x14);
OFFSET_CHECK(WorldLighting, fogColor, 0x20);
OFFSET_CHECK(WorldLighting, ambient, 0x3C);
OFFSET_CHECK(WorldLighting, lights, 0x48);
OFFSET_CHECK(WorldLighting, hwLights, 0x110);
OFFSET_CHECK(WorldLighting, handles, 0x214);

// Shadow that is rendered into a texture, for up to four lights (name as in the recovered function names).
struct Shadow {
    Shadow* next;
    Instance* instance;
    HwLight* lights[4];          // 0x08
    S32 count;                   // 0x18
    PooledFrustum* frustums[4];  // 0x1C
    Vec3f dirs[4];               // 0x2C
    PooledMatrix* projections[4];// 0x5C
    PooledMatrix* matrices[4];   // 0x6C
    S32 textures[4];             // 0x7C, render target handles
    S32 enabled;                 // 0x8C
    union {
        U32 id;                  // handle: index in the high half
        struct { S16 index; U16 serial; } part;
    } handle;                    // 0x90
    S32 followsLight;            // 0x94, ShadowMgr__AddLightToAll adds its light
};
SIZE_CHECK(Shadow, 0x98);
OFFSET_CHECK(Shadow, count, 0x18);
OFFSET_CHECK(Shadow, dirs, 0x2C);
OFFSET_CHECK(Shadow, projections, 0x5C);
OFFSET_CHECK(Shadow, textures, 0x7C);
OFFSET_CHECK(Shadow, handle, 0x90);

// All texture shadows (name as in the recovered function names).
class ShadowMgr {
public:
    Shadow* records;
    GfxSList<Shadow> free;       // 0x04
    GfxSList<Shadow> used;       // 0x10
    U16 serial;                  // 0x1C
    S32 count;                   // 0x20
    S32 enabled;                 // 0x24
    S32 active;                  // 0x28, the shadows are being projected onto the scene
    S32 drawing;                 // 0x2C, the texture of a shadow is being made
    S32 drawn;                   // 0x30, a texture was made in this frame
    char unk_34[8];
};
SIZE_CHECK(ShadowMgr, 0x3C);
OFFSET_CHECK(ShadowMgr, used, 0x10);
OFFSET_CHECK(ShadowMgr, serial, 0x1C);
OFFSET_CHECK(ShadowMgr, enabled, 0x24);

// Base of the objects in a LevelObjectList (names descriptive).
struct LevelObject {
    LevelObject* prev;
    LevelObject* next;
    // the vtable pointer is here, at 0x08
    virtual ~LevelObject();                          // slot 0
    virtual void Draw(const Mtx44& view);            // slot 1
};
SIZE_CHECK(LevelObject, 0x0C);

// Description of one element of a lens flare (name descriptive).
struct LensFlareDef {
    S32 texture;
    F32 pos;                     // on the line from the source through the middle of the screen
    F32 size;
    Color color;                 // 0x0C
    S32 turns;                   // 0x10, turns with the line, by half of its angle
    S32 bright;                  // 0x14, was meant to double the colour, see LensFlare__CreateElements
    F32 minSize, maxSize;        // 0x18
    F32 minAlpha, maxAlpha;      // 0x20
    F32 threshold;               // 0x28, alpha below it is taken as 0
};
SIZE_CHECK(LensFlareDef, 0x2C);

// Element of a lens flare (name as in the recovered function names).
struct LensFlareElement {
    S32 texture;
    Vec2f half;                  // 0x04, half of the width and height
    F32 pos;                     // 0x0C
    S32 turns;                   // 0x10
    S32 sizeVaries;              // 0x14, the size follows the angle to the source
    F32 minSize, maxSize;        // 0x18
    F32 alpha;                   // 0x20
    F32 minAlpha, maxAlpha;      // 0x24
    F32 shownAlpha;              // 0x2C, follows the wanted alpha
    F32 threshold;               // 0x30
    S32 sprite;                  // 0x34, EffectHandle
    Vec3f corners[4];            // 0x38
    Vec2f texCoords[4];          // 0x68
    Color colors[4];             // 0x88

    LensFlareElement();
    ~LensFlareElement();
};
SIZE_CHECK(LensFlareElement, 0x98);
OFFSET_CHECK(LensFlareElement, minSize, 0x18);
OFFSET_CHECK(LensFlareElement, sprite, 0x34);
OFFSET_CHECK(LensFlareElement, texCoords, 0x68);
OFFSET_CHECK(LensFlareElement, colors, 0x88);

// LightGlow::flags
enum LightGlowFlag {
    kLightGlow_FrontOnly = 1,
    kLightGlow_Turned = 2,       // turned towards the middle of the screen
    kLightGlow_Additive = 4
};

// Glow around a lamp of the level (name descriptive, section 0x608 of a level file).
struct LightGlow {
    Vec3f pos, dir;
    Color color;                 // 0x18
    F32 size;                    // 0x1C
    S16 flags;                   // 0x20, LightGlowFlag
    LightGlow() {}
};
SIZE_CHECK(LightGlow, 0x24);

// Screen sprite of a glow (name as in the recovered function names).
struct GlowSprite {
    S32 quad;                    // EffectHandle, 0 for none

    GlowSprite();
    ~GlowSprite();
};
SIZE_CHECK(GlowSprite, 0x04);

// Moves a MovingLightGlow (name descriptive).
struct GlowDriver {
    char unk_00[0x38];
    // the vtable pointer is here, at 0x38
    virtual void Unknown();                          // slot 0, never called; the game has no class with this vtable
    virtual void Update();                           // slot 1
};
SIZE_CHECK(GlowDriver, 0x3C);

// MovingLightGlow::axis, the axis of `rot` that the glow shines along.
enum GlowAxis {
    kGlowAxis_None = 0,          // to all sides
    kGlowAxis_X = 1,
    kGlowAxis_Y = 2,
    kGlowAxis_Z = 3,
    kGlowAxis_MinusX = 4,
    kGlowAxis_MinusY = 5,
    kGlowAxis_MinusX2 = 6        // the same as 4, probably meant to be -z
};

// Glow that follows an object (name descriptive).
struct MovingLightGlow {
    GlowDriver* driver;          // moves it, may be 0
    Vec3f* pos;                  // 0x04
    Mtx33* rot;                  // 0x08
    S32 attached;                // 0x0C, `local` is relative to pos and rot
    Vec3f local;                 // 0x10
    S32 hidden;                  // 0x1C
    Color color;                 // 0x20
    F32 size;                    // 0x24
    S32 linearSize;              // 0x28, shrinks linearly to nothing at the far plane, otherwise as 1 / distance
    S32 turned;                  // 0x2C
    S32 axis;                    // 0x30, GlowAxis, seen only when this axis of rot points at the camera
    S32 allLayers;               // 0x34
    PooledArray<CActor*>* ignore;        // 0x38, IgnoreList (game/query.h): actors that do not hide it
    GlowSprite sprite;           // 0x3C
    MovingLightGlow* prev;       // 0x40
    MovingLightGlow* next;
};
SIZE_CHECK(MovingLightGlow, 0x48);
OFFSET_CHECK(MovingLightGlow, local, 0x10);
OFFSET_CHECK(MovingLightGlow, linearSize, 0x28);
OFFSET_CHECK(MovingLightGlow, sprite, 0x3C);

// All glows of a level (name descriptive).
struct LightGlowSet : LevelObject {
    S32 textureSet;              // 0x0C
    void* memory;                // 0x10, freed by the destructor, but never allocated
    LightGlow* glows;            // 0x14
    U32 count;                   // 0x18
    GlowSprite sprites[10];      // 0x1C, for the glows that are in sight
    List<MovingLightGlow> moving;        // 0x44

    LightGlowSet();
    virtual ~LightGlowSet();
    virtual void Draw(const Mtx44& view);
};
SIZE_CHECK(LightGlowSet, 0x54);
OFFSET_CHECK(LightGlowSet, glows, 0x14);
OFFSET_CHECK(LightGlowSet, sprites, 0x1C);
OFFSET_CHECK(LightGlowSet, moving, 0x44);

// Lens flare of a level (class name as in the recovered function names; `enabled`, `Source` and `blindCone` are
// the names of the settings).
struct LensFlare : LevelObject {
    S32 textureSet;              // 0x0C
    S32 enabled;                 // 0x10
    Vec3f Source;                // 0x14
    Vec2f margin;                // 0x20, how far off the screen the source may be
    LensFlareElement* elements;  // 0x28
    U32 count;                   // 0x2C
    U32 shown;                   // 0x30
    S32 blindSprite;             // 0x34, EffectHandle of the white screen
    F32 blindCone;               // 0x38, 1 is straight at the source and 0 away from it, the screen turns white above it
    S32 hidden;                  // 0x3C
    S32 flicker;                 // 0x40
    F32 flickerRate;             // 0x44, steps of the noise per second
    F32 flickerAmount;           // 0x48
    F32 flickerSpeed;            // 0x4C, of the camera from which on it flickers fully; it is steady while the camera stands still
    Vec3f lastCamera;            // 0x50
    F32 lastTime;                // 0x5C
    Array<S32> seeThrough;       // 0x60, surfaces that do not hide the source

    LensFlare();
    virtual ~LensFlare();
    virtual void Draw(const Mtx44& view);

    // Not in the game, only their constants are; graphics/level_object_inlines.cpp
    static float Dropped1();
    void Dropped2();
    void Dropped3();
    static float Dropped4(int byte);
};
SIZE_CHECK(LensFlare, 0x78);
OFFSET_CHECK(LensFlare, enabled, 0x10);
OFFSET_CHECK(LensFlare, elements, 0x28);
OFFSET_CHECK(LensFlare, blindCone, 0x38);
OFFSET_CHECK(LensFlare, lastCamera, 0x50);
OFFSET_CHECK(LensFlare, seeThrough, 0x60);

extern "C" {
extern LightMgr gLightMgr;            // the light manager
extern SceneLights gSceneLights;         // the hardware lights
extern ShadowMgr gShadowMgr;           // the texture shadows
extern U32 gHwLightMask;                 // GX light slots in use, a bit for each
}

#endif
