#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void* File_Open(char*, int, int);      // open a file stream
int File_Read(void*, void*, int);      // out a2=1   (stream read)
void File_Close(void*, int);            // stream dtor
void fn_8017ECC4(void*, char*);
}
struct Cell { char b[0x14]; };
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
// column, then rows x columns cells of 0x14 bytes read through the object's own cell reader with the cell record size.
// Old contents are freed first; a missing file leaves an empty table.
extern "C" int fn_8017EDB4(Table* o, char* name)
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
    fn_8017ECC4(o, name);
    void* f = File_Open(o->fileName, 0, 0);
    if (!f) {
        o->cols = 0;
        o->rows = 0;
    } else {
        PORT_TEMP0(S32, version);
        PORT_TEMP0(S32, n);
        int i;
        File_Read(f, &version, 4);
        File_Read(f, &o->rows, 4);
        File_Read(f, &o->cols, 4);
        o->rowNames = new GP(char)[o->rows];
        o->colNames = new GP(char)[o->cols];
        for (i = 0; i < o->rows; i++) {
            File_Read(f, &n, 4);
            o->rowNames[i] = new char[n];
            File_Read(f, o->rowNames[i], n);
        }
        for (i = 0; i < o->cols; i++) {
            File_Read(f, &n, 4);
            o->colNames[i] = new char[n];
            File_Read(f, o->colNames[i], n);
        }
        o->cells = new Cell[o->rows * o->cols];
        File_Read(f, &n, 4);
        for (i = 0; i < o->rows; i++)
            for (int j = 0; j < o->cols; j++)
                o->ReadCell(f, &o->cells[i * o->cols + j], n, version);
        if (f) File_Close(f, 3);
    }
    o->Loaded();
    return 1;
}
