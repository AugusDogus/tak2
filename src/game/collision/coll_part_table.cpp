// The editor side of the table of particles for collisions (record type "CollPart"): cells with row and column names, kept
// in "var/<name>.var" files, made from the templates of game/record_table.h. Between them are the destructors of the two maps of a
// water pool.
#include "game/functions.h"
#include "game/collision.h"
#include "game/record_table.h"
#include "game/surface_pairs.h"
#include "game/water.h"

typedef RecordTable<U16> CollPartGrid;

extern "C" {
extern char lbl_8038B348[];         // vtable of CollPartGrid
extern char* gCollPartDirectory;          // the directory "var/"
}

static inline char* Directory(CollPartGrid*) { return gCollPartDirectory; }
static inline void SetPath(CollPartGrid* self, char* name) { CollPartTable__SetPath(self, name); }
static inline void AppendName(CollPartGrid* self, const char* name, GP(GP(char))* names, S32* count)
{
    CollPartTable__AppendName(self, name, names, count);
}

extern "C" {
// Constructor, destructor, slots 11 and 10 (Refresh)
CollPartGrid* CollPartTable__ctor(CollPartGrid* self) { return Construct(self, lbl_8038B348); }
void CollPartTable__dtor(CollPartGrid* self, int flags) { Destroy(self, flags, lbl_8038B348); }
void CollPartTable__OnChanged(CollPartGrid* self) {}
void CollPartTable__Refresh(CollPartGrid* self) { RefreshTable(self); }
}

template <> WaterPoolMap<F32>::~WaterPoolMap()
{
    if (data) MemFree(data);
}

template <> WaterPoolMap<U8>::~WaterPoolMap()
{
    if (data) MemFree(data);
}

extern "C" {
void CollPartTable__SetPath(CollPartGrid* self, char* name) { MakePath(self, name); }
int CollPartTable__Read(CollPartGrid* self, void* file, void* cell, int size) { return File__Read((File*)file, cell, size); }
int CollPartTable__Load_80306D80(CollPartGrid* self, char* name) { return LoadTable(self, name); }
int CollPartTable__Apply(CollPartGrid* self, RecordEdit<U16>* edit) { return ApplyEdit(self, edit); }
int CollPartTable__Save(CollPartGrid* self, char* name) { return SaveTable(self, name); }
void CollPartTable__AppendName(CollPartGrid* self, const char* name, GP(GP(char))* names, S32* count) { AppendTo(name, names, count); }
int CollPartTable__AddName(CollPartGrid* self, const char* name, int isRow) { return AddRowOrColumn(self, name, isRow); }
}
