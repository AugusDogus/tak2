#include "port/types.h"
// ppcdiff-plain: off the stubbed fn_802C539C fills the cell range outputs with float bit patterns (huge loop bounds) and the element count is random; steered 2x3 grid with 3 elements below
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000018=2,0x8100001c=3,0x81000020=0x82000000,0x82000000=0x82000100,0x82000004=3,0x82000100=0x83000000,0x82000104=0x83000100,0x82000108=0x83000200,0x81000028=0 PPC_AFTER=fn_802C539C:a3+0=0;fn_802C539C:a4+0=0;fn_802C539C:a5+0=1;fn_802C539C:a6+0=1 PPC_VRET=1 PPC_RETSEQ=fn_802C53FC=0/1/0/0/1/0,fn_802C55E4=0/1/2/3/0/1/2/3/0/1/2/3/0/1/2/3/0/1/2/3
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000018=2,0x8100001c=3,0x81000020=0x82000000,0x82000000=0x82000100,0x82000004=3,0x82000100=0x83000000,0x82000104=0x83000100,0x82000108=0x83000200,0x81000028=0 PPC_AFTER=fn_802C539C:a3+0=0;fn_802C539C:a4+0=0;fn_802C539C:a5+0=1;fn_802C539C:a6+0=1 PPC_VRET=0 PPC_RETSEQ=fn_802C53FC=0/0/0/0/0/0
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000018=2,0x8100001c=3,0x81000020=0x82000000,0x82000000=0x82000100,0x82000004=3,0x82000100=0x83000000,0x82000104=0x83000100,0x82000108=0x83000200,0x81000028=0 PPC_AFTER=fn_802C539C:a3+0=0;fn_802C539C:a4+0=0;fn_802C539C:a5+0=1;fn_802C539C:a6+0=1 PPC_RETSEQ=fn_802C53FC=0/0/1/0/0/1,fn_802C55E4=3/3/1/1/0/0/2/2/3/3/1/1/0/0/2/2 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000018=2,0x8100001c=3,0x81000020=0x82000000,0x82000000=0x82000100,0x82000004=3,0x82000100=0x83000000,0x82000104=0x83000100,0x82000108=0x83000200,0x81000028=0 PPC_RET=fn_801BB95C=0
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000018=2,0x8100001c=3,0x81000020=0x82000000,0x82000000=0x82000100,0x82000004=3,0x82000100=0x83000000,0x82000104=0x83000100,0x82000108=0x83000200,0x81000028=0 PPC_AFTER=fn_802C539C:a3+0=0;fn_802C539C:a4+0=0;fn_802C539C:a5+0=1;fn_802C539C:a6+0=1 PPC_RETSEQ=fn_801BB95C=0x93100000/0 PPC_VRET=1
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000018=2,0x8100001c=3,0x81000020=0x82000000,0x82000000=0x82000100,0x82000004=3,0x82000100=0x83000000,0x82000104=0x83000100,0x82000108=0x83000200,0x81000028=0 PPC_AFTER=fn_802C539C:a3+0=0;fn_802C539C:a4+0=0;fn_802C539C:a5+0=1;fn_802C539C:a6+0=1 PPC_RETSEQ=fn_801BB95C=0x93100000/0x93200000/0 PPC_VRET=1
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000018=2,0x8100001c=3,0x81000020=0x82000000,0x82000000=0x82000100,0x82000004=3,0x82000100=0x83000000,0x82000104=0x83000100,0x82000108=0x83000200,0x81000028=0 PPC_AFTER=fn_802C539C:a3+0=0;fn_802C539C:a4+0=0;fn_802C539C:a5+0=1;fn_802C539C:a6+0=1 PPC_RETSEQ=fn_801BB95C=0x93100000/0x93200000/0x93300000/0 PPC_VRET=1
// ppcdiff-plain: off the stubbed fn_802C539C fills the cell range outputs with float bit patterns (huge loop bounds) and the element count is random; steered 2x3 grid with 3 elements below
#include "math/vec.h"
#define F(T, p, off) PORT_F(T, p, off)
struct PL { GP(GP(char)) data; S32 count; };
struct Box16 { F32 a, b, c, d; };
struct Elem {
    char pad[4];
    virtual void V0();
    virtual Vec3f V1();
    virtual int V2(void* box);  // in a2=4
};
struct Cell8 { S32 a, b; Cell8() {} ~Cell8() {} };
extern "C" {
int fn_802C53FC(void*, void*);  // in a2=3
void fn_802C539C(void*, void*, S32*, S32*, S32*, S32*);  // in a2=3 out a3=1 a4=1 a5=1 a6=1
void fn_802C5320(Box16* out, void* o, int x, int y);   // out a1=4 (fills the cell box; the original passes it as r3, the callee defines it so)
int fn_802C55E4(void*, int, int);
void fn_802C5490(void*, S32*, int);
void fn_802C55F4(void*, void*);
void fn_801B77D8(const char*, ...);
extern char lbl_80384AF0[];
}
static inline Elem* At(PL* pl, int k)
{
    int n = pl->count;
    if (k < 0) {
        do {
            k += n;
        } while (k < 0);
    }
    if (k >= n) {
        do {
            k -= n;
        } while (k >= n);
    }
    return (Elem*)pl->data[k];
}
extern "C" int fn_802C497C(char* o)
{
    int outside = 0;
    S32* cnt = PORT_NEW_ARR(S32, F(S32, o, 0x1c) * F(S32, o, 0x18));
    if (!cnt)
        return 0;
    for (int i = 0; i < F(S32, o, 0x1c) * F(S32, o, 0x18); i++)
        cnt[i] = 0;
    int total = 0;
    int nd = 0;
    for (int k = 0; k < F(GP(PL), o, 0x20)->count; k++) {
        Vec3f v = At(F(GP(PL), o, 0x20), k)->V1();
        if (fn_802C53FC(o, &v)) {
            outside++;
            total++;
            continue;
        }
        int xlo;
        int ylo;
        int xhi;
        int yhi;
        fn_802C539C(o, &v, &xlo, &ylo, &xhi, &yhi);
        for (int y = ylo; y <= yhi; y++) {
            for (int x = xlo; x <= xhi; x++) {
                PORT_TEMP0(Box16, box); fn_802C5320(&box, o, x, y);
                if (At(F(GP(PL), o, 0x20), k)->V2(&box)) {
                    int idx = fn_802C55E4(o, x, y);
                    if (cnt[idx] == 0)
                        nd++;
                    cnt[idx] = cnt[idx] + 1;
                    total++;
                }
            }
        }
    }
    int bytes = total * 4;
    F(GP(S32), o, 0x30) = PORT_NEW_ARR(S32, total);
    if (!F(GP(S32), o, 0x30)) {
        if (cnt)
            delete[] cnt;
        return 0;
    }
    int nc = nd + 1;
    int used = bytes + nc * 8;
    F(GP(Cell8), o, 0x34) = new Cell8[nc];
    if (!F(GP(Cell8), o, 0x34)) {
        if (cnt)
            delete[] cnt;
        return 0;
    }
    F(GP(S32), o, 0x38) = PORT_NEW_ARR(S32, F(S32, o, 0x1c) * F(S32, o, 0x18));
    used += F(S32, o, 0x1c) * F(S32, o, 0x18) * 4;
    if (!F(GP(S32), o, 0x38)) {
        if (cnt)
            delete[] cnt;
        return 0;
    }
    int i = 0;
    for (int y = 0; y < F(S32, o, 0x1c); y++)
        for (int x = 0; x < F(S32, o, 0x18); x++)
            F(GP(S32), o, 0x38)[i++] = 0;
    int off = 0;
    F(GP(char), o, 0x3c) = (char*)F(GP(Cell8), o, 0x34);
    fn_802C5490(F(GP(char), o, 0x34), F(GP(S32), o, 0x30) + off, outside);
    off = outside;
    int ncell = 1;
    for (int k = 0; k < F(GP(PL), o, 0x20)->count; k++) {
        Vec3f v = At(F(GP(PL), o, 0x20), k)->V1();
        if (fn_802C53FC(o, &v)) {
            fn_802C55F4(F(GP(char), o, 0x3c), At(F(GP(PL), o, 0x20), k));
            F(S32, o, 0x28) = F(S32, o, 0x28) + 1;
            continue;
        }
        int xlo;
        int ylo;
        int xhi;
        int yhi;
        fn_802C539C(o, &v, &xlo, &ylo, &xhi, &yhi);
        for (int y = ylo; y <= yhi; y++) {
            for (int x = xlo; x <= xhi; x++) {
                PORT_TEMP0(Box16, box); fn_802C5320(&box, o, x, y);
                if (At(F(GP(PL), o, 0x20), k)->V2(&box)) {
                    int idx = fn_802C55E4(o, x, y);
                    if (F(GP(S32), o, 0x38)[idx] == 0) {
                        F(GP(S32), o, 0x38)[idx] = (int)PORT_ADDR(F(GP(char), o, 0x34) + ncell * 8);
                        ncell++;
                        fn_802C5490((void*)F(GP(S32), o, 0x38)[idx], F(GP(S32), o, 0x30) + off, cnt[idx]);
                        off += cnt[idx];
                    }
                    fn_802C55F4((void*)F(GP(S32), o, 0x38)[idx], At(F(GP(PL), o, 0x20), k));
                    int m = F(S32, (char*)F(GP(S32), o, 0x38)[idx], 4) + F(S32, F(GP(char), o, 0x3c), 4);
                    if (m > F(S32, o, 0x28))
                        F(S32, o, 0x28) = m;
                }
            }
        }
    }
    if (cnt)
        delete[] cnt;
    fn_801B77D8(lbl_80384AF0, F(S32, o, 0x1c), (int)F(S32, o, 0x18), used);
    F(S32, o, 0x2c) = 1;
    return 1;
}
