#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void* fn_801BF5C4(char*, int, int);      // open a file stream
int fn_801BFBC8(void*, void*, int);      // out a2=1   (stream read)
void fn_801BF510(void*, int);            // stream dtor
void fn_8017F5B8(void*, char*);
}
struct Cell { char b[0x2c]; };
struct TableVt {
    VS8(a) VS2(b)
    virtual void Loaded();                                           // +0x58
    VS2(c)
    virtual void ReadCell(void* strm, Cell* cell, S32 size, S32 version);   // +0x70
};
struct Table : TableVt {
    GP(Cell) cells;          // 0x04
    S32 rows;                // 0x08
    S32 cols;                // 0x0c
    GP(GP(char)) rowNames;   // 0x10
    GP(GP(char)) colNames;   // 0x14
    GP(char) fileName;       // 0x18
};
// (Re)loads a two-axis table from its file: header {version, rows, columns}, a length-prefixed name per row and per
// column, then rows x columns cells of 0x2c bytes read through the object's own cell reader with the cell record size.
// Old contents are freed first; a missing file leaves an empty table.
extern "C" int fn_8017F734(Table* o, char* name)
{
    for (int i = 0; i < o->rows; i++)
        delete o->rowNames[i];
    if (o->rowNames) delete[] o->rowNames;
    o->rowNames = 0;
    o->rows = 0;
    for (int i = 0; i < o->cols; i++)
        delete o->colNames[i];
    if (o->colNames) delete[] o->colNames;
    o->colNames = 0;
    o->cols = 0;
    if (o->cells) {
        delete[] o->cells;
        o->cells = 0;
    }
    fn_8017F5B8(o, name);
    void* f = fn_801BF5C4(o->fileName, 0, 0);
    if (!f) {
        o->cols = 0;
        o->rows = 0;
    } else {
        PORT_TEMP0(S32, version);
        PORT_TEMP0(S32, n);
        int i;
        fn_801BFBC8(f, &version, 4);
        fn_801BFBC8(f, &o->rows, 4);
        fn_801BFBC8(f, &o->cols, 4);
        o->rowNames = new GP(char)[o->rows];
        o->colNames = new GP(char)[o->cols];
        for (i = 0; i < o->rows; i++) {
            fn_801BFBC8(f, &n, 4);
            o->rowNames[i] = new char[n];
            fn_801BFBC8(f, o->rowNames[i], n);
        }
        for (i = 0; i < o->cols; i++) {
            fn_801BFBC8(f, &n, 4);
            o->colNames[i] = new char[n];
            fn_801BFBC8(f, o->colNames[i], n);
        }
        o->cells = new Cell[o->rows * o->cols];
        fn_801BFBC8(f, &n, 4);
        for (i = 0; i < o->rows; i++)
            for (int j = 0; j < o->cols; j++)
                o->ReadCell(f, &o->cells[i * o->cols + j], n, version);
        if (f) fn_801BF510(f, 3);
    }
    o->Loaded();
    return 1;
}
// ppcdiff-run: PPC_VZERO=4 PPC_RET=fn_801BF5C4=0 PPC_ARGS=a1=0x92500000,a2=1 PPC_POKE=a1+8=2,a1+0xc=3,a1+0x10=0x92700000,a1+0x14=0x92720000,a1+4=0x92740000,a1+0x18=0x92610000,0x92700000=0x92710000,0x92720000=0x92730000,0x92700004=0x92710100,0x92720004=0x92730100,0x92700008=0x92710200,0x92720008=0x92730200,0x9270000c=0x92710300,0x9272000c=0x92730300
// ppcdiff-run: PPC_VZERO=4 PPC_RET=fn_801BF5C4=0 PPC_ARGS=a1=0x92500000,a2=1 PPC_POKE=a1+8=0,a1+0xc=0,a1+0x10=0,a1+0x14=0,a1+4=0,a1+0x18=0x92610000,0x92700000=0x92710000,0x92720000=0x92730000,0x92700004=0x92710100,0x92720004=0x92730100,0x92700008=0x92710200,0x92720008=0x92730200,0x9270000c=0x92710300,0x9272000c=0x92730300
// ppcdiff-run: PPC_VZERO=4 PPC_RET=fn_801BF5C4=0x92800000 PPC_AFTER=fn_801BFBC8#2:a2+0=2;fn_801BFBC8#3:a2+0=3 PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=a1+8=1,a1+0xc=2,a1+0x10=0x92700000,a1+0x14=0x92720000,a1+4=0,a1+0x18=0x92610000,0x92700000=0x92710000,0x92720000=0x92730000,0x92700004=0x92710100,0x92720004=0x92730100,0x92700008=0x92710200,0x92720008=0x92730200,0x9270000c=0x92710300,0x9272000c=0x92730300
// ppcdiff-run: PPC_VZERO=4 PPC_RET=fn_801BF5C4=0x92800000 PPC_AFTER=fn_801BFBC8#2:a2+0=1;fn_801BFBC8#3:a2+0=1 PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=a1+8=1,a1+0xc=2,a1+0x10=0x92700000,a1+0x14=0x92720000,a1+4=0,a1+0x18=0x92610000,0x92700000=0x92710000,0x92720000=0x92730000,0x92700004=0x92710100,0x92720004=0x92730100,0x92700008=0x92710200,0x92720008=0x92730200,0x9270000c=0x92710300,0x9272000c=0x92730300
// ppcdiff-run: PPC_VZERO=4 PPC_RET=fn_801BF5C4=0x92800000 PPC_AFTER=fn_801BFBC8#2:a2+0=0;fn_801BFBC8#3:a2+0=2 PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=a1+8=1,a1+0xc=2,a1+0x10=0x92700000,a1+0x14=0x92720000,a1+4=0,a1+0x18=0x92610000,0x92700000=0x92710000,0x92720000=0x92730000,0x92700004=0x92710100,0x92720004=0x92730100,0x92700008=0x92710200,0x92720008=0x92730200,0x9270000c=0x92710300,0x9272000c=0x92730300
// ppcdiff-run: PPC_VZERO=4 PPC_RET=fn_801BF5C4=0x92800000 PPC_AFTER=fn_801BFBC8#2:a2+0=3;fn_801BFBC8#3:a2+0=0 PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=a1+8=1,a1+0xc=2,a1+0x10=0x92700000,a1+0x14=0x92720000,a1+4=0,a1+0x18=0x92610000,0x92700000=0x92710000,0x92720000=0x92730000,0x92700004=0x92710100,0x92720004=0x92730100,0x92700008=0x92710200,0x92720008=0x92730200,0x9270000c=0x92710300,0x9272000c=0x92730300
