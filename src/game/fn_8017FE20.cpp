// ppcdiff-run: --sane PPC_ARGS=a3=1,a1=0x92000000 PPC_POKE=0x92000008=3,0x9200000c=2,0x92000004=0x92100000
// ppcdiff-run: --sane PPC_ARGS=a3=0,a1=0x92000000 PPC_POKE=0x92000008=2,0x9200000c=3,0x92000004=0x92100000
// ppcdiff-run: --sane PPC_ARGS=a3=0,a1=0x92000000 PPC_POKE=0x92000008=1,0x9200000c=1,0x92000004=0
// ppcdiff-run: --sane PPC_ARGS=a3=1,a1=0x92000000 PPC_POKE=0x92000008=1,0x9200000c=2,0x92000004=0x92100000
// ppcdiff-plain: off the table's row / column counts are random (huge copies)
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
void fn_8017FD64(char* t, void* arg, void* names, void* count);   // add a name to one of the table's axes
void* fn_801BB95C(int);                  // new[]
void fn_801BBA44(void* p);               // delete[]
}
// Grows a 2-D table (t: cells +4, rows +8, columns +0xc, row names +0x10, column names +0x14) by one row
// (byRow != 0) or one column: the new name is added to that axis, a new cell array (0x2c bytes per cell) is
// allocated and the old cells copied into their places, the old array freed. Returns 1.
extern "C" int fn_8017FE20(char* t, void* arg, int byRow)
{
    if (byRow != 0) fn_8017FD64(t, arg, t + 0x10, t + 8);
    else fn_8017FD64(t, arg, t + 0x14, t + 0xc);
    char* cells = (char*)fn_801BB95C(F(S32, t, 8) * F(S32, t, 0xc) * 0x2c);
    S32 rows = F(S32, t, 8);
    S32 cols = F(S32, t, 0xc);
    if (byRow != 0) rows = rows - 1;
    else cols = cols - 1;
    for (S32 i = 0; i < rows; i++) {
        for (S32 j = 0; j < cols; j++) {
            char* dst = cells + (i * F(S32, t, 0xc) + j) * 0x2c;
            char* src = F(GP(char), t, 4) + (i * cols + j) * 0x2c;
            for (int k = 0; k < 0x2c; k += 4) F(U32, dst, k) = F(U32, src, k);
        }
    }
    if (F(GP(char), t, 4) != 0) fn_801BBA44(F(GP(char), t, 4));
    F(GP(char), t, 4) = cells;
    return 1;
}
