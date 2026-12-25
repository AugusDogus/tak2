// SurfSurfRecord, the bounce and the slide of every pair of surface types (tables\SurfSurf.tbd), and its editor side, a table
// of cells that is kept in a .var file.
#define OWNS_801AEEB4
#include "game/functions.h"
#include "game/offset.h"
#include "game/rigid_body.h"
#include "game/vtab.h"

typedef RecordTable<SurfacePair> SurfacePairGrid;

// SurfacePairGrid::Read as it is called: with the version of the file.
struct VersionedReader {
    VS8(a) VS5(b)
    virtual int Read(File* file, SurfacePair* cell, int size, int version);
};

// Argument of Apply: a value for all cells of a row or column.
struct SurfaceEdit {
    S32 unk_00;
    S32 row;                // 0x04, with isRow
    S32 column;             // 0x08, without it
    S32 isRow;              // 0x0C
    SurfacePair value;      // 0x10
};

extern "C" {
extern char lbl_8037B8C0[];     // vtable of SurfaceRecord
extern char lbl_80379520[];     // vtables of SurfSurfRecord
extern char lbl_803795A0[];
extern char lbl_80379610[];     // vtable of SurfacePairGrid
extern GP(char) lbl_804055D4;   // directory of the .var files, "var/"

// Reads the rest of the line of the table file.
int ReadValue(SurfacePairTable* table, char* buf, int size) asm("TableSet__ReadToken");
void WriteText(SurfacePairTable* table, const char* text, int length) asm("TableFile__WriteToken");
int WriteTable(SurfacePairTable* table, const char* path) asm("TableSet__Save");
char* GetRowName(SurfacePairTable* table, int row) asm("SurfacePairMap__GetRowName");
char* GetColumnName(SurfacePairTable* table, int column) asm("SurfacePairMap__GetColumnName");
int WriteData(void* file, const void* data, int size) asm("File__Write");

SurfacePairGrid* SurfSurfGrid__Construct(SurfacePairGrid* self);
void SurfSurfGrid__Destroy(SurfacePairGrid* self, int flags);
void SurfSurfGrid__SetPath(SurfacePairGrid* self, char* name);
void SurfSurfGrid__AppendName(SurfacePairGrid* self, const char* name, GP(char)** names, S32* count);
}

// Frees the names and the cells.
static inline void FreeNames(SurfacePairGrid& grid)
{
    int i;
    for (i = 0; i < grid.rowCount; i++) delete grid.rowNames[i];
    if (grid.rowNames) delete[] grid.rowNames;
    grid.rowNames = 0;
    grid.rowCount = 0;
    for (i = 0; i < grid.columnCount; i++) delete grid.columnNames[i];
    if (grid.columnNames) delete[] grid.columnNames;
    grid.columnNames = 0;
    grid.columnCount = 0;
}
static inline void FreeCells(SurfacePairGrid& grid)
{
    if (grid.cells) {
        delete[] grid.cells;
        grid.cells = 0;
    }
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
        if (ReadValue(table, text, sizeof(text)) > 0 && sscanf(text, "%d", &type) == 1) {
            properties[pair].collisionType = type;
            return 1;
        }
    } else if (!strcasecmp(name, "cor")) {
        if (ReadValue(table, text, sizeof(text)) > 0 && sscanf(text, "%f", &cor) == 1) {
            properties[pair].cor = cor;
            return 1;
        }
    } else if (!strcasecmp(name, "cog")) {
        if (ReadValue(table, text, sizeof(text)) > 0 && sscanf(text, "%f", &cog) == 1) {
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
    WriteText(table, text, strlen(text));
    sprintf(text, "cor %f", properties[pair].cor);
    WriteText(table, text, strlen(text));
    sprintf(text, "cog %f", properties[pair].cog);
    WriteText(table, text, strlen(text));
}

void SurfSurfRecord::FreeCells()
{
    if (properties) delete[] properties;
    properties = 0;
}

// Gives the editor side the size and copies of the names of the pair table. SurfSurf__FreeNames frees them.
extern "C" void SurfSurf__CopyNames(SurfSurfRecord* self)
{
    self->rowCount = ((SurfacePairMap*)(SurfacePairTable*)self->table)->rowCount;
    self->columnCount = ((SurfacePairMap*)(SurfacePairTable*)self->table)->columnCount;
    self->rowNames = new char*[self->rowCount];
    self->columnNames = new char*[self->columnCount];
    int i;
    for (i = 0; i < self->rowCount; i++) {
        char* name = GetRowName(self->table, i);
        if (name) {
            char** names = self->rowNames;
            names[i] = new char[strlen(name) + 1];
            strcpy(self->rowNames[i], name);
        }
    }
    for (i = 0; i < self->columnCount; i++) {
        char* name = GetColumnName(self->table, i);
        if (name) {
            char** names = self->columnNames;
            names[i] = new char[strlen(name) + 1];
            strcpy(self->columnNames[i], name);
        }
    }
    self->cells = 0;
    self->Refresh();
}

extern "C" void SurfSurf__FreeNames(SurfSurfRecord* self)
{
    FreeNames(*self);
    FreeCells(*self);
}

void SurfSurfRecord::RecordTable_v12() {}

// The original copies the values only to its own stack: `out` stays unchanged.
void SurfSurfRecord::GetCellOf(int row, int column, SurfacePair* out)
{
    int pair = SurfacePairMap__GetCompactPairIndex(table, row, column);
    if (pair >= 0) {
        SurfacePair cell;
        cell.collisionType = properties[pair].collisionType;
        cell.cor = properties[pair].cor;
        cell.cog = properties[pair].cog;
    }
}

void SurfSurfRecord::SetCellOf(int row, int column, const SurfacePair* v)
{
    int pair = SurfacePairMap__GetCompactPairIndex(table, row, column);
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
    WriteTable(table, path);
    return 1;
}

// The methods of RecordTable<SurfacePair>, with the slot of its vtable where they have one.

extern "C" {
// Constructor.
SurfacePairGrid* SurfSurfGrid__Construct(SurfacePairGrid* self)
{
    OFF(void*, self, 0) = lbl_80379610;
    self->cells = 0;
    self->rowCount = 0;
    self->columnCount = 0;
    self->rowNames = 0;
    self->columnNames = 0;
    self->path = 0;
    self->ready = 0;
    return self;
}

// Destructor, slot 6.
void SurfSurfGrid__Destroy(SurfacePairGrid* self, int flags)
{
    OFF(void*, self, 0) = lbl_80379610;
    delete self->path;
    FreeNames(*self);
    FreeCells(*self);
    if (flags & 1) Heap_Delete(self);
}

// Slot 11.
void fn_801B526C(SurfacePairGrid* self) {}

// Refresh, slot 10: the first call sets the table up.
void SurfSurfGrid__Refresh(SurfacePairGrid* self)
{
    if (self->ready) self->RecordTable_v11();
    else {
        self->ready = 1;
        self->RecordTable_v11();
        self->RecordTable_v12();
    }
}

// Sets path to the .var file of a table; cuts the extension off `name`.
void SurfSurfGrid__SetPath(SurfacePairGrid* self, char* name)
{
    for (char* p = name; *p; p++) {
        if (*p == '.') {
            *p = 0;
            break;
        }
    }
    if (self->path) delete self->path;
    self->path = new char[strlen(name) + strlen(lbl_804055D4) + 5];
    sprintf(self->path, "%s%s.var", lbl_804055D4, name);
}

// Read, slot 13: one cell of the file.
int SurfSurfGrid__ReadCell(SurfacePairGrid* self, void* file, void* cell, int size) { return File__Read(file, cell, size); }

// Loads the names and the cells from the .var file; the table is empty if there is no such file.
int SurfSurfGrid__LoadFile(SurfacePairGrid* self, char* name)
{
    int i;
    FreeNames(*self);
    FreeCells(*self);
    SurfSurfGrid__SetPath(self, name);
    File* file = (File*)File__Open_801BF5C4(self->path, File::kRead, 0);
    if (!file) {
        self->columnCount = 0;
        self->rowCount = 0;
    } else {
        int version;
        int length;
        File__Read(file, &version, 4);
        File__Read(file, &self->rowCount, 4);
        File__Read(file, &self->columnCount, 4);
        self->rowNames = (GP(char)*)new char[self->rowCount * 4];
        self->columnNames = (GP(char)*)new char[self->columnCount * 4];
        for (i = 0; i < self->rowCount; i++) {
            File__Read(file, &length, 4);
            self->rowNames[i] = new char[length];
            File__Read(file, self->rowNames[i], length);
        }
        for (i = 0; i < self->columnCount; i++) {
            File__Read(file, &length, 4);
            self->columnNames[i] = new char[length];
            File__Read(file, self->columnNames[i], length);
        }
        self->cells = (SurfacePair*)new char[self->rowCount * self->columnCount * sizeof(SurfacePair)];
        File__Read(file, &length, 4);
        for (i = 0; i < self->rowCount; i++)
            for (int j = 0; j < self->columnCount; j++)
                ((VersionedReader*)self)->Read(file, &self->cells[i * self->columnCount + j], length, version);
        if (file) File__Close(file, 3);
    }
    self->Refresh();
    return 1;
}

// Apply, slot 5: gives one value to a whole row or column.
int SurfSurfGrid__ApplyEdit(SurfacePairGrid* self, SurfaceEdit* edit)
{
    if (edit->isRow) {
        for (int i = 0; i < self->columnCount; i++) self->SetCellOf(edit->row, i, &edit->value);
    } else {
        for (int i = 0; i < self->rowCount; i++) self->SetCellOf(i, edit->column, &edit->value);
    }
    return 1;
}

// Save, slot 2: writes the .var file. 0 without cells or if the file cannot be made; the message is not shown.
int SurfSurfGrid__SaveFile(SurfacePairGrid* self, char* name)
{
    char message[100];
    if (!self->cells) {
        sprintf(message, "Cannot save table <%s>.", self->GetTypeName());
        return 0;
    }
    SurfSurfGrid__SetPath(self, name);
    void* file = File__Open_801BF5C4(self->path, File::kWrite, 0);
    if (!file) {
        sprintf(message, "Error creating '%s' for output.", (char*)self->path);
        return 0;
    }
    int version;
    int i;
    int length;
    version = self->GetVersion();
    WriteData(file, &version, 4);
    WriteData(file, &self->rowCount, 4);
    WriteData(file, &self->columnCount, 4);
    for (i = 0; i < self->rowCount; i++) {
        length = strlen(self->rowNames[i]) + 1;
        WriteData(file, &length, 4);
        WriteData(file, self->rowNames[i], length);
    }
    for (i = 0; i < self->columnCount; i++) {
        length = strlen(self->columnNames[i]) + 1;
        WriteData(file, &length, 4);
        WriteData(file, self->columnNames[i], length);
    }
    length = sizeof(SurfacePair);
    WriteData(file, &length, 4);
    for (i = 0; i < self->rowCount; i++)
        for (int j = 0; j < self->columnCount; j++)
            WriteData(file, &self->cells[i * self->columnCount + j], sizeof(SurfacePair));
    if (file) File__Close(file, 3);
    return 1;
}
}

static inline void CopyString(GP(char)& to, const char* from)
{
    to = new char[strlen(from) + 1];
    strcpy(to, from);
}

extern "C" {
// Appends a copy of a name to an array of names.
void SurfSurfGrid__AppendName(SurfacePairGrid* self, const char* name, GP(char)** names, S32* count)
{
    GP(char)* grown = new GP(char)[*count + 1];
    int i;
    for (i = 0; i < *count; i++) grown[i] = (*names)[i];
    CopyString(grown[i], name);
    if (*names) delete[] *names;
    *names = grown;
    ++*count;
}

// AddName, slot 4: adds a row or a column. Its cells are not set.
int SurfSurfGrid__AddName(SurfacePairGrid* self, const char* name, int isRow)
{
    if (isRow) SurfSurfGrid__AppendName(self, name, &self->rowNames, &self->rowCount);
    else SurfSurfGrid__AppendName(self, name, &self->columnNames, &self->columnCount);
    SurfacePair* cells = (SurfacePair*)new char[self->rowCount * self->columnCount * sizeof(SurfacePair)];
    int rows = self->rowCount, columns = self->columnCount;
    if (isRow) rows = rows - 1;
    else columns = columns - 1;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < columns; j++) cells[i * self->columnCount + j] = self->cells[i * columns + j];
    if (self->cells) delete[] self->cells;
    self->cells = cells;
    return 1;
}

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
