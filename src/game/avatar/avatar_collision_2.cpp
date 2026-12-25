// The body of the avatar for collisions: the box that a script sets and that blends in, and the table of its surfaces.
#define OWNS_8011D3C0
#include "game/functions.h"
#include "game/avatar.h"
#include "game/collision.h"
#include "game/engine.h"

// SurfacePairTable with the constructor that its header does not declare.
class SurfacePairTableBase : public SurfacePairTable {
public:
    SurfacePairTableBase() asm("fn_801CE59C");
    virtual ~SurfacePairTableBase();                        // GridBase__Destroy
};

// The table of the avatar, tables\AvaSurf.tbd: rows are the surface types of the avatar, columns those of the level. Laid out
// like SurfaceTable.
class AvatarSurfaceTable : public SurfacePairTableBase {
public:
    GP(NameTable) rowTypes;     // 0x14
    GP(NameTable) columnTypes;  // 0x18
    S32 rowCount;               // 0x1C
    S32 columnCount;            // 0x20

    AvatarSurfaceTable();
    virtual ~AvatarSurfaceTable();
    virtual void Clear();
    virtual int FindRow(const char* name);
    virtual int FindColumn(const char* name);
    virtual int GetPair(int row, int column);
    virtual int GetPairNames(int pair, const char** row, const char** column);
};
SIZE_CHECK(AvatarSurfaceTable, 0x24);

extern "C" {
// Script method: a new box from the script stack, bottom, top, half width and front (the back is the same). It is used at once.
void UpdateCollision_8011D3C0(AvatarTuning* self, int thread)
{
    self->collisionGoal.bottom = fn_801150D0((char*)self->avatar, thread);
    self->collisionGoal.top = fn_801150D0((char*)self->avatar, thread);
    self->collisionGoal.halfWidth = fn_801150D0((char*)self->avatar, thread);
    float front = fn_801150D0((char*)self->avatar, thread);
    self->collisionGoal.front = front;
    self->collisionGoal.back = -front;
    self->collisionNow = self->collisionGoal;
}

// Every frame: moves the box toward collisionGoal while collisionBlend is above 0, then takes the goal itself.
void fn_8011D460(AvatarTuning* self)
{
    float blend = self->collisionBlend;
    if (blend <= 0.0f) return;
    float bottom = self->collisionNow.bottom, top = self->collisionNow.top, halfWidth = self->collisionNow.halfWidth;
    float front = self->collisionNow.front, back = self->collisionNow.back;
    self->collisionNow.bottom = (self->collisionGoal.bottom - bottom) * blend + bottom;
    self->collisionNow.top = (self->collisionGoal.top - top) * blend + top;
    self->collisionNow.halfWidth = (self->collisionGoal.halfWidth - halfWidth) * blend + halfWidth;
    self->collisionNow.front = (self->collisionGoal.front - front) * blend + front;
    self->collisionNow.back = (self->collisionGoal.back - back) * blend + back;
    float left = blend - gTime.dt;
    self->collisionBlend = left;
    if (left > 0.0f) return;
    self->collisionNow = self->collisionGoal;
}
}

AvatarSurfaceTable::AvatarSurfaceTable()
{
    rowTypes = 0;
    columnTypes = 0;
}

AvatarSurfaceTable::~AvatarSurfaceTable() { AvatarSurfaceTable::Clear(); }

extern "C" {
// Sets the two type lists; 0 if one is missing or the table has them already.
int fn_8011D5B8(AvatarSurfaceTable* self, NameTable* rowTypes, NameTable* columnTypes)
{
    if (self->rowTypes || !rowTypes || self->columnTypes || !columnTypes) return 0;
    self->rowTypes = rowTypes;
    self->columnTypes = columnTypes;
    int rows = rowTypes->count;
    self->rowCount = rows;
    int columns = columnTypes->count;
    self->columnCount = columns;
    self->pairCount = rows * columns;
    return 1;
}
}

void AvatarSurfaceTable::Clear()
{
    SurfacePairTable::Clear();
    rowTypes = 0;
    columnTypes = 0;
    rowCount = 0;
    columnCount = 0;
}

int AvatarSurfaceTable::FindRow(const char* name) { return CSurfaceTable_FindType(rowTypes, name, -1); }

int AvatarSurfaceTable::FindColumn(const char* name) { return CSurfaceTable_FindType(columnTypes, name, -1); }

int AvatarSurfaceTable::GetPair(int row, int column)
{
    if (row < 0 || row >= rowCount || column < 0 || column >= columnCount) return -1;
    return row * columnCount + column;
}

int AvatarSurfaceTable::GetPairNames(int pair, const char** row, const char** column)
{
    if (pair < 0) return 0;
    int i = pair / columnCount;
    if (i >= rowCount) return 0;
    *row = rowTypes->GetEntryName(i);
    *column = columnTypes->GetEntryName(pair - i * columnCount);
    return 1;
}

// Name of a surface type of the level.
extern "C" const char* fn_8011D788(AvatarSurfaceTable* self, int column) { return self->columnTypes->GetEntryName(column); }
