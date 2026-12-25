// SurfSurfRecord, the bounce and the slide of every pair of surface types (tables\SurfSurf.tbd), and its editor side, a table
// of cells that is kept in a .var file.
#include "game/functions.h"
#include "game/offset.h"
#include "game/record_table.h"
#include "game/rigid_body.h"

typedef RecordTable<SurfacePair> SurfacePairGrid;

extern "C" {
extern char lbl_8037B8C0[];     // vtable of SurfaceRecord
extern char lbl_80379520[];     // vtables of SurfSurfRecord
extern char lbl_803795A0[];
extern char lbl_80379610[];     // vtable of SurfacePairGrid
extern GP(char) lbl_804055D4;   // directory of the .var files, "var/"

}

static inline char* Directory(SurfacePairGrid*) { return lbl_804055D4; }
static inline void SetPath(SurfacePairGrid* self, char* name) { SurfSurfGrid__SetPath(self, name); }
static inline void AppendName(SurfacePairGrid* self, const char* name, GP(GP(char))* names, S32* count)
{
    SurfSurfGrid__AppendName(self, name, names, count);
}

extern "C" {
// Constructor.
SurfSurfRecord* SurfSurf__Construct(SurfSurfRecord* self)
{
    self->table = 0;
    self->next = 0;
    OFF(void*, self, 0x8) = lbl_8037B8C0;
    SurfacePairGrid& grid = *self;
    SurfSurfGrid__Construct(&grid);
    OFF(void*, self, 0xC) = lbl_80379520;
    OFF(void*, self, 0x8) = lbl_803795A0;
    self->properties = 0;
    return self;
}

// Destructor.
void SurfSurf__Destroy(SurfSurfRecord* self, int flags)
{
    OFF(void*, self, 0xC) = lbl_80379520;
    OFF(void*, self, 0x8) = lbl_803795A0;
    self->SurfSurfRecord::FreeCells();
    SurfacePairGrid& grid = *self;
    SurfSurfGrid__Destroy(&grid, 0);
    SurfaceRecord__Destroy(self, flags);
}

// What happens between two surface types, 0 if the table has no such pair.
SurfacePair* SurfSurf__GetPairCell(SurfSurfRecord* self, int a, int b)
{
    int pair = self->table->GetPair(a, b);
    if (pair >= 0) return self->properties + pair;
    return 0;
}
}

void SurfSurfRecord::AllocateCells(int count)
{
    if (properties) delete[] properties;
    properties = new SurfacePair[count];
    for (int i = 0; i < count; i++) {
        properties[i].collisionType = 0;
        properties[i].cor = 0.0f;
        properties[i].cog = 1.0f;
    }
}

int SurfSurfRecord::ReadProperty(const char* name, int pair)
{
    char text[80];
    int type;
    float cor;
    float cog;
    if (!strcasecmp(name, "collisionType")) {
        if (TableSet__ReadToken(table, text, sizeof(text)) > 0 && sscanf(text, "%d", &type) == 1) {
            properties[pair].collisionType = type;
            return 1;
        }
    } else if (!strcasecmp(name, "cor")) {
        if (TableSet__ReadToken(table, text, sizeof(text)) > 0 && sscanf(text, "%f", &cor) == 1) {
            properties[pair].cor = cor;
            return 1;
        }
    } else if (!strcasecmp(name, "cog")) {
        if (TableSet__ReadToken(table, text, sizeof(text)) > 0 && sscanf(text, "%f", &cog) == 1) {
            properties[pair].cog = cog;
            return 1;
        }
    }
    return 0;
}

void SurfSurfRecord::WriteProperties(int pair)
{
    char text[80];
    sprintf(text, "collisionType %d", properties[pair].collisionType);
    TableFile__WriteToken(table, text, strlen(text));
    sprintf(text, "cor %f", properties[pair].cor);
    TableFile__WriteToken(table, text, strlen(text));
    sprintf(text, "cog %f", properties[pair].cog);
    TableFile__WriteToken(table, text, strlen(text));
}

void SurfSurfRecord::FreeCells()
{
    if (properties) delete[] properties;
    properties = 0;
}

// Gives the editor side the size and copies of the names of the pair table. SurfSurf__FreeNames frees them.
extern "C" void SurfSurf__CopyNames(SurfSurfRecord* self) { CopyNames(self); }

extern "C" void SurfSurf__FreeNames(SurfSurfRecord* self)
{
    FreeNames<SurfacePair>(*self);
    FreeCells<SurfacePair>(*self);
}

void SurfSurfRecord::RecordTable_v12() {}

// The original copies the values only to its own stack: `out` stays unchanged.
void SurfSurfRecord::GetCellOf(int row, int column, SurfacePair* out)
{
    int pair = PairMap(this)->GetCompactPairIndex(row, column);
    if (pair >= 0) {
        SurfacePair cell;
        cell.collisionType = properties[pair].collisionType;
        cell.cor = properties[pair].cor;
        cell.cog = properties[pair].cog;
    }
}

void SurfSurfRecord::SetCellOf(int row, int column, const SurfacePair* v)
{
    int pair = PairMap(this)->GetCompactPairIndex(row, column);
    if (pair < 0) return;
    properties[pair].collisionType = v->collisionType;
    properties[pair].cor = v->cor;
    properties[pair].cog = v->cog;
}

int SurfSurfRecord::AddName(const char* name, int isRow) { return 1; }

// Writes the whole pair table, not only this record, to "tables/<name without extension>.tbd".
int SurfSurfRecord::Save(const char* name)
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

// The methods of RecordTable<SurfacePair>, made from the templates of game/record_table.h, with the slot of its vtable where they have one.

extern "C" {
SurfacePairGrid* SurfSurfGrid__Construct(SurfacePairGrid* self) { return Construct(self, lbl_80379610); }
void SurfSurfGrid__Destroy(SurfacePairGrid* self, int flags) { Destroy(self, flags, lbl_80379610); }                    // slot 6
void fn_801B526C(SurfacePairGrid* self) {}                                                                             // slot 11
void SurfSurfGrid__Refresh(SurfacePairGrid* self) { RefreshTable(self); }                                               // slot 10
void SurfSurfGrid__SetPath(SurfacePairGrid* self, char* name) { MakePath(self, name); }
int SurfSurfGrid__ReadCell(SurfacePairGrid* self, void* file, void* cell, int size) { return File__Read((File*)file, cell, size); }     // slot 13
int SurfSurfGrid__LoadFile(SurfacePairGrid* self, char* name) { return LoadTable(self, name); }                         // slot 3
int SurfSurfGrid__ApplyEdit(SurfacePairGrid* self, RecordEdit<SurfacePair>* edit) { return ApplyEdit(self, edit); }     // slot 5
int SurfSurfGrid__SaveFile(SurfacePairGrid* self, char* name) { return SaveTable(self, name); }                         // slot 2
void SurfSurfGrid__AppendName(SurfacePairGrid* self, const char* name, GP(GP(char))* names, S32* count) { AppendTo(name, names, count); }
int SurfSurfGrid__AddName(SurfacePairGrid* self, const char* name, int isRow) { return AddRowOrColumn(self, name, isRow); }     // slot 4

// Made by the compiler in the original: constructs and destroys the globals of the file.
void StaticInit__RigidBody(int construct, int priority)
{
    if (priority == 0xFFFF) {
        if (construct) {
            lbl_803D3C40.x = 0.0f;
            lbl_803D3C40.y = -1.0f;
            lbl_803D3C40.z = 0.0f;
            lbl_803D3C4C.x = 0.0f;
            lbl_803D3C4C.y = -9.81f;
            lbl_803D3C4C.z = 0.0f;
            SurfSurf__Construct(&lbl_803D3C58);
        } else {
            SurfSurf__Destroy(&lbl_803D3C58, 2);
        }
    }
}
}

CollisionVolumeSet* RigidBodyInterface::ActorInterface_v16() { return Volumes(); }
void RigidBodyInterface::ActorInterface_v17(int use) { useVolumes = use; }
