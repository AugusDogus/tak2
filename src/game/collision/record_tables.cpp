// The editor side of the surface records: tables of cells with row and column names, kept in "var/<name>.var" files. The
// same functions for three types of cells: tyre friction, tyre spray and the movement of the avatar.
#define OWNS_8017C720
#include "game/functions.h"
#include "game/collision.h"
#include "game/files.h"
#include "game/offset.h"
#include "game/vehicle.h"
#include "game/vtab.h"

typedef RecordTable<WheelSurface> WheelFrictionGrid;
typedef RecordTable<U16> WheelSprayGrid;        // the ids of WheelParticle, 2 bytes each
typedef RecordTable<AvatarSurface> AvatarSurfaceGrid;

// Argument of Apply: the new contents for the cells of one row or one column.
template <class T> struct RecordEdit {
    S32 unk_0;
    S32 row;
    S32 column;
    S32 wholeRow;
    T cell;                         // 0x10
};

// RecordTableBase::Read as LoadTable calls it, with the version of the file. None of the three tables looks at the version.
struct CellReader {
    VS8(a) VS5(b)
    virtual int Read(void* file, void* cell, int size, int version);
};

extern "C" {
extern char lbl_80366570[];         // vtable of WheelFrictionGrid
extern char lbl_80366438[];         // vtable of WheelSprayGrid
extern char lbl_8036AE08[];         // vtable of AvatarSurfaceGrid
extern char* lbl_8040519C;          // the directory "var/", one for each type
extern char* lbl_804051A0;
extern char* lbl_804051A4;

void WheelParticleGrid__SetPath(WheelSprayGrid* self, char* name);
void WheelParticleGrid__AppendName(WheelSprayGrid* self, const char* name, GP(GP(char))* names, S32* count);
void WheelSurfaceGrid__SetPath(WheelFrictionGrid* self, char* name);
void WheelSurfaceGrid__AppendName(WheelFrictionGrid* self, const char* name, GP(GP(char))* names, S32* count);
void AvatarSurfaceGrid__SetPath(AvatarSurfaceGrid* self, char* name);
void AvatarSurfaceGrid__AppendName(AvatarSurfaceGrid* self, const char* name, GP(GP(char))* names, S32* count);
}

static inline char* Directory(WheelSprayGrid*) { return lbl_8040519C; }
static inline char* Directory(WheelFrictionGrid*) { return lbl_804051A0; }
static inline char* Directory(AvatarSurfaceGrid*) { return lbl_804051A4; }

static inline void SetPath(WheelSprayGrid* self, char* name) { WheelParticleGrid__SetPath(self, name); }
static inline void SetPath(WheelFrictionGrid* self, char* name) { WheelSurfaceGrid__SetPath(self, name); }
static inline void SetPath(AvatarSurfaceGrid* self, char* name) { AvatarSurfaceGrid__SetPath(self, name); }

static inline void AppendName(WheelSprayGrid* self, const char* name, GP(GP(char))* names, S32* count)
{
    WheelParticleGrid__AppendName(self, name, names, count);
}
static inline void AppendName(WheelFrictionGrid* self, const char* name, GP(GP(char))* names, S32* count)
{
    WheelSurfaceGrid__AppendName(self, name, names, count);
}
static inline void AppendName(AvatarSurfaceGrid* self, const char* name, GP(GP(char))* names, S32* count)
{
    AvatarSurfaceGrid__AppendName(self, name, names, count);
}

template <class T> static inline RecordTable<T>* Construct(RecordTable<T>* self, void* vtable)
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

// Frees the names and the cells.
template <class T> static inline void Clear(RecordTable<T>* self)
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

template <class T> static inline void Destroy(RecordTable<T>* self, int flags, void* vtable)
{
    OFF(void*, self, 0) = vtable;
    delete self->path;
    Clear(self);
    if (flags & 1) delete (void*)self;
}

// Tells the table that its contents have changed: slot 11 every time, slot 12 only the first time.
template <class T> static inline void RefreshTable(RecordTable<T>* self)
{
    if (self->ready) {
        self->RecordTable_v11();
    } else {
        self->ready = 1;
        self->RecordTable_v11();
        self->RecordTable_v12();
    }
}

// Cuts the extension off `name` and makes path from the rest.
template <class T> static inline void MakePath(RecordTable<T>* self, char* name)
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
template <class T> static inline int LoadTable(RecordTable<T>* self, char* name)
{
    Clear(self);
    SetPath(self, name);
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
        self->cells = (T*)operator new[](self->rowCount * self->columnCount * sizeof(T));
        File__Read(file, &size, 4);
        for (i = 0; i < self->rowCount; i++)
            for (int j = 0; j < self->columnCount; j++)
                ((CellReader*)self)->Read(file, &self->cells[i * self->columnCount + j], size, version);
        if (file) File__Close(file, 3);
    }
    self->Refresh();
    return 1;
}

// Gives all cells of a row, or of a column, the same contents.
template <class T> static inline int ApplyEdit(RecordTable<T>* self, RecordEdit<T>* edit)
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
template <class T> static inline int SaveTable(RecordTable<T>* self, char* name)
{
    char error[104];
    if (!self->cells) {
        sprintf(error, "Cannot save table <%s>.", self->GetTypeName());
        return 0;
    }
    SetPath(self, name);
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
    size = sizeof(T);
    File__Write(file, (char*)&size, 4);
    for (int row = 0; row < self->rowCount; row++)
        for (int column = 0; column < self->columnCount; column++)
            File__Write(file, (char*)&self->cells[row * self->columnCount + column], sizeof(T));
    if (file) File__Close(file, 3);
    return 1;
}

static inline void CopyName(char*& to, const char* name)
{
    to = new char[strlen(name) + 1];
    strcpy(to, name);
}
// Adds a copy of `name` to an array of names.
static inline void AppendTo(const char* name, GP(GP(char))* names, S32* count)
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
template <class T> static inline int AddRowOrColumn(RecordTable<T>* self, const char* name, int isRow)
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

extern "C" {
// Constructors, destructors, slots 11 and 10 (Refresh)
WheelFrictionGrid* WheelSurfaceGrid__ctor(WheelFrictionGrid* self) { return Construct(self, lbl_80366570); }
void WheelSurfaceGrid__dtor(WheelFrictionGrid* self, int flags) { Destroy(self, flags, lbl_80366570); }
void fn_8017E068(WheelFrictionGrid* self) {}
void WheelSurfaceGrid__Refresh(WheelFrictionGrid* self) { RefreshTable(self); }

WheelSprayGrid* WheelParticleGrid__ctor(WheelSprayGrid* self) { return Construct(self, lbl_80366438); }
void WheelParticleGrid__dtor(WheelSprayGrid* self, int flags) { Destroy(self, flags, lbl_80366438); }
void fn_8017E22C(WheelSprayGrid* self) {}
void WheelParticleGrid__Refresh(WheelSprayGrid* self) { RefreshTable(self); }

AvatarSurfaceGrid* AvatarSurfaceGrid__ctor(AvatarSurfaceGrid* self) { return Construct(self, lbl_8036AE08); }
void AvatarSurfaceGrid__dtor(AvatarSurfaceGrid* self, int flags) { Destroy(self, flags, lbl_8036AE08); }

// Tyre spray
void WheelParticleGrid__SetPath(WheelSprayGrid* self, char* name) { MakePath(self, name); }
int WheelParticleGrid__Read(WheelSprayGrid* self, void* file, void* cell, int size) { return File__Read(file, cell, size); }
int WheelParticleGrid__Load(WheelSprayGrid* self, char* name) { return LoadTable(self, name); }
int WheelParticleGrid__Apply(WheelSprayGrid* self, RecordEdit<U16>* edit) { return ApplyEdit(self, edit); }
int WheelParticleGrid__Save(WheelSprayGrid* self, char* name) { return SaveTable(self, name); }
void WheelParticleGrid__AppendName(WheelSprayGrid* self, const char* name, GP(GP(char))* names, S32* count) { AppendTo(name, names, count); }
int WheelParticleGrid__AddName(WheelSprayGrid* self, const char* name, int isRow) { return AddRowOrColumn(self, name, isRow); }

// Tyre friction
void WheelSurfaceGrid__SetPath(WheelFrictionGrid* self, char* name) { MakePath(self, name); }
int WheelSurfaceGrid__Read(WheelFrictionGrid* self, void* file, void* cell, int size) { return File__Read(file, cell, size); }
int WheelSurfaceGrid__Load(WheelFrictionGrid* self, char* name) { return LoadTable(self, name); }
int WheelSurfaceGrid__Apply(WheelFrictionGrid* self, RecordEdit<WheelSurface>* edit) { return ApplyEdit(self, edit); }
int WheelSurfaceGrid__Save(WheelFrictionGrid* self, char* name) { return SaveTable(self, name); }
void WheelSurfaceGrid__AppendName(WheelFrictionGrid* self, const char* name, GP(GP(char))* names, S32* count) { AppendTo(name, names, count); }
int WheelSurfaceGrid__AddName(WheelFrictionGrid* self, const char* name, int isRow) { return AddRowOrColumn(self, name, isRow); }

// Movement of the avatar
void AvatarSurfaceGrid__SetPath(AvatarSurfaceGrid* self, char* name) { MakePath(self, name); }
void fn_8017F67C(AvatarSurfaceGrid* self) {}
void AvatarSurfaceGrid__Refresh(AvatarSurfaceGrid* self) { RefreshTable(self); }
int AvatarSurfaceGrid__Read(AvatarSurfaceGrid* self, void* file, void* cell, int size) { return File__Read(file, cell, size); }
int AvatarSurfaceGrid__Load(AvatarSurfaceGrid* self, char* name) { return LoadTable(self, name); }
int AvatarSurfaceGrid__Apply(AvatarSurfaceGrid* self, RecordEdit<AvatarSurface>* edit) { return ApplyEdit(self, edit); }
int AvatarSurfaceGrid__Save(AvatarSurfaceGrid* self, char* name) { return SaveTable(self, name); }
void AvatarSurfaceGrid__AppendName(AvatarSurfaceGrid* self, const char* name, GP(GP(char))* names, S32* count) { AppendTo(name, names, count); }
int AvatarSurfaceGrid__AddName(AvatarSurfaceGrid* self, const char* name, int isRow) { return AddRowOrColumn(self, name, isRow); }
}
