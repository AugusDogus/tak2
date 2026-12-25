#include "port/types.h"
#include "game/vtab.h"
struct Source;
extern "C" {
char* fn_800EDDB8(Source* src, int i);     // row name i of the source table
char* fn_800EDDF0(Source* src, int i);     // column name i of the source table
char* strcpy(char*, const char*);     // strcpy
int strlen(const char*);              // strlen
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
            names[i] = PORT_NEW_ARR(char, strlen(name) + 1);
            strcpy(o->grid.rowNames[i], name);
        }
    }
    for (i = 0; i < o->grid.cols; i++) {
        char* name = fn_800EDDF0(o->src, i);
        if (name) {
            GP(char)* names = o->grid.colNames;
            names[i] = PORT_NEW_ARR(char, strlen(name) + 1);
            strcpy(o->grid.colNames[i], name);
        }
    }
    o->grid.cells = 0;
    o->grid.Refresh();
}
