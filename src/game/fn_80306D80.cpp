#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void* File_Open(char*, int, int);      // open a file stream
int File_Read(void*, void*, int);      // read from it
void File_Close(void*, int);            // stream destructor
void Heap_DeleteArray(void*);                 // operator delete[]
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
    if (t->rowNames) Heap_DeleteArray(t->rowNames);
    t->rowNames = 0;
    t->rows = 0;
    for (int i = 0; i < t->cols; i++) PORT_DELETE(t->colNames[i]);
    if (t->colNames) Heap_DeleteArray(t->colNames);
    t->colNames = 0;
    t->cols = 0;
    if (t->cells) {
        Heap_DeleteArray(t->cells);
        t->cells = 0;
    }
    fn_80306C90(t, name);
    void* f = File_Open(t->file, 0, 0);
    if (!f) {
        t->cols = 0;
        t->rows = 0;
    } else {
        int i;
        PORT_TEMP0(S32, version);
        PORT_TEMP0(S32, size);
        File_Read(f, &version, 4);
        File_Read(f, &t->rows, 4);
        File_Read(f, &t->cols, 4);
        t->rowNames = PORT_NEW_ARR(GP(char), t->rows);
        t->colNames = PORT_NEW_ARR(GP(char), t->cols);
        for (i = 0; i < t->rows; i++) {
            File_Read(f, &size, 4);
            GP(char)* names = t->rowNames;
            names[i] = PORT_NEW_ARR(char, size);
            File_Read(f, t->rowNames[i], size);
        }
        for (i = 0; i < t->cols; i++) {
            File_Read(f, &size, 4);
            GP(char)* names = t->colNames;
            names[i] = PORT_NEW_ARR(char, size);
            File_Read(f, t->colNames[i], size);
        }
        t->cells = PORT_NEW_ARR(U16, t->rows * t->cols);
        File_Read(f, &size, 4);
        for (i = 0; i < t->rows; i++)
            for (int c = 0; c < t->cols; c++)
                t->ReadCell(f, &t->cells[i * t->cols + c], size, version);
        if (f) File_Close(f, 3);
    }
    t->Loaded();
    return 1;
}
