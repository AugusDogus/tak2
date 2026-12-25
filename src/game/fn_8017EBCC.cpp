// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "port/types.h"
struct Table {
    GP(void) vt;
    GP(U16) cells;     // 0x04
    S32 rows;          // 0x08
    S32 cols;          // 0x0c
    GP(GP(char)) rowNames; // 0x10
    GP(GP(char)) colNames; // 0x14
};
extern "C" void fn_8017EB10(Table*, char*, GP(GP(char))*, S32*);
// Append a named row (f) or column and regrow the cell array.
extern "C" int fn_8017EBCC(Table* p, char* s, int f)
{
    if (f) fn_8017EB10(p, s, &p->rowNames, &p->rows);
    else fn_8017EB10(p, s, &p->colNames, &p->cols);
    U16* n = new U16[p->rows * p->cols];
    int rows = p->rows, cols = p->cols;
    if (f) rows--; else cols--;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            n[i * p->cols + j] = p->cells[i * cols + j];
    if (p->cells) delete[] p->cells;
    p->cells = n;
    return 1;
}
