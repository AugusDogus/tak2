// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "port/types.h"
typedef GP(char) Str;
struct Grid { S32 x0; GP(U16) data; S32 rows; S32 cols; GP(Str) rowNames; GP(Str) colNames; };
extern "C" void fn_803073B0(Grid*, const char*, GP(Str)*, S32*);
// Append a row (f) or a column named S to the table and move the old cells into the new one.
extern "C" int fn_8030746C(Grid* p, const char* s, int f) {
    if (f) fn_803073B0(p, s, &p->rowNames, &p->rows); else fn_803073B0(p, s, &p->colNames, &p->cols);
    U16* n = new U16[p->rows * p->cols];
    int rows = p->rows, cols = p->cols;
    if (f) rows--; else cols--;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++) n[i * p->cols + j] = p->data[i * cols + j];
    if (p->data) delete[] (U16*)p->data;
    p->data = n;
    return 1;
}
