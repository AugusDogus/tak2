#ifndef GAME_SURFACE_TYPES_H
#define GAME_SURFACE_TYPES_H
// Lists of names, and the surface types of the level.
#include "port/types.h"
#include "game/check.h"

// List of names, base of the *.tbl loaders, vtable 0x8037B960.
class NameTable {
public:
    S32 count;
    // vtable pointer at 0x04
    virtual const char* GetEntryName(int i) = 0;        // slot 0
    virtual int FormatHeader(char* buf, int size) { return 0; }                             // slot 1, 0x801D58DC, no header
    virtual const char* FormatRow(int i, char* buf, int size) { return GetEntryName(i); }   // slot 2, 0x801D58E4
    ~NameTable() {}
};
SIZE_CHECK(NameTable, 8);

// Names from the lines of a file, tables\WhlType.tbl and tables\AvaType.tbl, vtable 0x8037B938.
class SurfaceTypeTable : public NameTable {
public:
    struct Entry {
        GP(char) name;
        S32 unk_04;
    };
    GP(Entry) entries;          // 0x08

    SurfaceTypeTable();                                 // 0x801CE078
    ~SurfaceTypeTable();                                // 0x801CE098
    virtual const char* GetEntryName(int i);            // NameList__GetEntryName
};
SIZE_CHECK(SurfaceTypeTable, 0xC);

// The surface types of the level, vtable 0x80381058 (named after CSurfaceTable__FindType). Names come from the level
// file and from a text file with entries name:state.
class CSurfaceTable : public NameTable {
public:
    struct Entry {
        GP(char) name;
        S32 fromFile;           // 0x04: not in the level file
        S32 kinetic;            // 0x08: the state; only these are rows of the pair table
        S32 fixed;              // 0x0C: the state was given in the file
    };
    S32 kineticCount;           // 0x08
    GP(Entry) entries;          // 0x0C
    S32 maxLength;              // 0x10: longest name

    CSurfaceTable() asm("SurfaceType__Construct");
    virtual const char* GetEntryName(int i);            // SurfaceType__GetEntryName
    virtual int FormatHeader(char* buf, int size);      // SurfaceType__FormatHeader
    virtual const char* FormatRow(int i, char* buf, int size);  // SurfaceType__FormatRow
};
SIZE_CHECK(CSurfaceTable, 0x14);
OFFSET_CHECK(CSurfaceTable, entries, 0xC);

extern "C" {
extern GP(CSurfaceTable) gSurfaces;             // the types of the level
}

#endif
