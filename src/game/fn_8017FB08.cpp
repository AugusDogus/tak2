#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_80366400[], lbl_80366418[];     // error formats
int sprintf(char*, const char*, ...);   // out a1=4   sprintf
int strlen(const char*);            // strlen
void File_Close(void*, int);            // stream dtor
void* File_Open(char*, int, int);      // open a file stream
int File_Write(void* f, const void* s, int n);    // in a2=1   (returns int: a void prototype reorders the argument setup)
void fn_8017F5B8(char*, char*);
}
struct Table {
    VS8(a)
    virtual const char* Name();          // 8
    virtual S32 Id();                    // 9
};
// Same template as fn_80307154 with 44-byte cells.
// Save a 2-D table of cells (rows +8, columns +0xc, row names +0x10, column names +0x14, cells +4) to its
// file +0x18: id, both counts, each name as length + text (with the terminator), the cell size, then the cells
// row by row. Returns 0 (after formatting an error text) when there is no data or the file cannot be opened.
extern "C" int fn_8017FB08(char* o, char* path)
{
    char buf[0x68];
    if (F(GP(char), o, 4) == 0) {
        sprintf(buf, lbl_80366400, ((Table*)o)->Name());
        return 0;
    }
    fn_8017F5B8(o, path);
    void* f = File_Open(F(GP(char), o, 0x18), 1, 0);
    if (f == 0) {
        sprintf(buf, lbl_80366418, (char*)F(GP(char), o, 0x18));
        return 0;
    }
    PORT_TEMP0(S32, id);
    PORT_TEMP0(S32, n);
    id = ((Table*)o)->Id();
    File_Write(f, &id, 4);
    File_Write(f, o + 8, 4);
    File_Write(f, o + 0xc, 4);
    for (S32 i = 0; i < F(S32, o, 8); i++) {
        n = strlen(F(GP(char), F(GP(char), o, 0x10), i * 4)) + 1;
        File_Write(f, &n, 4);
        File_Write(f, (char*)F(GP(char), F(GP(char), o, 0x10), i * 4), n);
    }
    for (S32 j = 0; j < F(S32, o, 0xc); j++) {
        n = strlen(F(GP(char), F(GP(char), o, 0x14), j * 4)) + 1;
        File_Write(f, &n, 4);
        File_Write(f, (char*)F(GP(char), F(GP(char), o, 0x14), j * 4), n);
    }
    n = 0x2c;
    File_Write(f, &n, 4);
    for (S32 r = 0; r < F(S32, o, 8); r++)
        for (S32 c = 0; c < F(S32, o, 0xc); c++)
            File_Write(f, F(GP(char), o, 4) + (r * F(S32, o, 0xc) + c) * 0x2c, 0x2c);
    if (f != 0) File_Close(f, 3);
    return 1;
}
