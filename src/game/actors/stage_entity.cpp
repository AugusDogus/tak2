// CStageEntity: what the virtual functions do in entities that do not override them.
#define OWNS_80253DD4
#include "game/functions.h"
#include "game/entity.h"

int CStageEntity::StageEntity_v00(StageVolume* out) { return 0; }

CollisionInterface* CStageEntity::StageEntity_v01(CStageEntity* other) { return 0; }

int CStageEntity::StageEntity_v02(Contact* contact) { return 1; }

void CStageEntity::StageEntity_v03(Contact* contact) {}

const char* CStageEntity::GetTypeName() { return "StageEntity"; }

void CStageEntity::StageEntity_v05(char* text) {}

// Constructor of the one-word object lbl_80405FE8.
extern "C" void fn_802567B8(S32* self) { *self = 0; }
