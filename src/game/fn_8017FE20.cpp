// ppcdiff-run: --sane PPC_ARGS=a3=1,a1=0x92000000 PPC_POKE=0x92000008=3,0x9200000c=2,0x92000004=0x92100000
// ppcdiff-run: --sane PPC_ARGS=a3=0,a1=0x92000000 PPC_POKE=0x92000008=2,0x9200000c=3,0x92000004=0x92100000
// ppcdiff-run: --sane PPC_ARGS=a3=0,a1=0x92000000 PPC_POKE=0x92000008=1,0x9200000c=1,0x92000004=0
// ppcdiff-run: --sane PPC_ARGS=a3=1,a1=0x92000000 PPC_POKE=0x92000008=1,0x9200000c=2,0x92000004=0x92100000
// ppcdiff-plain: off the table's row / column counts are random (huge copies)
#include "port/types.h"
struct Cell { S32 w[11]; };
struct Table {
    S32 n0;
    GP(Cell) cells;
    S32 rows, cols;
    GP(GP(char)) rowNames;
    GP(GP(char)) colNames;
};
extern "C" void fn_8017FD64(Table* t, void* arg, void* names, void* count);   // add a name to one of the table's axes
// Grows the 2-D table by one row (byRow != 0) or one column: the new name is added to that axis, a new cell array is
// allocated and the old cells copied into their places, the old array freed. Returns 1.
extern "C" int fn_8017FE20(Table* t, void* arg, int byRow)
{
    if (byRow) fn_8017FD64(t, arg, &t->rowNames, &t->rows);
    else fn_8017FD64(t, arg, &t->colNames, &t->cols);
    Cell* n = new Cell[t->rows * t->cols];
    int rows = t->rows;
    int cols = t->cols;
    if (byRow) rows--;
    else cols--;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            n[i * t->cols + j] = t->cells[i * cols + j];
    if (t->cells) delete[] (Cell*)t->cells;
    t->cells = n;
    return 1;
}
