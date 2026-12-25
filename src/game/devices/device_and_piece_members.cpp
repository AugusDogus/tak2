// Short members of CVolTrigger, CPlant and CShatterPieces.
#define OWNS_80182D00
#include "game/functions.h"
#include "game/devices.h"
#include "game/pickups.h"

void CVolTrigger::Actor_v12() { forceFirstFrame = 0; }

int CVolTrigger::Simple_v55() { return 0; }

void CPlant::Actor_v15(F32 dt) {}

int CShatterPieces::ActorInterface_v11(const Vec3f& point, const Vec3f& dir, int part) { return surfaceType; }

CActor* CShatterPieces::ActorInterface_v05() { return this; }
