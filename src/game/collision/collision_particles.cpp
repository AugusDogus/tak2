// The listeners that are told about impacts, and CollPartRecord, the particle effect for every pair of surface types
// (tables\SurfSurf.tbd, record type "CollPart").
#define OWNS_802E4EA4
#include "game/functions.h"
#include "game/collision.h"
#include "game/offset.h"
#include "game/ring.h"

class CActor;

// Something that is told about impacts (names descriptive). vtable 0x8038B748
class ImpactListener {
public:
    virtual ~ImpactListener();                                  // slot 0, 0x803090E4
    virtual void ImpactListener_v01() = 0;
    virtual void ImpactListener_v02() = 0;
    // Speed along the normal and across it; 0 for an actor stands for the world.
    virtual void OnImpact(const Vec3f* pos, const Vec3f* normal, CActor* a, CActor* b, U8 surfaceA, U8 surfaceB,
        float speed, float slide) = 0;                          // slot 3
};

// Passes everything on to its listeners, which it owns. The game has one, lbl_803E02F4. vtable 0x8038B3C8
class ImpactListeners : public ImpactListener {
public:
    RingRef<ImpactListener> listeners;      // 0x04

    ImpactListeners();
    virtual ~ImpactListeners();                                 // slot 0, 0x80307564
    virtual void ImpactListener_v01();
    virtual void ImpactListener_v02();
    virtual void OnImpact(const Vec3f* pos, const Vec3f* normal, CActor* a, CActor* b, U8 surfaceA, U8 surfaceB,
        float speed, float slide);
};
SIZE_CHECK(ImpactListeners, 0xC);

// Particles of an impact, as the editor side of the table holds them (field name original).
struct CollPart {
    S32 effectID;
};

// Vtables 0x8038B2D8 and, for the table side, 0x8038B258. The game has one, lbl_803E0300.
class CollPartRecord : public SurfaceRecord, public RecordTable<CollPart> {
public:
    GP(U16) effectIDs;                      // 0x2C, one for every pair, 0xFFFF for none

    virtual ~CollPartRecord();
    virtual void AllocateCells(int count);
    virtual int ReadProperty(const char* name, int pair);
    virtual void WriteProperties(int pair);
    virtual void FreeCells();
    virtual void GetCellOf(int row, int column, CollPart* out);
    virtual void SetCellOf(int row, int column, const CollPart* v);
    virtual int Save(const char* name);
    virtual int AddName(const char* name, int isRow);
    virtual const char* GetTypeName();                          // 0x80307DEC, "CollPart"
    virtual int GetVersion();                                   // 0x80307DF8
    virtual void RecordTable_v12();
};
SIZE_CHECK(CollPartRecord, 0x30);

extern "C" {
extern char lbl_8037B8C0[];     // vtable of SurfaceRecord
extern char lbl_8038B258[];     // vtables of CollPartRecord
extern char lbl_8038B2D8[];

// Reads the rest of the line of the table file.
int ReadValue(SurfacePairTable* table, char* buf, int size) asm("TableSet__ReadToken");
void WriteText(SurfacePairTable* table, const char* text, int length) asm("TableFile__WriteToken");
int WriteTable(SurfacePairTable* table, const char* path) asm("TableSet__Save");
char* GetRowName(SurfacePairTable* table, int row) asm("SurfacePairMap__GetRowName");
char* GetColumnName(SurfacePairTable* table, int column) asm("SurfacePairMap__GetColumnName");
}

// Frees the names and the cells.
static inline void FreeNames(RecordTable<CollPart>& grid)
{
    int i;
    for (i = 0; i < grid.rowCount; i++) delete grid.rowNames[i];
    delete[] grid.rowNames;
    grid.rowNames = 0;
    grid.rowCount = 0;
    for (i = 0; i < grid.columnCount; i++) delete grid.columnNames[i];
    delete[] grid.columnNames;
    grid.columnNames = 0;
    grid.columnCount = 0;
}
static inline void FreeGridCells(RecordTable<CollPart>& grid)
{
    if (grid.cells) {
        delete[] grid.cells;
        grid.cells = 0;
    }
}

ImpactListeners::ImpactListeners() : listeners(8, 8, 1) { listeners.r->f14 = 1; }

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

extern "C" {
// Constructor.
CollPartRecord* CollPartRecord__Construct(CollPartRecord* self)
{
    self->table = 0;
    self->next = 0;
    OFF(void*, self, 0x8) = lbl_8037B8C0;
    CollPartTable__ctor((char*)self + 0xC);
    OFF(void*, self, 0xC) = lbl_8038B258;
    OFF(void*, self, 0x8) = lbl_8038B2D8;
    self->effectIDs = 0;
    return self;
}

// Destructor.
void CollPartRecord__Destroy(CollPartRecord* self, int flags)
{
    OFF(void*, self, 0xC) = lbl_8038B258;
    OFF(void*, self, 0x8) = lbl_8038B2D8;
    self->CollPartRecord::FreeCells();
    CollPartTable__dtor((char*)self + 0xC, 0);
    SurfaceRecord__Destroy(self, flags);
}
}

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
    if (!strcasecmp(name, "effectID") && ReadValue(table, text, sizeof(text)) > 0 && sscanf(text, "%u", &id) == 1) {
        effectIDs[pair] = id;
        return 1;
    }
    return 0;
}

void CollPartRecord::WriteProperties(int pair)
{
    char text[80];
    sprintf(text, "effectID %u", effectIDs[pair]);
    WriteText(table, text, strlen(text));
}

void CollPartRecord::FreeCells()
{
    if (effectIDs) delete[] effectIDs;
    effectIDs = 0;
}

// Gives the editor side the size and copies of the names of the pair table. CollPartRecord__FreeNames frees them.
extern "C" void CollPartRecord__CopyNames(CollPartRecord* self)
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

extern "C" void CollPartRecord__FreeNames(CollPartRecord* self)
{
    FreeNames(*self);
    FreeGridCells(*self);
}

void CollPartRecord::RecordTable_v12() {}

// Does nothing in the original: `out` stays unchanged.
void CollPartRecord::GetCellOf(int row, int column, CollPart* out) {}

void CollPartRecord::SetCellOf(int row, int column, const CollPart* v)
{
    int pair = SurfacePairMap__GetCompactPairIndex(table, row, column);
    if (pair >= 0) effectIDs[pair] = v->effectID;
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
    WriteTable(table, path);
    return 1;
}
