// Destructors of the cameras of the game, and small members of their classes.
#include "game/functions.h"
#include "game/camera.h"
#include "game/unit.h"
#include "game/world.h"

#ifndef WHOLE_UNIT      // there the compiler writes them
inline FreeCamera::~FreeCamera() { gNextFreeCameraPort = 0; }

// Body of the destructors without work of their own.
static inline void Destroy(Camera* self, int flags)
{
    self->Camera::~Camera();
    if (flags & 1) Heap_Delete(self);
}

extern "C" void TakFreeCamera__dtor(TakFreeCamera* self, int flags)
{
    self->FreeCamera::~FreeCamera();
    if (flags & 1) Heap_Delete(self);
}

extern "C" void TakTetherCamera__dtor(TakTetherCamera* self, int flags) { Destroy(self, flags); }

extern "C" void TakFirstPersonCamera__dtor(TakFirstPersonCamera* self, int flags) { Destroy(self, flags); }

extern "C" void PadFirstPersonCamera__dtor(PadFirstPersonCamera* self, int flags) { Destroy(self, flags); }

TakBanjoCamera::~TakBanjoCamera() {}

extern "C" void SpectatorCamera__dtor(SpectatorCamera* self, int flags) { Destroy(self, flags); }

extern "C" void FollowCamera__dtor(FollowCamera* self, int flags) { Destroy(self, flags); }

extern "C" void PathCamera__dtor(PathCamera* self, int flags) { Destroy(self, flags); }

extern "C" void SidePathCamera__dtor(SidePathCamera* self, int flags) { Destroy(self, flags); }

extern "C" void UserCamera__dtor(UserCamera* self, int flags) { Destroy(self, flags); }

extern "C" void BoardCamera__dtor(BoardCamera* self, int flags) { Destroy(self, flags); }

// FCB_Behavior::Start, for behaviours that have nothing to prepare.
extern "C" void FCB_Behavior__Start(FCB_Behavior* self) {}

void FCB_MassMovement::Start() { ZeroVec(vel); }
#endif

UNIT_INLINE OrbitCamera* CWorld::GetOrbitCamera(int player) { return &orbitCameras[player]; }
