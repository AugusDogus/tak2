// The editor side of the property set of the avatar's surface table (tables\AvaSurf.tbd): changes a cell and writes the table.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/collision.h"
#include "game/surface_pairs.h"

// Slot 1: sets the properties of a pair of surface types.
void AvatarSurfaceRecord::SetCellOf(int row, int column, const AvatarSurface* v)
{
    int pair = table->GetPair(row, column);
    if (pair < 0) return;
    properties[pair].staticCOF = v->staticCOF;
    properties[pair].dynamicCOF = v->dynamicCOF;
    properties[pair].maxTurnRate = v->maxTurnRate;
    properties[pair].turnTimeConstant = v->turnTimeConstant;
    properties[pair].turnDampingFactor = v->turnDampingFactor;
    properties[pair].maxSpeed = v->maxSpeed;
    properties[pair].speedTimeConstant = v->speedTimeConstant;
    properties[pair].escapeVelocity = v->escapeVelocity;
    properties[pair].initialJumpThrust = v->initialJumpThrust;
    properties[pair].footEffectID = v->footEffectID;
    properties[pair].fallEffectID = v->fallEffectID;
}

// Slot 4: names cannot be added.
int AvatarSurfaceRecord::AddName(const char* name, int isRow) { return 1; }

// Slot 2: writes the whole pair table, not only this record, to "tables/<name without extension>.tbd".
int AvatarSurfaceRecord::Save(const char* name)
{
    char path[100];
    strcpy(path, "tables/");
    strcat(path, name);
    for (int i = 0; path[i]; i++) {
        if (path[i] == '.') {
            path[i] = 0;
            break;
        }
    }
    strcat(path, ".tbd");
    TableSet__Save(table, path);
    return 1;
}
