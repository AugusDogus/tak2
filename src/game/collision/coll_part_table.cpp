// The editor side of the table of particles for collisions (record type "CollPart"): cells with row and column names, kept
// in "var/<name>.var" files. collision/record_tables.cpp has the same functions for other tables. Between them are the
// destructors of the two maps of a water pool.
#define OWNS_8030531C
#include "game/functions.h"
#include "game/collision.h"
#include "game/files.h"
#include "game/offset.h"
#include "game/vtab.h"
#include "game/water.h"

typedef RecordTable<U16> CollPartGrid;

// Argument of Apply: the new contents for the cells of one row or one column.
struct CollPartEdit {
    S32 unk_0;
    S32 row;
    S32 column;
    S32 wholeRow;
    U16 cell;                       // 0x10
};

// RecordTableBase::Read as Load calls it, with the version of the file. The table does not look at the version.
struct CellReader {
    VS8(a) VS5(b)
    virtual int Read(void* file, void* cell, int size, int version);
};

extern "C" {
extern char lbl_8038B348[];         // vtable of CollPartGrid
extern char* lbl_80405994;          // the directory "var/"

void CollPartTable__SetPath(CollPartGrid* self, char* name);
void CollPartTable__AppendName(CollPartGrid* self, const char* name, GP(GP(char))* names, S32* count);
}

// Frees the names and the cells.
static inline void Clear(CollPartGrid* self)
{
    int i;
    for (i = 0; i < self->rowCount; i++) delete self->rowNames[i];
    delete[] self->rowNames;
    self->rowNames = 0;
    self->rowCount = 0;
    for (i = 0; i < self->columnCount; i++) delete self->columnNames[i];
    delete[] self->columnNames;
    self->columnNames = 0;
    self->columnCount = 0;
    if (self->cells) {
        delete[] self->cells;
        self->cells = 0;
    }
}

static inline void CopyName(char*& to, const char* name)
{
    to = new char[strlen(name) + 1];
    strcpy(to, name);
}

extern "C" {
// Constructor
CollPartGrid* CollPartTable__ctor(CollPartGrid* self)
{
    OFF(void*, self, 0) = lbl_8038B348;
    self->cells = 0;
    self->rowCount = 0;
    self->columnCount = 0;
    self->rowNames = 0;
    self->columnNames = 0;
    self->path = 0;
    self->ready = 0;
    return self;
}

// Destructor
void CollPartTable__dtor(CollPartGrid* self, int flags)
{
    OFF(void*, self, 0) = lbl_8038B348;
    delete self->path;
    Clear(self);
    if (flags & 1) delete (void*)self;
}

// Slot 11, which Refresh calls every time
void fn_80306B6C(CollPartGrid* self) {}

// Refresh: tells the table that its contents have changed, slot 11 every time, slot 12 only the first time.
void CollPartTable__Refresh(CollPartGrid* self)
{
    if (self->ready) {
        self->RecordTable_v11();
    } else {
        self->ready = 1;
        self->RecordTable_v11();
        self->RecordTable_v12();
    }
}
}

WaterPoolFloatMap::~WaterPoolFloatMap()
{
    if (data) MemFree(data);
}

WaterPoolByteMap::~WaterPoolByteMap()
{
    if (data) MemFree(data);
}

extern "C" {
// Cuts the extension off `name` and makes path from the rest.
void CollPartTable__SetPath(CollPartGrid* self, char* name)
{
    for (char* c = name; *c; c++) {
        if (*c == '.') {
            *c = 0;
            break;
        }
    }
    if (self->path) delete self->path;
    self->path = new char[strlen(name) + strlen(lbl_80405994) + 5];
    sprintf(self->path, "%s%s.var", lbl_80405994, name);
}

// Read: one cell
int CollPartTable__Read(CollPartGrid* self, void* file, void* cell, int size) { return File__Read(file, cell, size); }

// Load: replaces the contents by those of the file: version, number of rows and columns, the names with their lengths, the
// size of a cell in the file, the cells row by row. The table is empty when there is no such file.
int CollPartTable__Load_80306D80(CollPartGrid* self, char* name)
{
    Clear(self);
    CollPartTable__SetPath(self, name);
    void* file = File__Open_801BF5C4(self->path, File::kRead, 0);
    if (!file) {
        self->columnCount = 0;
        self->rowCount = 0;
    } else {
        S32 version;
        S32 size;
        int i;
        File__Read(file, &version, 4);
        File__Read(file, &self->rowCount, 4);
        File__Read(file, &self->columnCount, 4);
        self->rowNames = new char*[self->rowCount];
        self->columnNames = new char*[self->columnCount];
        for (i = 0; i < self->rowCount; i++) {
            File__Read(file, &size, 4);
            self->rowNames[i] = new char[size];
            File__Read(file, self->rowNames[i], size);
        }
        for (i = 0; i < self->columnCount; i++) {
            File__Read(file, &size, 4);
            self->columnNames[i] = new char[size];
            File__Read(file, self->columnNames[i], size);
        }
        self->cells = new U16[self->rowCount * self->columnCount];
        File__Read(file, &size, 4);
        for (i = 0; i < self->rowCount; i++)
            for (int j = 0; j < self->columnCount; j++)
                ((CellReader*)self)->Read(file, &self->cells[i * self->columnCount + j], size, version);
        if (file) File__Close(file, 3);
    }
    self->Refresh();
    return 1;
}

// Apply: gives all cells of a row, or of a column, the same contents.
int CollPartTable__Apply(CollPartGrid* self, CollPartEdit* edit)
{
    if (edit->wholeRow) {
        for (int i = 0; i < self->columnCount; i++) self->SetCellOf(edit->row, i, &edit->cell);
    } else {
        for (int i = 0; i < self->rowCount; i++) self->SetCellOf(i, edit->column, &edit->cell);
    }
    return 1;
}

// Save: writes the file that Load reads. Returns 0, with an error text that nobody sees, when there are no cells or the
// file cannot be written.
int CollPartTable__Save(CollPartGrid* self, char* name)
{
    char error[104];
    if (!self->cells) {
        sprintf(error, "Cannot save table <%s>.", self->GetTypeName());
        return 0;
    }
    CollPartTable__SetPath(self, name);
    void* file = File__Open_801BF5C4(self->path, File::kWrite, 0);
    if (!file) {
        sprintf(error, "Error creating '%s' for output.", (char*)self->path);
        return 0;
    }
    S32 version;
    S32 size;
    version = self->GetVersion();
    File__Write(file, (char*)&version, 4);
    File__Write(file, (char*)&self->rowCount, 4);
    File__Write(file, (char*)&self->columnCount, 4);
    for (int i = 0; i < self->rowCount; i++) {
        size = strlen(self->rowNames[i]) + 1;
        File__Write(file, (char*)&size, 4);
        File__Write(file, self->rowNames[i], size);
    }
    for (int i = 0; i < self->columnCount; i++) {
        size = strlen(self->columnNames[i]) + 1;
        File__Write(file, (char*)&size, 4);
        File__Write(file, self->columnNames[i], size);
    }
    size = sizeof(U16);
    File__Write(file, (char*)&size, 4);
    for (int row = 0; row < self->rowCount; row++)
        for (int column = 0; column < self->columnCount; column++)
            File__Write(file, (char*)&self->cells[row * self->columnCount + column], sizeof(U16));
    if (file) File__Close(file, 3);
    return 1;
}

// Adds a copy of `name` to an array of names.
void CollPartTable__AppendName(CollPartGrid* self, const char* name, GP(GP(char))* names, S32* count)
{
    char** grown = new char*[*count + 1];
    int i;
    for (i = 0; i < *count; i++) grown[i] = (*names)[i];
    CopyName(grown[i], name);
    if (*names) delete[] *names;
    *names = grown;
    (*count)++;
}

// AddName: adds a row or a column. Its cells are not set.
int CollPartTable__AddName(CollPartGrid* self, const char* name, int isRow)
{
    if (isRow) CollPartTable__AppendName(self, name, &self->rowNames, &self->rowCount);
    else CollPartTable__AppendName(self, name, &self->columnNames, &self->columnCount);
    U16* grown = new U16[self->rowCount * self->columnCount];
    int rows = self->rowCount, columns = self->columnCount;
    if (isRow) rows--;
    else columns--;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < columns; j++) grown[i * self->columnCount + j] = self->cells[i * columns + j];
    if (self->cells) delete[] self->cells;
    self->cells = grown;
    return 1;
}
}
