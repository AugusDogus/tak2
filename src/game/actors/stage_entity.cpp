// CStageEntity: what the virtual functions do in entities that do not override them.
#include "game/functions.h"
#include "game/entity.h"

int CStageEntity::GetStageVolume(StageVolume* out) { return 0; }

CollisionInterface* CStageEntity::GetCollisionInterface(CStageEntity* other) { return 0; }

int CStageEntity::EndCollision(Contact* contact) { return 1; }

void CStageEntity::DebugDraw(Contact* contact) {}

const char* CStageEntity::GetTypeName() { return "StageEntity"; }

void CStageEntity::AppendInstanceName(char* text) {}

// Constructor of the one-word object lbl_80405FE8.
extern "C" void fn_802567B8(S32* self) { *self = 0; }
