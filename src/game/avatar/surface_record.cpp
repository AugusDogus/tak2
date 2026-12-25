// How the avatar moves on each type of surface: the property set of the avatar's surface table (tables\AvaSurf.tbd).
#include "game/functions.h"
#include "game/collision.h"
#include "game/offset.h"
#include "game/surface_pairs.h"

extern "C" {
extern char SurfaceRecord__vtable[];     // vtable of SurfaceRecord
extern char AvatarSurfaceRecord__vtable[];     // vtables of AvatarSurfaceRecord
extern char AvatarSurfaceRecord__vtable_RecordTable[];

const char* GetColumnName(SurfacePairTable* table, int column) asm("AvatarSurfaceTable__GetColumnName");

// Constructor.
AvatarSurfaceRecord* AvatarSurfaceRecord__ctor(AvatarSurfaceRecord* self)
{
    self->table = 0;
    self->next = 0;
    OFF(void*, self, 0x8) = SurfaceRecord__vtable;
    AvatarSurfaceGrid__ctor((RecordTable<AvatarSurface>*)((char*)self + 0xC));
    OFF(void*, self, 0xC) = AvatarSurfaceRecord__vtable_RecordTable;
    OFF(void*, self, 0x8) = AvatarSurfaceRecord__vtable;
    self->properties = 0;
    return self;
}

// Destructor.
void AvatarSurfaceRecord__dtor(AvatarSurfaceRecord* self, int flags)
{
    OFF(void*, self, 0xC) = AvatarSurfaceRecord__vtable_RecordTable;
    OFF(void*, self, 0x8) = AvatarSurfaceRecord__vtable;
    self->AvatarSurfaceRecord::FreeCells();
    AvatarSurfaceGrid__dtor((RecordTable<AvatarSurface>*)((char*)self + 0xC), 0);
    SurfaceRecord__Destroy(self, flags);
}

// Name of a type of level surface.
const char* AvatarSurfaceRecord__GetSurfaceName(AvatarSurfaceRecord* self, int surface) { return GetColumnName(self->table, surface); }

// The properties of a type of avatar surface on a type of level surface, 0 if the table has no such pair.
AvatarSurface* AvatarSurfaceRecord__Find(AvatarSurfaceRecord* self, int avatarSurface, int surface)
{
    int pair = self->table->GetPair(avatarSurface, surface);
    if (pair >= 0) return self->properties + pair;
    return 0;
}
}

void AvatarSurfaceRecord::AllocateCells(int count)
{
    if (properties) delete[] properties;
    properties = (AvatarSurface*)operator new[](count * sizeof(AvatarSurface));
    for (int i = 0; i < count; i++) {
        properties[i].staticCOF = 5.0f;
        properties[i].dynamicCOF = 1.0f;
        properties[i].maxTurnRate = 6.0f;
        properties[i].turnTimeConstant = 0.05f;
        properties[i].turnDampingFactor = 1.0f;
        properties[i].maxSpeed = 5.0f;
        properties[i].speedTimeConstant = 1.0f;
        properties[i].escapeVelocity = 1.0f;
        properties[i].initialJumpThrust = 4.4f;
        properties[i].footEffectID = 0;
        properties[i].fallEffectID = 0;
    }
}

int AvatarSurfaceRecord::ReadProperty(const char* name, int pair)
{
    char text[80];
    F32 staticCOF, dynamicCOF, turnRate, turnTime, turnDamping, speed, speedTime, escape, thrust;
    S32 footEffect, fallEffect;
    if (strcasecmp(name, "staticCOF") == 0) {
        if (TableSet__ReadToken(table, text, sizeof(text)) > 0 && sscanf(text, "%f", &staticCOF) == 1) {
            properties[pair].staticCOF = staticCOF;
            return 1;
        }
    } else if (strcasecmp(name, "dynamicCOF") == 0) {
        if (TableSet__ReadToken(table, text, sizeof(text)) > 0 && sscanf(text, "%f", &dynamicCOF) == 1) {
            properties[pair].dynamicCOF = dynamicCOF;
            return 1;
        }
    } else if (strcasecmp(name, "maxTurnRate") == 0) {
        if (TableSet__ReadToken(table, text, sizeof(text)) > 0 && sscanf(text, "%f", &turnRate) == 1) {
            properties[pair].maxTurnRate = turnRate;
            return 1;
        }
    } else if (strcasecmp(name, "turnTimeConstant") == 0) {
        if (TableSet__ReadToken(table, text, sizeof(text)) > 0 && sscanf(text, "%f", &turnTime) == 1) {
            properties[pair].turnTimeConstant = turnTime;
            return 1;
        }
    } else if (strcasecmp(name, "turnDampingFactor") == 0) {
        if (TableSet__ReadToken(table, text, sizeof(text)) > 0 && sscanf(text, "%f", &turnDamping) == 1) {
            properties[pair].turnDampingFactor = turnDamping;
            return 1;
        }
    } else if (strcasecmp(name, "maxSpeed") == 0) {
        if (TableSet__ReadToken(table, text, sizeof(text)) > 0 && sscanf(text, "%f", &speed) == 1) {
            properties[pair].maxSpeed = speed;
            return 1;
        }
    } else if (strcasecmp(name, "speedTimeConstant") == 0) {
        if (TableSet__ReadToken(table, text, sizeof(text)) > 0 && sscanf(text, "%f", &speedTime) == 1) {
            properties[pair].speedTimeConstant = speedTime;
            return 1;
        }
    } else if (strcasecmp(name, "escapeVelocity") == 0) {
        if (TableSet__ReadToken(table, text, sizeof(text)) > 0 && sscanf(text, "%f", &escape) == 1) {
            properties[pair].escapeVelocity = escape;
            return 1;
        }
    } else if (strcasecmp(name, "initialJumpThrust") == 0) {
        if (TableSet__ReadToken(table, text, sizeof(text)) > 0 && sscanf(text, "%f", &thrust) == 1) {
            properties[pair].initialJumpThrust = thrust;
            return 1;
        }
    } else if (strcasecmp(name, "footEffectID") == 0) {
        if (TableSet__ReadToken(table, text, sizeof(text)) > 0 && sscanf(text, "%d", &footEffect) == 1) {
            properties[pair].footEffectID = footEffect;
            return 1;
        }
    } else if (strcasecmp(name, "fallEffectID") == 0) {
        if (TableSet__ReadToken(table, text, sizeof(text)) > 0 && sscanf(text, "%d", &fallEffect) == 1) {
            properties[pair].fallEffectID = fallEffect;
            return 1;
        }
    }
    return 0;
}

void AvatarSurfaceRecord::WriteProperties(int pair)
{
    char text[80];
    sprintf(text, "staticCOF %f", properties[pair].staticCOF);
    TableFile__WriteToken(table, text, strlen(text));
    sprintf(text, "dynamicCOF %f", properties[pair].dynamicCOF);
    TableFile__WriteToken(table, text, strlen(text));
    sprintf(text, "maxTurnRate %f", properties[pair].maxTurnRate);
    TableFile__WriteToken(table, text, strlen(text));
    sprintf(text, "turnTimeConstant %f", properties[pair].turnTimeConstant);
    TableFile__WriteToken(table, text, strlen(text));
    sprintf(text, "turnDampingFactor %f", properties[pair].turnDampingFactor);
    TableFile__WriteToken(table, text, strlen(text));
    sprintf(text, "maxSpeed %f", properties[pair].maxSpeed);
    TableFile__WriteToken(table, text, strlen(text));
    sprintf(text, "speedTimeConstant %f", properties[pair].speedTimeConstant);
    TableFile__WriteToken(table, text, strlen(text));
    sprintf(text, "escapeVelocity %f", properties[pair].escapeVelocity);
    TableFile__WriteToken(table, text, strlen(text));
    sprintf(text, "initialJumpThrust %f", properties[pair].initialJumpThrust);
    TableFile__WriteToken(table, text, strlen(text));
    sprintf(text, "footEffectID %d", properties[pair].footEffectID);
    TableFile__WriteToken(table, text, strlen(text));
    sprintf(text, "fallEffectID %d", properties[pair].fallEffectID);
    TableFile__WriteToken(table, text, strlen(text));
}

void AvatarSurfaceRecord::FreeCells()
{
    if (properties) delete[] properties;
    properties = 0;
}

// Called once the table is read. The records of the tyre table take the row and column names here.
extern "C" void fn_8014A70C(AvatarSurfaceRecord* self) {}

void AvatarSurfaceRecord::OnFirstChange() {}

// Copies the members one by one.
struct SurfaceCell : AvatarSurface {
    SurfaceCell(const AvatarSurface& o)
    {
        staticCOF = o.staticCOF;
        dynamicCOF = o.dynamicCOF;
        maxTurnRate = o.maxTurnRate;
        turnTimeConstant = o.turnTimeConstant;
        turnDampingFactor = o.turnDampingFactor;
        maxSpeed = o.maxSpeed;
        speedTimeConstant = o.speedTimeConstant;
        escapeVelocity = o.escapeVelocity;
        initialJumpThrust = o.initialJumpThrust;
        footEffectID = o.footEffectID;
        fallEffectID = o.fallEffectID;
    }
};

static inline SurfaceCell Cell(const AvatarSurfaceRecord* self, int pair) { return self->properties[pair]; }

// The original copies the values only to its own stack: `out` stays unchanged.
void AvatarSurfaceRecord::GetCellOf(int row, int column, AvatarSurface* out)
{
    int pair = table->GetPair(row, column);
    if (pair >= 0) Cell(this, pair);
}
