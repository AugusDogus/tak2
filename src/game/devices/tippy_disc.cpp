// CTippyDisc, the disc that tips under its riders: a floater without members or behaviour of its own.
#include "game/functions.h"
#include "game/devices.h"

CTippyDisc::CTippyDisc() {}

CTippyDisc::~CTippyDisc() {}

#ifdef WHOLE_UNIT
// Not in retail: its linker dropped what nothing calls, but kept the constant. The code is a guess.
extern "C" void CTippyDisc__Dropped(CTippyDisc* self) { self->angVel.x = 0.0f; }
#endif

int CTippyDisc::GetSurfaceType(const Vec3f&, const Vec3f&, int) { return surfaceType; }
