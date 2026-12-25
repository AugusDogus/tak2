#ifndef GAME_SURFACE_MAP_H
#define GAME_SURFACE_MAP_H
#include "port/types.h"
#include "math/vec.h"
#include "game/check.h"
#include "game/protagonist.h"

// Surface types of the level geometry by part number (name from the recovered functions). gSurfaceMap points to it.
class SurfaceMap : public ActorInterface {
public:
    S32 defaultSurface;           // 0x04, for parts that are not in the table
    S32 newestPart;               // 0x08, part number of the surface that was added last
    S32 currentPart;              // 0x0C, for a part number below 0
    S32 last;                     // 0x10, the table is a ring that holds the parts first to last
    S32 first;                    // 0x14
    S32 ordered;                  // 0x18, 0 while the part numbers run over: then last is below first
    S32 table[64];                // 0x1C

    SurfaceMap();                                                                   // 0x802577A0
    virtual ~SurfaceMap();                                                          // slot 4, 0x80259DC8
    virtual Vec3f WorldToLocalPoint(const Vec3f& point);                           // slot 6, 0x80259DFC
    virtual Vec3f LocalToWorldPoint(const Vec3f& point);                           // slot 7, 0x80259E1C
    virtual Vec3f GetPointVelocity(const Vec3f& point);                           // slot 8, 0x80259E3C, zero
    virtual Vec3f WorldToLocalDir(const Vec3f& dir);                             // slot 9, 0x80259E7C
    virtual Vec3f LocalToWorldDir(const Vec3f& dir);                             // slot 10, 0x80259E9C
    virtual int GetSurfaceType(const Vec3f& point, const Vec3f& dir, int part); // slot 11, 0x80259ECC
    virtual int GetNewestPart();                                               // slot 12, 0x80259EBC
    virtual void SetCurrentPart(int value);                                     // slot 13, 0x80259EC4
};
SIZE_CHECK(SurfaceMap, 0x11C);
OFFSET_CHECK(SurfaceMap, table, 0x1C);

extern "C" {
extern GP(SurfaceMap) gSurfaceMap;   // &gWorld->surfaceMap
}

#endif
