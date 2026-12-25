// The editor side of the property set of the avatar's surface table (tables\AvaSurf.tbd): changes a cell and writes the table.
#define OWNS_8014A7C4
#include "game/functions.h"
#include "game/collision.h"

typedef SurfaceRecordOf<AvatarSurface> AvatarSurfaceRecord;

extern "C" {
int WriteTable(SurfacePairTable* table, const char* path) asm("TableSet__Save");

// Slot 1: sets the properties of a pair of surface types.
void AvaSurf__SetPairProperties(AvatarSurfaceRecord* self, int row, int column, const AvatarSurface* v)
{
    int pair = self->table->GetPair(row, column);
    if (pair < 0) return;
    self->properties[pair].staticCOF = v->staticCOF;
    self->properties[pair].dynamicCOF = v->dynamicCOF;
    self->properties[pair].maxTurnRate = v->maxTurnRate;
    self->properties[pair].turnTimeConstant = v->turnTimeConstant;
    self->properties[pair].turnDampingFactor = v->turnDampingFactor;
    self->properties[pair].maxSpeed = v->maxSpeed;
    self->properties[pair].speedTimeConstant = v->speedTimeConstant;
    self->properties[pair].escapeVelocity = v->escapeVelocity;
    self->properties[pair].initialJumpThrust = v->initialJumpThrust;
    self->properties[pair].footEffectID = v->footEffectID;
    self->properties[pair].fallEffectID = v->fallEffectID;
}

// Slot 4: names cannot be added.
int AvaSurf__AddName(AvatarSurfaceRecord* self, const char* name, int isRow) { return 1; }

// Slot 2: writes the whole pair table, not only this record, to "tables/<name without extension>.tbd".
int AvaSurf__Save(AvatarSurfaceRecord* self, const char* name)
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
    WriteTable(self->table, path);
    return 1;
}
}
