// Destructors of the cameras and small camera members that the game's source had inline or left to the compiler.
#define OWNS_8017FF88
#include "game/functions.h"
#include "game/camera.h"
#include "game/world.h"

// The destructors of the base classes, inline in the original.
inline Camera::~Camera() {}
inline FreeCamera::~FreeCamera() { lbl_80405730 = 0; }
inline BanjoCamera::~BanjoCamera() {}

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

// Destructor of the first person camera with the matrix function FirstPersonCamera__FlyWithPad, which nothing uses.
extern "C" void fn_8018236C(FirstPersonCamera* self, int flags) { Destroy(self, flags); }

TakBanjoCamera::~TakBanjoCamera() {}

extern "C" void SpectatorCamera__dtor(SpectatorCamera* self, int flags) { Destroy(self, flags); }

extern "C" void FollowCamera__dtor(FollowCamera* self, int flags) { Destroy(self, flags); }

extern "C" void PathCamera__dtor(PathCamera* self, int flags) { Destroy(self, flags); }

extern "C" void SidePathCamera__dtor(SidePathCamera* self, int flags) { Destroy(self, flags); }

extern "C" void UserCamera__dtor(UserCamera* self, int flags) { Destroy(self, flags); }

extern "C" void BoardCamera__dtor(BoardCamera* self, int flags) { Destroy(self, flags); }

// FCB_Behavior::FCB_Behavior_v01, for behaviours that have nothing to prepare.
extern "C" void fn_80182544(FCB_Behavior* self) {}

void FCB_MassMovement::FCB_Behavior_v01() { ZeroVec(vel); }

OrbitCamera* CWorld::GetOrbitCamera(int player) { return &orbitCameras[player]; }
