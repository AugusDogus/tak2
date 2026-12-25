#ifndef GAME_SURFACE_PAIRS_H
#define GAME_SURFACE_PAIRS_H
// Tables with the properties of pairs of surface types, the *.tbd files.
#include "port/types.h"
#include "game/check.h"
#include "game/files.h"

class CSurfaceTable;
class NameTable;
class SurfaceRecord;

// Table for pairs of surface types, a *.tbd file, vtable 0x8037B8F8.
class SurfacePairTable {
public:
    S32 pairCount;              // 0x00
    GP(SurfaceRecord) records;  // 0x04
    TableReader reader;         // 0x08
    GP(File) output;            // 0x0C
    // vtable pointer at 0x10

    SurfacePairTable();                                         // 0x801CE59C
    virtual ~SurfacePairTable();                                // slot 0, 0x801CE5E8
    virtual void Clear();                                       // slot 1, 0x801CE640
    virtual int FindRow(const char* name) = 0;                  // slot 2
    virtual int FindColumn(const char* name) = 0;               // slot 3
    virtual int GetPair(int row, int column) = 0;               // slot 4, -1 if there is none
    virtual int GetPairNames(int pair, const char** row, const char** column) = 0;  // slot 5
};
SIZE_CHECK(SurfacePairTable, 0x14);
OFFSET_CHECK(SurfacePairTable, output, 0xC);

// One property set of a pair table, vtable 0x8037B8C0. It has one cell for every pair.
class SurfaceRecord {
public:
    GP(SurfacePairTable) table; // 0x00
    GP(SurfaceRecord) next;     // 0x04
    // vtable pointer at 0x08

    SurfaceRecord() { table = 0; next = 0; }
    virtual ~SurfaceRecord();                                   // slot 0, 0x801CEC4C
    virtual void AllocateCells(int count) = 0;                  // slot 1
    virtual int ReadProperty(const char* name, int pair) = 0;   // slot 2, 0 if the name is not one of its own
    virtual void WriteProperties(int pair) = 0;                 // slot 3
    virtual void FreeCells() = 0;                               // slot 4
};
SIZE_CHECK(SurfaceRecord, 0xC);

// Table of the pairs of level surface types (each pair once), vtable 0x803810A8, tables\SurfSurf.tbd.
class SurfacePairMap : public SurfacePairTable {
public:
    GP(CSurfaceTable) types;    // 0x14
    S32 rowCount;               // 0x18: kinetic types, they are the first rows and columns
    S32 columnCount;            // 0x1C: all types
    GP(S32) toIndex;            // 0x20: type to row or column
    GP(S32) toType;             // 0x24

    SurfacePairMap() asm("SurfacePairMap__Construct");
    virtual ~SurfacePairMap();
    virtual void Clear();                                       // SurfacePairMap__Clear
    virtual int FindRow(const char* name);
    virtual int FindColumn(const char* name);
    virtual int GetPair(int row, int column);
    virtual int GetPairNames(int pair, const char** row, const char** column);
    int GetCompactPairIndex(int a, int b) asm("SurfacePairMap__GetCompactPairIndex");
    // The same inline: the number of the pair of two indices, -1 if neither is a row.
    int GetCompactPair(int a, int b) const
    {
        if (a > b) {
            int t = a;
            a = b;
            b = t;
        }
        if (a >= rowCount) return -1;
        return b + ((a * ((columnCount << 1) - a - 1)) >> 1);
    }
};
SIZE_CHECK(SurfacePairMap, 0x28);

// Table with a type list each for rows and columns; the wheel and the avatar table are such (vtables 0x803665F0, 0x8036A8A8).
class SurfaceTable : public SurfacePairTable {
public:
    GP(NameTable) rowTypes;     // 0x14
    GP(NameTable) columnTypes;  // 0x18
    S32 rowCount;               // 0x1C
    S32 columnCount;            // 0x20
};
SIZE_CHECK(SurfaceTable, 0x24);
OFFSET_CHECK(SurfaceTable, rowCount, 0x1C);

// Editor side of a surface record: a table of cells of type T with row and column names (descriptive name). Some slots
// are not declared with their arguments because no caller is known.
template <class T> class RecordTableBase {
public:
    // vtable pointer at 0x00
    virtual void GetCellOf(int row, int column, T* out) = 0;        // slot 0
    virtual void SetCellOf(int row, int column, const T* v) = 0;    // slot 1
    virtual int Save(const char* name);                             // slot 2
    virtual int Load(const char* name);                             // slot 3
    virtual int AddName(const char* name, int isRow);               // slot 4
    virtual int Apply(void* edit);                                  // slot 5
    virtual ~RecordTableBase();                                     // slot 6
    virtual T* GetCell(int row, int column);                        // slot 7
    virtual const char* GetTypeName() = 0;                          // slot 8
    virtual int GetVersion() = 0;                                   // slot 9
    virtual void Refresh();                                         // slot 10
    virtual void OnChanged();                                 // slot 11
    virtual void OnFirstChange() = 0;                             // slot 12
    virtual int Read(void* file, void* cell, int size, int version);    // slot 13, one cell of a file with this version
};
template <class T> class RecordTable : public RecordTableBase<T> {
public:
    GP(T) cells;                // 0x04
    S32 rowCount;               // 0x08
    S32 columnCount;            // 0x0C
    GP(GP(char)) rowNames;      // 0x10
    GP(GP(char)) columnNames;   // 0x14
    GP(char) path;              // 0x18
    S32 ready;                  // 0x1C
};

// Record of a pair table with cells of type T.
template <class T> class SurfaceRecordOf : public SurfaceRecord, public RecordTable<T> {
public:
    GP(T) properties;           // 0x2C: one for every pair
};

// What happens between two surfaces, tables\SurfSurf.tbd (field names original, record type "SurfSurf").
struct SurfacePair {
    S32 collisionType;
    F32 cor;                    // coefficient of restitution
    F32 cog;
};
SIZE_CHECK(SurfacePair, 0xC);

// Vtables 0x803795A0 and, for the table side, 0x80379520.
class SurfSurfRecord : public SurfaceRecordOf<SurfacePair> {
public:
    virtual ~SurfSurfRecord();                                  // 0x801B499C
    virtual void AllocateCells(int count);                      // SurfSurf__AllocateCells
    virtual int ReadProperty(const char* name, int pair);       // SurfSurf__ReadProperty
    virtual void WriteProperties(int pair);                     // SurfSurf__WriteProperties
    virtual void FreeCells();                                   // 0x801B4D40
    virtual void GetCellOf(int row, int column, SurfacePair* out);      // SurfSurf__GetPairProperties
    virtual void SetCellOf(int row, int column, const SurfacePair* v);  // SurfSurf__SetPairProperties
    virtual int Save(const char* name);                         // 0x801B507C
    virtual int AddName(const char* name, int isRow);           // 0x801B5074
    virtual const char* GetTypeName();                          // 0x801B5F1C, "SurfSurf"
    virtual int GetVersion();                                   // 0x801B5F28
    virtual void OnFirstChange();                             // 0x801B4FA8
};
SIZE_CHECK(SurfSurfRecord, 0x30);

// Particles of an impact, as the editor side of the table holds them (field name original).
struct CollPart {
    S32 effectID;
};

// Vtables 0x8038B2D8 and, for the table side, 0x8038B258. tables\SurfSurf.tbd, record type "CollPart".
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
    virtual void OnFirstChange();
};
SIZE_CHECK(CollPartRecord, 0x30);

// How an avatar moves on a surface, tables\AvaSurf.tbd (field names original, record type "AvaSurf").
struct AvatarSurface {
    F32 staticCOF;
    F32 dynamicCOF;             // 0x04
    F32 maxTurnRate;            // 0x08
    F32 turnTimeConstant;       // 0x0C
    F32 turnDampingFactor;      // 0x10
    F32 maxSpeed;               // 0x14
    F32 speedTimeConstant;      // 0x18
    F32 escapeVelocity;         // 0x1C
    F32 initialJumpThrust;      // 0x20
    S32 footEffectID;           // 0x24
    S32 fallEffectID;           // 0x28
};
SIZE_CHECK(AvatarSurface, 0x2C);

// Vtables 0x8036ADD0 and, for the table side, 0x8036AD50.
class AvatarSurfaceRecord : public SurfaceRecordOf<AvatarSurface> {
public:
    virtual ~AvatarSurfaceRecord();                             // AvatarSurfaceRecord__dtor
    virtual void AllocateCells(int count);                      // 0x80149E30
    virtual int ReadProperty(const char* name, int pair);       // 0x80149F3C
    virtual void WriteProperties(int pair);                     // 0x8014A410
    virtual void FreeCells();                                   // 0x8014A6CC
    virtual void GetCellOf(int row, int column, AvatarSurface* out);        // 0x8014A714
    virtual void SetCellOf(int row, int column, const AvatarSurface* v);    // AvaSurf__SetPairProperties
    virtual int Save(const char* name);                         // AvaSurf__Save
    virtual int AddName(const char* name, int isRow);           // AvaSurf__AddName
    virtual const char* GetTypeName();                          // AvaSurf__GetTypeName, "AvaSurf"
    virtual int GetVersion();                                   // AvaSurf__GetVersion
    virtual void OnFirstChange();                             // 0x8014A710
};
SIZE_CHECK(AvatarSurfaceRecord, 0x30);

extern "C" {
extern GP(SurfacePairMap) gSurfaceMaterials;    // the pairs of these types
extern SurfSurfRecord gSurfSurfRecord;             // its SurfSurf record
extern GP(AvatarSurfaceRecord) gAvatarSurfaces;    // how the avatar moves on each pair of avatar and level surface
extern CollPartRecord gCollPartRecord;             // its CollPart record
}

#endif
