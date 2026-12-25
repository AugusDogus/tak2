// Short members of CVolTrigger, CPlant and CShatterPieces.
#include "game/functions.h"
#include "game/devices.h"
#include "game/pickups.h"

#ifndef WHOLE_UNIT       // there they are inline in the headers
void CVolTrigger::UpdateModel() { forceFirstFrame = 0; }

int CVolTrigger::GetCollisionUse() { return 0; }

void CPlant::Step(F32 dt) {}

int CShatterPieces::GetSurfaceType(const Vec3f& point, const Vec3f& dir, int part) { return surfaceType; }

CActor* CShatterPieces::GetActor() { return this; }
#endif
