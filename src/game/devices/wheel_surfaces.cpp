// The two property sets of the tyre table (tables\WhlSurf.tbd): friction, and the spray of a tread on a surface.
#include "game/functions.h"
#include "game/offset.h"
#include "game/surface_pairs.h"
#include "game/vehicle.h"

extern "C" {
extern char SurfaceRecord__vtable[];     // vtable of SurfaceRecord
extern char WheelSurfaceRecord__vtable[];     // vtables of WheelSurfaceRecord
extern char WheelSurfaceRecord__RecordTable_vtable[];
extern char WheelParticleRecord__vtable[];     // vtables of WheelParticleRecord
extern char WheelParticleRecord__RecordTable_vtable[];
}

// Frees the names and the cells that the editor side of a record holds.
template <class T> static inline void FreeRecordNames(RecordTable<T>& grid)
{
    for (int i = 0; i < grid.rowCount; i++) delete grid.rowNames[i];
    delete[] grid.rowNames;
    grid.rowNames = 0;
    grid.rowCount = 0;
    for (int i = 0; i < grid.columnCount; i++) delete grid.columnNames[i];
    delete[] grid.columnNames;
    grid.columnNames = 0;
    grid.columnCount = 0;
}
template <class T> static inline void FreeGridCells(RecordTable<T>& grid)
{
    if (grid.cells) {
        delete[] grid.cells;
        grid.cells = 0;
    }
}

// Gives the editor side of a record the size and copies of the row and column names of its pair table.
template <class Record> static inline void CopyRecordNames(Record* self)
{
    int i;
    FreeRecordNames(*self);
    FreeGridCells(*self);
    self->rowCount = ((SurfaceTable*)self->table)->rowCount;
    self->columnCount = ((SurfaceTable*)self->table)->columnCount;
    self->rowNames = new char*[self->rowCount];
    self->columnNames = new char*[self->columnCount];
    for (i = 0; i < self->rowCount; i++) {
        const char* name = WheelSurfaceTable__GetRowName((WheelSurfaceTable*)(SurfacePairTable*)self->table, i);
        if (name) {
            char** names = self->rowNames;
            names[i] = new char[strlen(name) + 1];
            strcpy(self->rowNames[i], name);
        }
    }
    for (i = 0; i < self->columnCount; i++) {
        const char* name = WheelSurfaceTable__GetColumnName((WheelSurfaceTable*)(SurfacePairTable*)self->table, i);
        if (name) {
            char** names = self->columnNames;
            names[i] = new char[strlen(name) + 1];
            strcpy(self->columnNames[i], name);
        }
    }
    self->cells = 0;
    self->Refresh();
}

// Friction

extern "C" {
// Constructor.
WheelSurfaceRecord* WheelSurfaceRecord__ctor(WheelSurfaceRecord* self)
{
    self->table = 0;
    self->next = 0;
    OFF(void*, self, 0x8) = SurfaceRecord__vtable;
    WheelSurfaceGrid__ctor((RecordTable<WheelSurface>*)((char*)self + 0xC));
    OFF(void*, self, 0xC) = WheelSurfaceRecord__RecordTable_vtable;
    OFF(void*, self, 0x8) = WheelSurfaceRecord__vtable;
    self->properties = 0;
    return self;
}

// Destructor.
void WheelSurfaceRecord__dtor(WheelSurfaceRecord* self, int flags)
{
    OFF(void*, self, 0xC) = WheelSurfaceRecord__RecordTable_vtable;
    OFF(void*, self, 0x8) = WheelSurfaceRecord__vtable;
    WheelSurfaceRecord__FreeCells(self);
    WheelSurfaceGrid__dtor((RecordTable<WheelSurface>*)((char*)self + 0xC), 0);
    SurfaceRecord__Destroy(self, flags);
}

// The friction of a tread on a surface type, 0 if the table has no such pair.
WheelSurface* WheelSurfaceRecord__Find(WheelSurfaceRecord* self, int tread, int surface)
{
    int pair = self->table->GetPair(tread, surface);
    if (pair >= 0) return self->properties + pair;
    return 0;
}
}

void WheelSurfaceRecord::AllocateCells(int count)
{
    if (properties) delete[] properties;
    properties = (WheelSurface*)operator new[](count * sizeof(WheelSurface));
    for (int i = 0; i < count; i++) {
        properties[i].latStaticCOF = 1.0f;
        properties[i].latDynamicCOF = 1.0f;
        properties[i].longStaticCOF = 1.0f;
        properties[i].longDynamicCOF = 1.0f;
        properties[i].rollDamping = 0.0f;
    }
}

int WheelSurfaceRecord::ReadProperty(const char* name, int pair)
{
    char text[80];
    F32 latStatic, latDynamic, longStatic, longDynamic, damping;
    if (strcasecmp(name, "latStaticCOF") == 0) {
        if (TableSet__ReadToken(table, text, sizeof(text)) > 0 && sscanf(text, "%f", &latStatic) == 1) {
            properties[pair].latStaticCOF = latStatic;
            return 1;
        }
    } else if (strcasecmp(name, "latDynamicCOF") == 0) {
        if (TableSet__ReadToken(table, text, sizeof(text)) > 0 && sscanf(text, "%f", &latDynamic) == 1) {
            properties[pair].latDynamicCOF = latDynamic;
            return 1;
        }
    } else if (strcasecmp(name, "longStaticCOF") == 0) {
        if (TableSet__ReadToken(table, text, sizeof(text)) > 0 && sscanf(text, "%f", &longStatic) == 1) {
            properties[pair].longStaticCOF = longStatic;
            return 1;
        }
    } else if (strcasecmp(name, "longDynamicCOF") == 0) {
        if (TableSet__ReadToken(table, text, sizeof(text)) > 0 && sscanf(text, "%f", &longDynamic) == 1) {
            properties[pair].longDynamicCOF = longDynamic;
            return 1;
        }
    } else if (strcasecmp(name, "rollDamping") == 0) {
        if (TableSet__ReadToken(table, text, sizeof(text)) > 0 && sscanf(text, "%f", &damping) == 1) {
            properties[pair].rollDamping = damping;
            return 1;
        }
    }
    return 0;
}

void WheelSurfaceRecord::WriteProperties(int pair)
{
    char text[80];
    sprintf(text, "latStaticCOF %f", properties[pair].latStaticCOF);
    TableFile__WriteToken(table, text, strlen(text));
    sprintf(text, "latDynamicCOF %f", properties[pair].latDynamicCOF);
    TableFile__WriteToken(table, text, strlen(text));
    sprintf(text, "longStaticCOF %f", properties[pair].longStaticCOF);
    TableFile__WriteToken(table, text, strlen(text));
    sprintf(text, "longDynamicCOF %f", properties[pair].longDynamicCOF);
    TableFile__WriteToken(table, text, strlen(text));
    sprintf(text, "rollDamping %f", properties[pair].rollDamping);
    TableFile__WriteToken(table, text, strlen(text));
}

extern "C" void WheelSurfaceRecord__FreeCells(WheelSurfaceRecord* self)
{
    if (self->properties) delete[] self->properties;
    self->properties = 0;
}

// Takes the names from the pair table once it is read.
extern "C" void WheelSurfaceRecord__CopyNames(WheelSurfaceRecord* self) { CopyRecordNames(self); }

void WheelSurfaceRecord::OnFirstChange() {}

static inline WheelSurface Cell(const WheelSurfaceRecord* self, int pair) { return self->properties[pair]; }

// Copies the values only to its own stack: `out` stays unchanged.
void WheelSurfaceRecord::GetCellOf(int row, int column, WheelSurface* out)
{
    int pair = table->GetPair(row, column);
    if (pair >= 0) Cell(this, pair);
}

void WheelSurfaceRecord::SetCellOf(int row, int column, const WheelSurface* v)
{
    int pair = table->GetPair(row, column);
    if (pair < 0) return;
    properties[pair].latStaticCOF = v->latStaticCOF;
    properties[pair].latDynamicCOF = v->latDynamicCOF;
    properties[pair].longStaticCOF = v->longStaticCOF;
    properties[pair].longDynamicCOF = v->longDynamicCOF;
    properties[pair].rollDamping = v->rollDamping;
}

int WheelSurfaceRecord::AddName(const char* name, int isRow) { return 1; }

// Writes the whole pair table, not only this record, to "tables/<name without extension>.tbd".
int WheelSurfaceRecord::Save(const char* name)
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

// Spray

extern "C" {
// Constructor.
WheelParticleRecord* WheelParticleRecord__ctor(WheelParticleRecord* self)
{
    self->table = 0;
    self->next = 0;
    OFF(void*, self, 0x8) = SurfaceRecord__vtable;
    WheelParticleGrid__ctor((RecordTable<U16>*)((char*)self + 0xC));
    OFF(void*, self, 0xC) = WheelParticleRecord__RecordTable_vtable;
    OFF(void*, self, 0x8) = WheelParticleRecord__vtable;
    self->sideSprayIDs = 0;
    return self;
}

// Destructor.
void WheelParticleRecord__dtor(WheelParticleRecord* self, int flags)
{
    OFF(void*, self, 0xC) = WheelParticleRecord__RecordTable_vtable;
    OFF(void*, self, 0x8) = WheelParticleRecord__vtable;
    WheelParticleRecord__FreeCells(self);
    WheelParticleGrid__dtor((RecordTable<U16>*)((char*)self + 0xC), 0);
    SurfaceRecord__Destroy(self, flags);
}
}

void WheelParticleRecord::AllocateCells(int count)
{
    if (sideSprayIDs) delete[] sideSprayIDs;
    sideSprayIDs = new U16[count];
    for (int i = 0; i < count; i++) sideSprayIDs[i] = 0xFFFF;
}

int WheelParticleRecord::ReadProperty(const char* name, int pair)
{
    char text[80];
    U32 id;
    if (!strcasecmp(name, "sideSprayID") && TableSet__ReadToken(table, text, sizeof(text)) > 0 && sscanf(text, "%u", &id) == 1) {
        sideSprayIDs[pair] = id;
        return 1;
    }
    return 0;
}

void WheelParticleRecord::WriteProperties(int pair)
{
    char text[80];
    sprintf(text, "sideSprayID %u", sideSprayIDs[pair]);
    TableFile__WriteToken(table, text, strlen(text));
}

extern "C" void WheelParticleRecord__FreeCells(WheelParticleRecord* self)
{
    if (self->sideSprayIDs) delete[] self->sideSprayIDs;
    self->sideSprayIDs = 0;
}

// Takes the names from the pair table once it is read.
extern "C" void WheelParticleRecord__CopyNames(WheelParticleRecord* self) { CopyRecordNames(self); }

void WheelParticleRecord::OnFirstChange() {}

// Looks up the pair and does nothing with it: `out` stays unchanged.
void WheelParticleRecord::GetCellOf(int row, int column, WheelParticle* out) { table->GetPair(row, column); }

void WheelParticleRecord::SetCellOf(int row, int column, const WheelParticle* v)
{
    int pair = table->GetPair(row, column);
    if (pair >= 0) sideSprayIDs[pair] = v->sideSprayID;
}

int WheelParticleRecord::AddName(const char* name, int isRow) { return 1; }

// Writes the whole pair table, not only this record, to "tables/<name without extension>.tbd".
int WheelParticleRecord::Save(const char* name)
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
