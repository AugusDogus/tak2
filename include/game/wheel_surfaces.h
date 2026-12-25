#ifndef GAME_WHEEL_SURFACES_H
#define GAME_WHEEL_SURFACES_H
// Tyre tables of the wheeled catapult.
#include "port/types.h"
#include "game/check.h"
#include "math/vec.h"
#include "game/surface_pairs.h"
#include "game/vehicle.h"

// The tyre table, tables\WhlSurf.tbd: rows are treads, columns are surfaces. vtable 0x803665F0
class WheelSurfaceTable : public SurfaceTable {
public:
    WheelSurfaceTable();                                        // 0x800EDB58
    virtual ~WheelSurfaceTable();                               // slot 0, 0x800EDBA0
    virtual void Clear();                                       // slot 1, 0x800EDC44
    virtual int FindRow(const char* name);                      // slot 2, 0x800EDC84
    virtual int FindColumn(const char* name);                   // slot 3, 0x800EDCAC
    virtual int GetPair(int row, int column);                   // slot 4, 0x800EDCD4
    virtual int GetPairNames(int pair, const char** row, const char** column);  // slot 5, 0x800EDD10
};
SIZE_CHECK(WheelSurfaceTable, 0x24);

// Friction part of the tyre table. vtables 0x80366538 and 0x803664B8
class WheelSurfaceRecord : public SurfaceRecord, public RecordTable<WheelSurface> {
public:
    GP(WheelSurface) properties;    // 0x2C one for every pair

    WheelSurfaceRecord();                                       // 0x800E941C
    virtual ~WheelSurfaceRecord();                              // slot 0, 0x800E9484
    virtual void AllocateCells(int count);                      // slot 1, 0x800E9544
    virtual int ReadProperty(const char* name, int pair);       // slot 2, 0x800E95EC
    virtual void WriteProperties(int pair);                     // slot 3, 0x800E9838
    virtual void FreeCells();                                   // slot 4, 0x800E998C
    virtual void GetCellOf(int row, int column, WheelSurface* out);         // 0x800E9BCC
    virtual void SetCellOf(int row, int column, const WheelSurface* v);     // 0x800E9C4C
    virtual int Save(const char* name);                         // 0x800E9CF4
    virtual int AddName(const char* name, int isRow);           // 0x800E9CEC
    virtual const char* GetTypeName();                          // 0x80184CB8
    virtual int GetVersion();                                   // 0x80184CC4
    virtual void OnFirstChange();                             // 0x800E9BC8
};
SIZE_CHECK(WheelSurfaceRecord, 0x30);

// Effect of a tread on a surface, as the editor side of the table holds it (field name original).
struct WheelParticle {
    S32 sideSprayID;
};
// A cell of the table itself.
struct WheelParticleCell {
    U16 sideSprayID;
};

// Effect part of the tyre table (record type "WhlPart"). vtables 0x803663C8 and 0x80366348
// The edits of the table side have a WheelParticle, not a cell.
class WheelParticleRecord : public SurfaceRecord, public RecordTable<WheelParticleCell> {
public:
    GP(U16) sideSprayIDs;       // 0x2C one for every pair, 0xFFFF for none

    WheelParticleRecord();                                      // 0x800E9DAC
    virtual ~WheelParticleRecord();                             // slot 0, 0x800E9E14
    virtual void AllocateCells(int count);                      // slot 1, 0x800E9E74
    virtual int ReadProperty(const char* name, int pair);       // slot 2, 0x800E9EE4
    virtual void WriteProperties(int pair);                     // slot 3, 0x800E9F80
    virtual void FreeCells();                                   // slot 4, 0x800E9FE4
    virtual void GetCellOf(int row, int column, WheelParticleCell* out);    // 0x800EA224
    virtual void SetCellOf(int row, int column, const WheelParticleCell* v);    // 0x800EA25C
    virtual int Save(const char* name);                         // 0x800EA2C4
    virtual int AddName(const char* name, int isRow);           // 0x800EA2BC
    virtual const char* GetTypeName();                          // 0x80184CCC
    virtual int GetVersion();                                   // 0x80184CD8
    virtual void OnFirstChange();                             // 0x800EA220
};
SIZE_CHECK(WheelParticleRecord, 0x30);

#endif
