#ifndef GAME_RECORD_TABLE_H
#define GAME_RECORD_TABLE_H
// The functions of the editor side of the surface records (RecordTable in game/collision.h): tables of cells with row and column names,
// kept in "var/<name>.var" files. The game has a copy of each function for every type of cell; the source files make them from these.
//
// The templates call SetPath, AppendName and Directory, which the source file overloads for its tables: SetPath and AppendName are the
// functions of the table, Directory is the name of the directory.
#include "game/collision.h"
#include "game/files.h"
#include "game/functions.h"
#include "game/offset.h"
#include "game/surface_pairs.h"

// Argument of RecordTableBase::Apply: the new contents for the cells of one row or one column.
template <class T> struct RecordEdit {
    S32 unk_0;
    S32 row;
    S32 column;
    S32 wholeRow;
    T cell;                         // 0x10
};

template <class T> inline RecordTable<T>* Construct(RecordTable<T>* self, void* vtable)
{
    OFF(void*, self, 0) = vtable;
    self->cells = 0;
    self->rowCount = 0;
    self->columnCount = 0;
    self->rowNames = 0;
    self->columnNames = 0;
    self->path = 0;
    self->ready = 0;
    return self;
}

template <class T> inline void FreeNames(RecordTable<T>& table)
{
    int i;
    for (i = 0; i < table.rowCount; i++) delete table.rowNames[i];
    delete[] table.rowNames;
    table.rowNames = 0;
    table.rowCount = 0;
    for (i = 0; i < table.columnCount; i++) delete table.columnNames[i];
    delete[] table.columnNames;
    table.columnNames = 0;
    table.columnCount = 0;
}
template <class T> inline void FreeCells(RecordTable<T>& table)
{
    if (table.cells) {
        delete[] table.cells;
        table.cells = 0;
    }
}
template <class T> inline void Clear(RecordTable<T>* self)
{
    FreeNames(*self);
    FreeCells(*self);
}

template <class T> inline void Destroy(RecordTable<T>* self, int flags, void* vtable)
{
    OFF(void*, self, 0) = vtable;
    delete self->path;
    Clear(self);
    if (flags & 1) delete (void*)self;
}

// Tells the table that its contents have changed: slot 11 every time, slot 12 only the first time.
template <class T> inline void RefreshTable(RecordTable<T>* self)
{
    if (self->ready) {
        self->OnChanged();
    } else {
        self->ready = 1;
        self->OnChanged();
        self->OnFirstChange();
    }
}

// Cuts the extension off `name` and makes path from the rest.
template <class T> inline void MakePath(RecordTable<T>* self, char* name)
{
    for (char* c = name; *c; c++) {
        if (*c == '.') {
            *c = 0;
            break;
        }
    }
    if (self->path) delete self->path;
    self->path = new char[strlen(name) + strlen(Directory(self)) + 5];
    sprintf(self->path, "%s%s.var", Directory(self), name);
}

// Replaces the contents by those of the file: version, number of rows and columns, the names with their lengths, the size
// of a cell in the file, the cells row by row. The table is empty when there is no such file.
template <class T> inline int LoadTable(RecordTable<T>* self, char* name)
{
    Clear(self);
    SetPath(self, name);
    File* file = File__Open_801BF5C4(self->path, File::kRead, 0);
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
        self->cells = (T*)operator new[](self->rowCount * self->columnCount * sizeof(T));
        File__Read(file, &size, 4);
        for (i = 0; i < self->rowCount; i++)
            for (int j = 0; j < self->columnCount; j++)
                self->Read(file, &self->cells[i * self->columnCount + j], size, version);
        if (file) File__Close(file, 3);
    }
    self->Refresh();
    return 1;
}

// Gives all cells of a row, or of a column, the same contents.
template <class T> inline int ApplyEdit(RecordTable<T>* self, RecordEdit<T>* edit)
{
    if (edit->wholeRow) {
        for (int i = 0; i < self->columnCount; i++) self->SetCellOf(edit->row, i, &edit->cell);
    } else {
        for (int i = 0; i < self->rowCount; i++) self->SetCellOf(i, edit->column, &edit->cell);
    }
    return 1;
}

// Writes the file that LoadTable reads. Returns 0, with an error text that nobody sees, when there are no cells or the
// file cannot be written.
template <class T> inline int SaveTable(RecordTable<T>* self, char* name)
{
    char error[104];
    if (!self->cells) {
        sprintf(error, "Cannot save table <%s>.", self->GetTypeName());
        return 0;
    }
    SetPath(self, name);
    File* file = File__Open_801BF5C4(self->path, File::kWrite, 0);
    if (!file) {
        sprintf(error, "Error creating '%s' for output.", (char*)self->path);
        return 0;
    }
    S32 version;
    S32 size;
    version = self->GetVersion();
    File__Write(file, &version, 4);
    File__Write(file, &self->rowCount, 4);
    File__Write(file, &self->columnCount, 4);
    for (int i = 0; i < self->rowCount; i++) {
        size = strlen(self->rowNames[i]) + 1;
        File__Write(file, &size, 4);
        File__Write(file, self->rowNames[i], size);
    }
    for (int i = 0; i < self->columnCount; i++) {
        size = strlen(self->columnNames[i]) + 1;
        File__Write(file, &size, 4);
        File__Write(file, self->columnNames[i], size);
    }
    size = sizeof(T);
    File__Write(file, &size, 4);
    for (int row = 0; row < self->rowCount; row++)
        for (int column = 0; column < self->columnCount; column++)
            File__Write(file, &self->cells[row * self->columnCount + column], sizeof(T));
    if (file) File__Close(file, 3);
    return 1;
}

inline void CopyName(char*& to, const char* name)
{
    to = new char[strlen(name) + 1];
    strcpy(to, name);
}
// Adds a copy of `name` to an array of names.
inline void AppendTo(const char* name, GP(GP(char))* names, S32* count)
{
    char** grown = new char*[*count + 1];
    int i;
    for (i = 0; i < *count; i++) grown[i] = (*names)[i];
    CopyName(grown[i], name);
    if (*names) delete[] *names;
    *names = grown;
    (*count)++;
}

// Adds a row or a column. Its cells are not set.
template <class T> inline int AddRowOrColumn(RecordTable<T>* self, const char* name, int isRow)
{
    if (isRow) AppendName(self, name, &self->rowNames, &self->rowCount);
    else AppendName(self, name, &self->columnNames, &self->columnCount);
    T* grown = (T*)operator new[](self->rowCount * self->columnCount * sizeof(T));
    int rows = self->rowCount, columns = self->columnCount;
    if (isRow) rows--;
    else columns--;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < columns; j++) grown[i * self->columnCount + j] = self->cells[i * columns + j];
    if (self->cells) delete[] self->cells;
    self->cells = grown;
    return 1;
}

// Gives the editor side of a record the size and copies of the row and column names of its pair table.
inline SurfacePairMap* PairMap(const SurfaceRecord* record) { return (SurfacePairMap*)(SurfacePairTable*)record->table; }
template <class Record> inline void CopyNames(Record* self)
{
    self->rowCount = PairMap(self)->rowCount;
    self->columnCount = PairMap(self)->columnCount;
    self->rowNames = new char*[self->rowCount];
    self->columnNames = new char*[self->columnCount];
    int i;
    for (i = 0; i < self->rowCount; i++) {
        const char* name = SurfacePairMap__GetRowName(PairMap(self), i);
        if (name) {
            char** names = self->rowNames;
            names[i] = new char[strlen(name) + 1];
            strcpy(self->rowNames[i], name);
        }
    }
    for (i = 0; i < self->columnCount; i++) {
        const char* name = SurfacePairMap__GetColumnName(PairMap(self), i);
        if (name) {
            char** names = self->columnNames;
            names[i] = new char[strlen(name) + 1];
            strcpy(self->columnNames[i], name);
        }
    }
    self->cells = 0;
    self->Refresh();
}

#endif
