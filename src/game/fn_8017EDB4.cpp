#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void* fn_801BB95C(int);                  // operator new[]
void fn_801BB9E0(void*);                 // operator delete
void fn_801BBA44(void*);                 // operator delete[]
void* fn_801BF5C4(char*, int, int);      // open a file stream
void fn_801BFBC8(void*, void*, int);     // out a2=1   (stream read)
void fn_801BF510(void*, int);            // stream dtor
void fn_8017ECC4(char*, S32);
}
struct Grid {
    VS8(a) VS2(b)
    virtual void Loaded();                                           // +0x58
    VS2(c)
    virtual void ReadCell(void* strm, void* cell, S32 size, S32 version);   // +0x70
};
static inline void FreeList(char* o, int countOff, int listOff)
{
    for (S32 i = 0; i < F(S32, o, countOff); i++)
        fn_801BB9E0(F(GP(GP(void)), o, listOff)[i]);
    if (F(GP(void), o, listOff) != 0)
        fn_801BBA44(F(GP(void), o, listOff));
}
static inline void ReadList(char* o, void* strm, int countOff, int listOff)
{
    for (S32 i = 0; i < F(S32, o, countOff); i++) {
        PORT_TEMP0(S32, len);
        fn_801BFBC8(strm, &len, 4);
        GP(void)* list = F(GP(GP(void)), o, listOff);
        list[i] = fn_801BB95C(len);
        fn_801BFBC8(strm, F(GP(GP(void)), o, listOff)[i], len);
    }
}
// Same loader as fn_80306D80 for another table class. (Re)loads a two-axis table from its file (name o+0x18): header {version, rows, columns}, a length-prefixed blob
// per row (o+0x10) and per column (o+0x14), then rows x columns cells of 0x14 bytes (o+4) read through the object's own
// cell reader with the cell record size. Old contents are freed first; a missing file leaves an empty table.
extern "C" S32 fn_8017EDB4(char* o, S32 arg)
{
    FreeList(o, 8, 0x10);
    S32 cols = F(S32, o, 0xc);
    F(S32, o, 8) = 0;
    F(GP(void), o, 0x10) = 0;
    if (0 < cols) {
        S32 i = 0;
        do {
            fn_801BB9E0(F(GP(GP(void)), o, 0x14)[i]);
            i++;
        } while (i < F(S32, o, 0xc));
    }
    if (F(GP(void), o, 0x14) != 0)
        fn_801BBA44(F(GP(void), o, 0x14));
    F(GP(void), o, 0x14) = 0;
    F(S32, o, 0xc) = 0;
    if (F(GP(void), o, 4) != 0) {
        fn_801BBA44(F(GP(void), o, 4));
        F(GP(void), o, 4) = 0;
    }
    fn_8017ECC4(o, arg);
    void* strm = fn_801BF5C4(F(GP(char), o, 0x18), 0, 0);
    if (strm == 0) {
        F(S32, o, 8) = 0;
        F(S32, o, 0xc) = 0;
    } else {
        PORT_TEMP0(S32, version);
        PORT_TEMP0(S32, size);
        fn_801BFBC8(strm, &version, 4);
        fn_801BFBC8(strm, o + 8, 4);
        fn_801BFBC8(strm, o + 0xc, 4);
        F(GP(void), o, 0x10) = fn_801BB95C(F(S32, o, 8) << 2);
        F(GP(void), o, 0x14) = fn_801BB95C(F(S32, o, 0xc) << 2);
        ReadList(o, strm, 8, 0x10);
        ReadList(o, strm, 0xc, 0x14);
        F(GP(void), o, 4) = fn_801BB95C((F(S32, o, 8) * F(S32, o, 0xc)) * 0x14);
        fn_801BFBC8(strm, &size, 4);
        for (S32 r = 0; r < F(S32, o, 8); r++) {
            for (S32 c = 0; c < F(S32, o, 0xc); c++)
                ((Grid*)o)->ReadCell(strm, F(GP(char), o, 4) + (r * F(S32, o, 0xc) + c) * 0x14, size, version);
        }
        fn_801BF510(strm, 3);
    }
    ((Grid*)o)->Loaded();
    return 1;
}
// ppcdiff-run: PPC_VZERO=4 PPC_RET=fn_801BF5C4=0 PPC_ARGS=a1=0x92500000,a2=1 PPC_POKE=a1+8=2,a1+0xc=3,a1+0x10=0x92700000,a1+0x14=0x92720000,a1+4=0x92740000,a1+0x18=0x92610000,0x92700000=0x92710000,0x92720000=0x92730000,0x92700004=0x92710100,0x92720004=0x92730100,0x92700008=0x92710200,0x92720008=0x92730200,0x9270000c=0x92710300,0x9272000c=0x92730300
// ppcdiff-run: PPC_VZERO=4 PPC_RET=fn_801BF5C4=0 PPC_ARGS=a1=0x92500000,a2=1 PPC_POKE=a1+8=0,a1+0xc=0,a1+0x10=0,a1+0x14=0,a1+4=0,a1+0x18=0x92610000,0x92700000=0x92710000,0x92720000=0x92730000,0x92700004=0x92710100,0x92720004=0x92730100,0x92700008=0x92710200,0x92720008=0x92730200,0x9270000c=0x92710300,0x9272000c=0x92730300
// ppcdiff-run: PPC_VZERO=4 PPC_RET=fn_801BF5C4=0x92800000 PPC_AFTER=fn_801BFBC8#2:a2+0=2;fn_801BFBC8#3:a2+0=3 PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=a1+8=1,a1+0xc=2,a1+0x10=0x92700000,a1+0x14=0x92720000,a1+4=0,a1+0x18=0x92610000,0x92700000=0x92710000,0x92720000=0x92730000,0x92700004=0x92710100,0x92720004=0x92730100,0x92700008=0x92710200,0x92720008=0x92730200,0x9270000c=0x92710300,0x9272000c=0x92730300
// ppcdiff-run: PPC_VZERO=4 PPC_RET=fn_801BF5C4=0x92800000 PPC_AFTER=fn_801BFBC8#2:a2+0=1;fn_801BFBC8#3:a2+0=1 PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=a1+8=1,a1+0xc=2,a1+0x10=0x92700000,a1+0x14=0x92720000,a1+4=0,a1+0x18=0x92610000,0x92700000=0x92710000,0x92720000=0x92730000,0x92700004=0x92710100,0x92720004=0x92730100,0x92700008=0x92710200,0x92720008=0x92730200,0x9270000c=0x92710300,0x9272000c=0x92730300
// ppcdiff-run: PPC_VZERO=4 PPC_RET=fn_801BF5C4=0x92800000 PPC_AFTER=fn_801BFBC8#2:a2+0=0;fn_801BFBC8#3:a2+0=2 PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=a1+8=1,a1+0xc=2,a1+0x10=0x92700000,a1+0x14=0x92720000,a1+4=0,a1+0x18=0x92610000,0x92700000=0x92710000,0x92720000=0x92730000,0x92700004=0x92710100,0x92720004=0x92730100,0x92700008=0x92710200,0x92720008=0x92730200,0x9270000c=0x92710300,0x9272000c=0x92730300
// ppcdiff-run: PPC_VZERO=4 PPC_RET=fn_801BF5C4=0x92800000 PPC_AFTER=fn_801BFBC8#2:a2+0=3;fn_801BFBC8#3:a2+0=0 PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=a1+8=1,a1+0xc=2,a1+0x10=0x92700000,a1+0x14=0x92720000,a1+4=0,a1+0x18=0x92610000,0x92700000=0x92710000,0x92720000=0x92730000,0x92700004=0x92710100,0x92720004=0x92730100,0x92700008=0x92710200,0x92720008=0x92730200,0x9270000c=0x92710300,0x9272000c=0x92730300
