// ppcdiff-run: PPC_VZERO=4 PPC_RET=fn_801BF5C4=0 PPC_ARGS=a1=0x92500000,a2=1 PPC_POKE=a1+8=2,a1+0xc=3,a1+0x10=0x92700000,a1+0x14=0x92720000,a1+4=0x92740000,a1+0x18=0x92610000,0x92700000=0x92710000,0x92720000=0x92730000,0x92700004=0x92710100,0x92720004=0x92730100,0x92700008=0x92710200,0x92720008=0x92730200,0x9270000c=0x92710300,0x9272000c=0x92730300
// ppcdiff-run: PPC_VZERO=4 PPC_RET=fn_801BF5C4=0 PPC_ARGS=a1=0x92500000,a2=1 PPC_POKE=a1+8=0,a1+0xc=0,a1+0x10=0,a1+0x14=0,a1+4=0,a1+0x18=0x92610000,0x92700000=0x92710000,0x92720000=0x92730000,0x92700004=0x92710100,0x92720004=0x92730100,0x92700008=0x92710200,0x92720008=0x92730200,0x9270000c=0x92710300,0x9272000c=0x92730300
// ppcdiff-run: PPC_VZERO=4 PPC_RET=fn_801BF5C4=0x92800000 PPC_AFTER=fn_801BFBC8#2:a2+0=2;fn_801BFBC8#3:a2+0=3 PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=a1+8=1,a1+0xc=2,a1+0x10=0x92700000,a1+0x14=0x92720000,a1+4=0,a1+0x18=0x92610000,0x92700000=0x92710000,0x92720000=0x92730000,0x92700004=0x92710100,0x92720004=0x92730100,0x92700008=0x92710200,0x92720008=0x92730200,0x9270000c=0x92710300,0x9272000c=0x92730300
// ppcdiff-run: PPC_VZERO=4 PPC_RET=fn_801BF5C4=0x92800000 PPC_AFTER=fn_801BFBC8#2:a2+0=1;fn_801BFBC8#3:a2+0=1 PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=a1+8=1,a1+0xc=2,a1+0x10=0x92700000,a1+0x14=0x92720000,a1+4=0,a1+0x18=0x92610000,0x92700000=0x92710000,0x92720000=0x92730000,0x92700004=0x92710100,0x92720004=0x92730100,0x92700008=0x92710200,0x92720008=0x92730200,0x9270000c=0x92710300,0x9272000c=0x92730300
// ppcdiff-run: PPC_VZERO=4 PPC_RET=fn_801BF5C4=0x92800000 PPC_AFTER=fn_801BFBC8#2:a2+0=0;fn_801BFBC8#3:a2+0=2 PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=a1+8=1,a1+0xc=2,a1+0x10=0x92700000,a1+0x14=0x92720000,a1+4=0,a1+0x18=0x92610000,0x92700000=0x92710000,0x92720000=0x92730000,0x92700004=0x92710100,0x92720004=0x92730100,0x92700008=0x92710200,0x92720008=0x92730200,0x9270000c=0x92710300,0x9272000c=0x92730300
// ppcdiff-run: PPC_VZERO=4 PPC_RET=fn_801BF5C4=0x92800000 PPC_AFTER=fn_801BFBC8#2:a2+0=3;fn_801BFBC8#3:a2+0=0 PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=a1+8=1,a1+0xc=2,a1+0x10=0x92700000,a1+0x14=0x92720000,a1+4=0,a1+0x18=0x92610000,0x92700000=0x92710000,0x92720000=0x92730000,0x92700004=0x92710100,0x92720004=0x92730100,0x92700008=0x92710200,0x92720008=0x92730200,0x9270000c=0x92710300,0x9272000c=0x92730300
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void* fn_801BF5C4(char*, int, int);      // open a file stream
int fn_801BFBC8(void*, void*, int);      // read from it
void fn_801BF510(void*, int);            // stream destructor
void fn_801BBA44(void*);                 // operator delete[]
void fn_80306C90(void*, char*);          // set the file name
}
struct Slots {
    VS8(a) VS2(b)
    virtual void Loaded();                                                 // +0x58
    VS2(c)
    virtual void ReadCell(void* strm, U16* cell, int size, int version);   // +0x70
};
struct Table : Slots {
    GP(U16) cells;               // +4
    S32 rows, cols;
    GP(GP(char)) rowNames;       // +0x10
    GP(GP(char)) colNames;
    GP(char) file;               // +0x18
};
// (Re)loads a two-axis table from its file: version, rows, columns, a length-prefixed name per row and per column,
// the cell size, then rows x columns 16-bit cells read through the virtual cell reader. The old contents are freed
// first; a missing file leaves an empty table.
extern "C" int fn_80306D80(Table* t, char* name)
{
    for (int i = 0; i < t->rows; i++) PORT_DELETE(t->rowNames[i]);
    if (t->rowNames) fn_801BBA44(t->rowNames);
    t->rowNames = 0;
    t->rows = 0;
    for (int i = 0; i < t->cols; i++) PORT_DELETE(t->colNames[i]);
    if (t->colNames) fn_801BBA44(t->colNames);
    t->colNames = 0;
    t->cols = 0;
    if (t->cells) {
        fn_801BBA44(t->cells);
        t->cells = 0;
    }
    fn_80306C90(t, name);
    void* f = fn_801BF5C4(t->file, 0, 0);
    if (!f) {
        t->cols = 0;
        t->rows = 0;
    } else {
        int i;
        PORT_TEMP0(S32, version);
        PORT_TEMP0(S32, size);
        fn_801BFBC8(f, &version, 4);
        fn_801BFBC8(f, &t->rows, 4);
        fn_801BFBC8(f, &t->cols, 4);
        t->rowNames = PORT_NEW_ARR(GP(char), t->rows);
        t->colNames = PORT_NEW_ARR(GP(char), t->cols);
        for (i = 0; i < t->rows; i++) {
            fn_801BFBC8(f, &size, 4);
            GP(char)* names = t->rowNames;
            names[i] = PORT_NEW_ARR(char, size);
            fn_801BFBC8(f, t->rowNames[i], size);
        }
        for (i = 0; i < t->cols; i++) {
            fn_801BFBC8(f, &size, 4);
            GP(char)* names = t->colNames;
            names[i] = PORT_NEW_ARR(char, size);
            fn_801BFBC8(f, t->colNames[i], size);
        }
        t->cells = PORT_NEW_ARR(U16, t->rows * t->cols);
        fn_801BFBC8(f, &size, 4);
        for (i = 0; i < t->rows; i++)
            for (int c = 0; c < t->cols; c++)
                t->ReadCell(f, &t->cells[i * t->cols + c], size, version);
        if (f) fn_801BF510(f, 3);
    }
    t->Loaded();
    return 1;
}
