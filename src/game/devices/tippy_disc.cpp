// CTippyDisc, the disc that tips under its riders: a floater without members or behaviour of its own.
#include "game/functions.h"
#include "game/devices.h"

CTippyDisc::CTippyDisc() {}

CTippyDisc::~CTippyDisc() {}

int CTippyDisc::GetSurfaceType(const Vec3f&, const Vec3f&, int) { return surfaceType; }
