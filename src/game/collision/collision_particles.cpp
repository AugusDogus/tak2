// The listeners that are told about impacts, and CollPartRecord, the particle effect for every pair of surface types
// (tables\SurfSurf.tbd, record type "CollPart").
#include "game/functions.h"
#include "game/collision.h"
#include "game/impact.h"
#include "game/inline/coll_part.h"
#include "game/inline/record_table.h"

ImpactListeners gImpactListeners;
CollPartRecord gCollPartRecord;

ImpactListeners::ImpactListeners() : listeners(8, 8, 1) { listeners.r->owns = 1; }

void ImpactListeners::ImpactListener_v01()
{
    unsigned n = listeners.Count();
    for (unsigned i = 0; i < n; i++) listeners.Get(i)->ImpactListener_v01();
}

void ImpactListeners::ImpactListener_v02()
{
    unsigned n = listeners.Count();
    for (unsigned i = 0; i < n; i++) listeners.Get(i)->ImpactListener_v02();
}

void ImpactListeners::OnImpact(const Vec3f* pos, const Vec3f* normal, CActor* a, CActor* b, U8 surfaceA, U8 surfaceB,
    float speed, float slide)
{
    unsigned n = listeners.Count();
    for (unsigned i = 0; i < n; i++) listeners.Get(i)->OnImpact(pos, normal, a, b, surfaceA, surfaceB, speed, slide);
}

CollPartRecord::CollPartRecord() { effectIDs = 0; }

CollPartRecord::~CollPartRecord() { CollPartRecord::FreeCells(); }

void CollPartRecord::AllocateCells(int count)
{
    if (effectIDs) delete[] effectIDs;
    effectIDs = new U16[count];
    for (int i = 0; i < count; i++) effectIDs[i] = 0xFFFF;
}

int CollPartRecord::ReadProperty(const char* name, int pair)
{
    char text[80];
    U32 id;
    if (!strcasecmp(name, "effectID") && TableSet__ReadToken(table, text, sizeof(text)) > 0 && sscanf(text, "%u", &id) == 1) {
        effectIDs[pair] = id;
        return 1;
    }
    return 0;
}

void CollPartRecord::WriteProperties(int pair)
{
    char text[80];
    sprintf(text, "effectID %u", effectIDs[pair]);
    TableFile__WriteToken(table, text, strlen(text));
}

void CollPartRecord::FreeCells()
{
    if (effectIDs) delete[] effectIDs;
    effectIDs = 0;
}

// Gives the editor side the size and copies of the names of the pair table. CollPartRecord__FreeNames frees them.
extern "C" void CollPartRecord__CopyNames(CollPartRecord* self) { CopyPairNames(self); }

extern "C" void CollPartRecord__FreeNames(CollPartRecord* self)
{
    self->RecordTable<U16>::FreeNames();
    self->RecordTable<U16>::FreeCells();
}

void CollPartRecord::OnFirstChange() {}

// Does nothing in the original: `out` stays unchanged.
void CollPartRecord::GetCellOf(int row, int column, U16* out) {}

void CollPartRecord::SetCellOf(int row, int column, const U16* v)
{
    int pair = PairMap(this)->GetCompactPairIndex(row, column);
    if (pair >= 0) effectIDs[pair] = ((const CollPart*)v)->effectID;
}

int CollPartRecord::AddName(const char* name, int isRow) { return 1; }

// Writes the whole pair table, not only this record, to "tables/<name without extension>.tbd".
int CollPartRecord::Save(const char* name)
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
