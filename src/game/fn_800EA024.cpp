// ppcdiff: vfill=0 vstk=0
// ppcdiff-plain: off the name counts are random memory; the runs set them
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000014=2,0x92000018=1,0x9200001c=0x92100000,0x92000020=0x92110000,0x92000010=0x92120000,0x92000000=0x92200000,0x9220001c=2,0x92200020=3
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000014=0,0x92000018=0,0x9200001c=0,0x92000020=0,0x92000010=0,0x92000000=0x92200000,0x9220001c=2,0x92200020=1 PPC_RET=fn_800EDDB8=0,fn_800EDDF0=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000014=1,0x92000018=2,0x9200001c=0x92100000,0x92000020=0x92110000,0x92000010=0,0x92000000=0x92200000,0x9220001c=0,0x92200020=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000014=1,0x92000018=2,0x9200001c=0x92100000,0x92000020=0x92110000,0x92000010=0,0x92000000=0x92200000,0x9220001c=1,0x92200020=2 PPC_RETSEQ=fn_800EDDB8=0x92300000,fn_800EDDF0=0/0x92310000
#include "port/types.h"
#include "game/vtab.h"
struct Source;
extern "C" {
char* fn_800EDDB8(Source* src, int i);     // row name i of the source table
char* fn_800EDDF0(Source* src, int i);     // column name i of the source table
char* fn_80190DEC(char*, const char*);     // strcpy
int fn_80190E70(const char*);              // strlen
}
struct Source { char p0[0x1c]; S32 rows, cols; };
// Table with named rows and columns.
struct GridBase { VS8(a) VS2(b) virtual void Rebuild(); };
struct Grid : GridBase {
    GP(void) cells;
    S32 rows, cols;
    GP(GP(char)) rowNames;
    GP(GP(char)) colNames;
    void FreeNames()
    {
        for (int i = 0; i < rows; i++) delete rowNames[i];
        delete[] rowNames;
        rowNames = 0;
        rows = 0;
        for (int i = 0; i < cols; i++) delete colNames[i];
        delete[] colNames;
        colNames = 0;
        cols = 0;
    }
    void FreeCells()
    {
        if (cells) { delete[] (char*)cells; cells = 0; }
    }
    void Refresh() { Rebuild(); }
};
struct Base { GP(Source) src; S32 f4; virtual void v0(); };
struct View : Base { Grid grid; };
// Rebuild a table view (o; its grid sub-object at +0xc) from its source table (+0): the old row and column name
// copies (+0x1c / +0x20, counts +0x14 / +0x18) and the cell buffer (+0x10) are freed; the counts are taken from
// the source (+0x1c / +0x20) and every name the source provides is duplicated; then the grid rebuilds its cells.
extern "C" void fn_800EA024(View* o)
{
    int i;
    o->grid.FreeNames();
    o->grid.FreeCells();
    o->grid.rows = o->src->rows;
    o->grid.cols = o->src->cols;
    o->grid.rowNames = PORT_NEW_ARR(GP(char), o->grid.rows);
    o->grid.colNames = PORT_NEW_ARR(GP(char), o->grid.cols);
    for (i = 0; i < o->grid.rows; i++) {
        char* name = fn_800EDDB8(o->src, i);
        if (name) {
            GP(char)* names = o->grid.rowNames;
            names[i] = PORT_NEW_ARR(char, fn_80190E70(name) + 1);
            fn_80190DEC(o->grid.rowNames[i], name);
        }
    }
    for (i = 0; i < o->grid.cols; i++) {
        char* name = fn_800EDDF0(o->src, i);
        if (name) {
            GP(char)* names = o->grid.colNames;
            names[i] = PORT_NEW_ARR(char, fn_80190E70(name) + 1);
            fn_80190DEC(o->grid.colNames[i], name);
        }
    }
    o->grid.cells = 0;
    o->grid.Refresh();
}
