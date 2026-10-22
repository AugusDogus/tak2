// ppcdiff: vfill=0 vstk=0
// ppcdiff-plain: off the name counts are random memory; the runs set them
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000014=2,0x92000018=1,0x9200001c=0x92100000,0x92000020=0x92110000,0x92000010=0x92120000,0x92000000=0x92200000,0x9220001c=2,0x92200020=3
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000014=0,0x92000018=0,0x9200001c=0,0x92000020=0,0x92000010=0,0x92000000=0x92200000,0x9220001c=2,0x92200020=1 PPC_RET=fn_800EDDB8=0,fn_800EDDF0=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000014=1,0x92000018=2,0x9200001c=0x92100000,0x92000020=0x92110000,0x92000010=0,0x92000000=0x92200000,0x9220001c=0,0x92200020=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000014=1,0x92000018=2,0x9200001c=0x92100000,0x92000020=0x92110000,0x92000010=0,0x92000000=0x92200000,0x9220001c=1,0x92200020=2 PPC_RETSEQ=fn_800EDDB8=0x92300000,fn_800EDDF0=0/0x92310000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
char* fn_800EDDB8(char* src, int i);     // row name i of the source table
char* fn_800EDDF0(char* src, int i);     // column name i of the source table
void fn_80190DEC(char*, const char*);    // strcpy
int fn_80190E70(const char*);            // strlen
void* fn_801BB95C(int);                  // new[]
void fn_801BB9E0(void*);                 // delete
void fn_801BBA44(void* p);               // delete[]
}
struct Grid { VS8(a) VS2(b) virtual void Rebuild(); };
static inline void FreeNames(char* o, int cntOff, int ptrOff)
{
    for (S32 i = 0; i < F(S32, o, cntOff); i++) fn_801BB9E0(F(GP(void), F(GP(char), o, ptrOff), i * 4));
    if (F(GP(void), o, ptrOff) != 0) fn_801BBA44(F(GP(void), o, ptrOff));
}
// Rebuild a table view (o; its grid sub-object at +0xc) from its source table (+0): the old row and column name
// copies (+0x1c / +0x20, counts +0x14 / +0x18) and the cell buffer (+0x10) are freed; the counts are taken from
// the source (+0x1c / +0x20) and every name the source provides is duplicated; then the grid rebuilds its cells.
extern "C" void fn_800E99CC(char* o)
{
    S32 i;
    FreeNames(o, 0x14, 0x1c);
    F(S32, o, 0x14) = 0;
    F(GP(void), o, 0x1c) = 0;
    FreeNames(o, 0x18, 0x20);
    F(S32, o, 0x18) = 0;
    F(GP(void), o, 0x20) = 0;
    if (F(GP(void), o, 0x10) != 0) {
        fn_801BBA44(F(GP(void), o, 0x10));
        F(GP(void), o, 0x10) = 0;
    }
    char* src = F(GP(char), o, 0);
    S32 rows = F(S32, src, 0x1c);
    F(S32, o, 0x14) = rows;
    F(S32, o, 0x18) = F(S32, src, 0x20);
    F(GP(char), o, 0x1c) = (char*)fn_801BB95C(rows * 4);
    F(GP(char), o, 0x20) = (char*)fn_801BB95C(F(S32, o, 0x18) * 4);
    for (i = 0; i < F(S32, o, 0x14); i++) {
        char* name = fn_800EDDB8(F(GP(char), o, 0), i);
        if (name != 0) {
            char* list = F(GP(char), o, 0x1c);
            F(GP(char), list, i * 4) = (char*)fn_801BB95C(fn_80190E70(name) + 1);
            fn_80190DEC(F(GP(char), F(GP(char), o, 0x1c), i * 4), name);
        }
    }
    for (i = 0; i < F(S32, o, 0x18); i++) {
        char* name = fn_800EDDF0(F(GP(char), o, 0), i);
        if (name != 0) {
            char* list = F(GP(char), o, 0x20);
            F(GP(char), list, i * 4) = (char*)fn_801BB95C(fn_80190E70(name) + 1);
            fn_80190DEC(F(GP(char), F(GP(char), o, 0x20), i * 4), name);
        }
    }
    F(GP(void), o, 0x10) = 0;
    ((Grid*)(o + 0xc))->Rebuild();
}
