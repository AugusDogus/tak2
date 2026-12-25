#ifndef GAME_INLINE_RECORD_TABLE_H
#define GAME_INLINE_RECORD_TABLE_H
// Members of RecordTable (game/surface_pairs.h), for the units that have a record of a pair table. They take the place of the function
// templates of game/record_table.h, which the parts of the other units still use.
#include "game/collision.h"
#include "game/files.h"
#include "game/functions.h"
#include "game/surface_pairs.h"

// Argument of RecordTable::Apply: the new contents for the cells of one row or one column.
template <class T> struct TableEdit {
    S32 unk_0;
    S32 row;
    S32 column;
    S32 wholeRow;
    T cell;                         // 0x10
};

template <class T> char* RecordTable<T>::directory = "var/";

template <class T> RecordTable<T>::RecordTable()
{
    cells = 0;
    rowCount = 0;
    columnCount = 0;
    rowNames = 0;
    columnNames = 0;
    path = 0;
    ready = 0;
}

template <class T> inline void RecordTable<T>::FreeNames()
{
    int i;
    for (i = 0; i < rowCount; i++) delete rowNames[i];
    delete[] rowNames;
    rowNames = 0;
    rowCount = 0;
    for (i = 0; i < columnCount; i++) delete columnNames[i];
    delete[] columnNames;
    columnNames = 0;
    columnCount = 0;
}
template <class T> inline void RecordTable<T>::FreeCells()
{
    if (cells) {
        delete[] cells;
        cells = 0;
    }
}

template <class T> RecordTable<T>::~RecordTable()
{
    delete path;
    FreeNames();
    FreeCells();
}

template <class T> void RecordTable<T>::OnChanged() {}

// Tells the table that its contents have changed: slot 11 every time, slot 12 only the first time.
template <class T> void RecordTable<T>::Refresh()
{
    if (ready) {
        OnChanged();
    } else {
        ready = 1;
        OnChanged();
        OnFirstChange();
    }
}

// Cuts the extension off `name` and makes path from the rest.
template <class T> void RecordTable<T>::SetPath(char* name)
{
    for (char* c = name; *c; c++) {
        if (*c == '.') {
            *c = 0;
            break;
        }
    }
    if (path) delete path;
    path = new char[strlen(name) + strlen(directory) + 5];
    sprintf(path, "%s%s.var", directory, name);
}

template <class T> int RecordTable<T>::Read(void* file, void* cell, int size, int) { return File__Read((File*)file, cell, size); }

template <class T> inline int RecordTable<T>::Load(const char* name) { return LoadFile((char*)name); }

// Replaces the contents by those of the file: version, number of rows and columns, the names with their lengths, the size
// of a cell in the file, the cells row by row. The table is empty when there is no such file.
template <class T> int RecordTable<T>::LoadFile(char* name)
{
    FreeNames();
    FreeCells();
    SetPath(name);
    File* file = File__Open_801BF5C4(path, File::kRead, 0);
    if (!file) {
        columnCount = 0;
        rowCount = 0;
    } else {
        S32 version;
        S32 size;
        int i;
        File__Read(file, &version, 4);
        File__Read(file, &rowCount, 4);
        File__Read(file, &columnCount, 4);
        rowNames = new char*[rowCount];
        columnNames = new char*[columnCount];
        for (i = 0; i < rowCount; i++) {
            File__Read(file, &size, 4);
            rowNames[i] = new char[size];
            File__Read(file, rowNames[i], size);
        }
        for (i = 0; i < columnCount; i++) {
            File__Read(file, &size, 4);
            columnNames[i] = new char[size];
            File__Read(file, columnNames[i], size);
        }
        cells = new T[rowCount * columnCount];
        File__Read(file, &size, 4);
        for (i = 0; i < rowCount; i++)
            for (int j = 0; j < columnCount; j++) Read(file, &cells[i * columnCount + j], size, version);
        if (file) File__Close(file, 3);
    }
    Refresh();
    return 1;
}

// Gives all cells of a row, or of a column, the same contents.
template <class T> int RecordTable<T>::Apply(void* argument)
{
    TableEdit<T>* edit = (TableEdit<T>*)argument;
    if (edit->wholeRow) {
        for (int i = 0; i < columnCount; i++) SetCellOf(edit->row, i, &edit->cell);
    } else {
        for (int i = 0; i < rowCount; i++) SetCellOf(i, edit->column, &edit->cell);
    }
    return 1;
}

// Writes the file that LoadFile reads. Returns 0, with an error text that nobody sees, when there are no cells or the file cannot be
// written.
template <class T> int RecordTable<T>::Save(const char* name)
{
    char error[104];
    if (!cells) {
        sprintf(error, "Cannot save table <%s>.", GetTypeName());
        return 0;
    }
    SetPath((char*)name);
    File* file = File__Open_801BF5C4(path, File::kWrite, 0);
    if (!file) {
        sprintf(error, "Error creating '%s' for output.", (char*)path);
        return 0;
    }
    S32 version;
    S32 size;
    version = GetVersion();
    File__Write(file, &version, 4);
    File__Write(file, &rowCount, 4);
    File__Write(file, &columnCount, 4);
    for (int i = 0; i < rowCount; i++) {
        size = strlen(rowNames[i]) + 1;
        File__Write(file, &size, 4);
        File__Write(file, rowNames[i], size);
    }
    for (int i = 0; i < columnCount; i++) {
        size = strlen(columnNames[i]) + 1;
        File__Write(file, &size, 4);
        File__Write(file, columnNames[i], size);
    }
    size = sizeof(T);
    File__Write(file, &size, 4);
    for (int row = 0; row < rowCount; row++)
        for (int column = 0; column < columnCount; column++) File__Write(file, &cells[row * columnCount + column], sizeof(T));
    if (file) File__Close(file, 3);
    return 1;
}

inline void CopyName(char*& to, const char* name)
{
    to = new char[strlen(name) + 1];
    strcpy(to, name);
}
// Adds a copy of `name` to an array of names.
template <class T> void RecordTable<T>::AppendName(const char* name, GP(GP(GP(char))) names, S32* count)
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
template <class T> int RecordTable<T>::AddName(const char* name, int isRow)
{
    if (isRow) AppendName(name, &rowNames, &rowCount);
    else AppendName(name, &columnNames, &columnCount);
    T* grown = new T[rowCount * columnCount];
    int rows = rowCount, columns = columnCount;
    if (isRow) rows--;
    else columns--;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < columns; j++) grown[i * columnCount + j] = cells[i * columns + j];
    if (cells) delete[] cells;
    cells = grown;
    return 1;
}

template <class T> inline T* RecordTable<T>::GetCell(int row, int column) { return &cells[row * columnCount + column]; }

// Gives the editor side of a record the size and copies of the row and column names of its pair table.
inline SurfacePairMap* PairMap(const SurfaceRecord* record) { return (SurfacePairMap*)(SurfacePairTable*)record->table; }
template <class Record> inline void CopyPairNames(Record* self)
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
