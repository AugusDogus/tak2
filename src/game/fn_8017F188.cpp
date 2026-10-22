// ppcdiff: vfill=0 vstk=0
// ppcdiff-plain: off random row/column counts hit the step limit; the explicit runs set them
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000004=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000004=0x92100000,0x92000008=2,0x9200000c=3,0x92000010=0x92200000,0x92000014=0x92300000 PPC_RET=fn_801BF5C4=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000004=0x92100000,0x92000008=2,0x9200000c=3,0x92000010=0x92200000,0x92000014=0x92300000 PPC_RET=fn_801BF5C4=0x92400000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000004=0x92100000,0x92000008=0,0x9200000c=3,0x92000010=0x92200000,0x92000014=0x92300000 PPC_RET=fn_801BF5C4=0x92400000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000004=0x92100000,0x92000008=3,0x9200000c=0,0x92000010=0x92200000,0x92000014=0x92300000 PPC_RET=fn_801BF5C4=0x92400000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000004=0x92100000,0x92000008=1,0x9200000c=1,0x92000010=0x92200000,0x92000014=0x92300000 PPC_RET=fn_801BF5C4=0x92400000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_80366400[], lbl_80366418[];     // error formats
int fn_8018E650(char*, const char*, ...);   // out a1=4   sprintf
int fn_80190E70(const char*);            // strlen
void fn_801BF510(void*, int);            // stream dtor
void* fn_801BF5C4(char*, int, int);      // open a file stream
int fn_801BFA14(void* f, const void* s, int n);    // in a2=1   (returns int: a void prototype reorders the argument setup)
void fn_8017ECC4(char*, char*);
}
struct Table {
    VS8(a)
    virtual const char* Name();          // 8
    virtual S32 Id();                    // 9
};
// Same template as fn_80307154 with 20-byte cells.
// Save a 2-D table of cells (rows +8, columns +0xc, row names +0x10, column names +0x14, cells +4) to its
// file +0x18: id, both counts, each name as length + text (with the terminator), the cell size, then the cells
// row by row. Returns 0 (after formatting an error text) when there is no data or the file cannot be opened.
extern "C" int fn_8017F188(char* o, char* path)
{
    char buf[0x68];
    if (F(GP(char), o, 4) == 0) {
        fn_8018E650(buf, lbl_80366400, ((Table*)o)->Name());
        return 0;
    }
    fn_8017ECC4(o, path);
    void* f = fn_801BF5C4(F(GP(char), o, 0x18), 1, 0);
    if (f == 0) {
        fn_8018E650(buf, lbl_80366418, (char*)F(GP(char), o, 0x18));
        return 0;
    }
    PORT_TEMP0(S32, id);
    PORT_TEMP0(S32, n);
    id = ((Table*)o)->Id();
    fn_801BFA14(f, &id, 4);
    fn_801BFA14(f, o + 8, 4);
    fn_801BFA14(f, o + 0xc, 4);
    for (S32 i = 0; i < F(S32, o, 8); i++) {
        n = fn_80190E70(F(GP(char), F(GP(char), o, 0x10), i * 4)) + 1;
        fn_801BFA14(f, &n, 4);
        fn_801BFA14(f, (char*)F(GP(char), F(GP(char), o, 0x10), i * 4), n);
    }
    for (S32 j = 0; j < F(S32, o, 0xc); j++) {
        n = fn_80190E70(F(GP(char), F(GP(char), o, 0x14), j * 4)) + 1;
        fn_801BFA14(f, &n, 4);
        fn_801BFA14(f, (char*)F(GP(char), F(GP(char), o, 0x14), j * 4), n);
    }
    n = 0x14;
    fn_801BFA14(f, &n, 4);
    for (S32 r = 0; r < F(S32, o, 8); r++)
        for (S32 c = 0; c < F(S32, o, 0xc); c++)
            fn_801BFA14(f, F(GP(char), o, 4) + (r * F(S32, o, 0xc) + c) * 0x14, 0x14);
    if (f != 0) fn_801BF510(f, 3);
    return 1;
}
