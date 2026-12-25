// Short members of CVolTrigger, CPlant and CShatterPieces.
#include "game/functions.h"
#include "game/devices.h"
#include "game/pickups.h"
#include "game/unit.h"

UNIT_INLINE void CVolTrigger::UpdateModel() { forceFirstFrame = 0; }

UNIT_INLINE int CVolTrigger::GetCollisionUse() { return 0; }

UNIT_INLINE void CPlant::Step(F32 dt) {}

UNIT_INLINE int CShatterPieces::GetSurfaceType(const Vec3f& point, const Vec3f& dir, int part) { return surfaceType; }

UNIT_INLINE CActor* CShatterPieces::GetActor() { return this; }
