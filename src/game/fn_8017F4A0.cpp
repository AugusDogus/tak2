// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "port/types.h"
struct R { S32 w[5]; };
struct Table {
    GP(void) vt;
    GP(R) cells; // 0x04
    S32 rows;          // 0x08
    S32 cols;          // 0x0c
    GP(GP(char)) rowNames; // 0x10
    GP(GP(char)) colNames; // 0x14
};
extern "C" void fn_8017F3E4(Table*, char*, GP(GP(char))*, S32*);
// Append a named row (f) or column and regrow the cell array.
extern "C" int fn_8017F4A0(Table* p, char* s, int f)
{
    if (f) fn_8017F3E4(p, s, &p->rowNames, &p->rows);
    else fn_8017F3E4(p, s, &p->colNames, &p->cols);
    R* n = new R[p->rows * p->cols];
    int rows = p->rows, cols = p->cols;
    if (f) rows--; else cols--;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            n[i * p->cols + j] = p->cells[i * cols + j];
    if (p->cells) delete[] p->cells;
    p->cells = n;
    return 1;
}
