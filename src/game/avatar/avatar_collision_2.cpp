// The body of the avatar for collisions: the box that a script sets and that blends in, and the table of its surfaces.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/collision.h"
#include "game/engine.h"
#include "game/surface_pairs.h"
#include "game/surface_types.h"

extern "C" {
// Script method: a new box from the script stack, bottom, top, half width and front (the back is the same). It is used at once.
void UpdateCollision_8011D3C0(AvatarTuning* self, int thread)
{
    self->collisionGoal.bottom = AvatarPopFloat(self->avatar, thread);
    self->collisionGoal.top = AvatarPopFloat(self->avatar, thread);
    self->collisionGoal.halfWidth = AvatarPopFloat(self->avatar, thread);
    float front = AvatarPopFloat(self->avatar, thread);
    self->collisionGoal.front = front;
    self->collisionGoal.back = -front;
    self->collisionNow = self->collisionGoal;
}

// Every frame: moves the box toward collisionGoal while collisionBlend is above 0, then takes the goal itself.
void AvatarTuning__BlendCollision(AvatarTuning* self)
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
int AvatarSurfaceTable__SetTypes(AvatarSurfaceTable* self, NameTable* rowTypes, NameTable* columnTypes)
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

int AvatarSurfaceTable::FindRow(const char* name) { return CSurfaceTable__FindType(rowTypes, name, -1); }

int AvatarSurfaceTable::FindColumn(const char* name) { return CSurfaceTable__FindType(columnTypes, name, -1); }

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
extern "C" const char* AvatarSurfaceTable__GetColumnName(AvatarSurfaceTable* self, int column) { return self->columnTypes->GetEntryName(column); }
