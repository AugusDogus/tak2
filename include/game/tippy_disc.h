#ifndef GAME_TIPPY_DISC_H
#define GAME_TIPPY_DISC_H
// A disc that tips under its riders.
#include "port/types.h"
#include "game/check.h"
#include "math/vec.h"
#include "game/floater.h"

// A disc that tips under its riders. Descriptive name; adds no data to a floater.
class CTippyDisc : public CFloater {
public:
    CTippyDisc();                                                       // 0x800E1A5C
    virtual ~CTippyDisc();                                              // slot 6, 0x800E1ABC
    virtual int GetSurfaceType(const Vec3f& point, const Vec3f& dir, int part); // ActorInterface slot 11, 0x800E1B10
};
SIZE_CHECK(CTippyDisc, 0x4EC);

#endif
