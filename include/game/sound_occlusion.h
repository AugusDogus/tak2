#ifndef GAME_SOUND_OCCLUSION_H
#define GAME_SOUND_OCCLUSION_H
// The occlusion of sounds by the level. It has a header of its own because the unit debug_draw has the vtable of RayMeshPair
// (game/collision.h) before that of CollisionSoundOcclusion, so that the pair must be defined later.
#include "port/types.h"
#include "math/vec.h"
#include "game/check.h"

struct RayMeshPair;

// Effect of one surface type on a sound behind it. Descriptive name.
struct SurfaceOcclusion {
    F32 volume;
    F32 pitch;                  // factor of the doppler pitch only
};
SIZE_CHECK(SurfaceOcclusion, 0x8);

// Finds the surfaces between a sound and the ear, vtable 0x803820C8. Descriptive name.
class SoundOcclusion {
public:
    SurfaceOcclusion surfaces[256];
    // vtable pointer at 0x800

    SoundOcclusion();
    virtual ~SoundOcclusion();                          // slot 0, 0x8026B05C
    virtual int Begin(const Vec3f* from, const Vec3f* to) = 0;                      // slot 1, 0: nothing in between
    virtual int Next(Vec3f* pos, unsigned char* surface) = 0;                       // slot 2, 0: no more surfaces
    virtual void End();                                 // slot 3, 0x8026B810
};
SIZE_CHECK(SoundOcclusion, 0x804);

// Occlusion by a ray through the collision world, vtable 0x8037A2F8. Descriptive name.
class CollisionSoundOcclusion : public SoundOcclusion {
public:
    GP(RayMeshPair) pair;       // 0x804, the test of the ray against the level, with the surfaces it hits
    S32 cursor;                 // next hit

    CollisionSoundOcclusion();                          // 0x801C0FE0
    virtual ~CollisionSoundOcclusion();                 // slot 0, 0x801C1024
    virtual int Begin(const Vec3f* from, const Vec3f* to);                          // slot 1, 0x801C1054
    virtual int Next(Vec3f* pos, unsigned char* surface);                           // slot 2, 0x801C1298
    virtual void End();                                 // slot 3, 0x801C132C
};
SIZE_CHECK(CollisionSoundOcclusion, 0x80C);

#endif
