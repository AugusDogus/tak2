// ppcdiff-run: PPC_ARGS=a2=0xff
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=3,a3=0 PPC_POKE=0x92000144=0x92100000,0x92000138=50,0x9200013c=7,0x92000140=0x92200000,0x92000134=0x00090000,0x9210005c=0x00020100,0x92100060=0xffffffff PPC_RET=fn_8030531C=5
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=3,a3=0 PPC_POKE=0x92000144=0x92100000,0x92000138=50,0x9200013c=7,0x92000140=0x92200000,0x92000134=0x00090000,0x9210005c=0x00020100,0x92100060=0xffffffff PPC_RETSEQ=fn_8030531C=5/0x101
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=3,a3=0 PPC_POKE=0x92000144=0x92100000,0x92000138=50,0x9200013c=7,0x92000140=0x92200000,0x92000134=0x00090000,0x9210005c=0x00020100,0x92100060=0xffffffff PPC_RETSEQ=fn_8030531C=0x102/0x101
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=3,a3=1 PPC_POKE=0x92000144=0x92100000,0x92000138=50,0x9200013c=7,0x92000140=0x92200000,0x92000134=0x00090000,0x9210005c=0x00020100,0x92100060=0xffffffff PPC_RET=fn_8030531C=5
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=3,a3=1 PPC_POKE=0x92000144=0x92100000,0x92000138=50,0x9200013c=7,0x92000140=0x92200000,0x92000134=0x00090000,0x9210005c=0x00020100,0x92100060=0xffffffff PPC_RETSEQ=fn_8030531C=5/0x101
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=3,a3=1 PPC_POKE=0x92000144=0x92100000,0x92000138=50,0x9200013c=7,0x92000140=0x92200000,0x92000134=0x00090000,0x9210005c=0x00020100,0x92100060=0xffffffff PPC_RETSEQ=fn_8030531C=0x102/0x101
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=3,a3=2 PPC_POKE=0x92000144=0x92100000,0x92000138=50,0x9200013c=7,0x92000140=0x92200000,0x92000134=0x00090000,0x9210005c=0x00020100,0x92100060=0xffffffff PPC_RET=fn_8030531C=5
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=3,a3=2 PPC_POKE=0x92000144=0x92100000,0x92000138=50,0x9200013c=7,0x92000140=0x92200000,0x92000134=0x00090000,0x9210005c=0x00020100,0x92100060=0xffffffff PPC_RETSEQ=fn_8030531C=5/0x101
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=3,a3=2 PPC_POKE=0x92000144=0x92100000,0x92000138=50,0x9200013c=7,0x92000140=0x92200000,0x92000134=0x00090000,0x9210005c=0x00020100,0x92100060=0xffffffff PPC_RETSEQ=fn_8030531C=0x102/0x101
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=3,a3=3 PPC_POKE=0x92000144=0x92100000,0x92000138=50,0x9200013c=7,0x92000140=0x92200000,0x92000134=0x00090000,0x9210005c=0x00020100,0x92100060=0xffffffff PPC_RET=fn_8030531C=5
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=3,a3=3 PPC_POKE=0x92000144=0x92100000,0x92000138=50,0x9200013c=7,0x92000140=0x92200000,0x92000134=0x00090000,0x9210005c=0x00020100,0x92100060=0xffffffff PPC_RETSEQ=fn_8030531C=5/0x101
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=3,a3=3 PPC_POKE=0x92000144=0x92100000,0x92000138=50,0x9200013c=7,0x92000140=0x92200000,0x92000134=0x00090000,0x9210005c=0x00020100,0x92100060=0xffffffff PPC_RETSEQ=fn_8030531C=0x102/0x101
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=3,a3=1 PPC_POKE=0x92000144=0x92100000,0x92000138=50,0x9200013c=7,0x92000140=0x92200000,0x92000134=0x00090000,0x9210005c=0x00020100,0x92100060=0x0a0b0c0d
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=3,a3=1 PPC_POKE=0x92000144=0x92100000,0x92000138=7,0x9200013c=7,0x92000140=0x92200000,0x92000134=0x00090000,0x9210005c=0x00020100,0x92100060=0xffffffff
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=3,a3=1 PPC_POKE=0x92000144=0x92100000,0x92000138=50,0x9200013c=7,0x92000140=0x92200000,0x92000134=0x00010000,0x9210005c=0x00020100,0x92100060=0xffffffff
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=3,a3=5 PPC_POKE=0x92000144=0x92100000,0x92000138=50,0x9200013c=7,0x92000140=0x92200000,0x92000134=0x00090000,0x9210005c=0x00020100,0x92100060=0xffffffff,0x92100064=0xffffffff
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
// Child `q` (0..3) of quadtree node `node` of a terrain patch (t; 31-byte nodes at +0x144, used +0x13c of +0x138,
// next free node +0x140, depth limit byte +0x135), created on demand. A node holds its parent (+0), its quadrant
// (+1), its depth (+2), its four children (+3..+6) and its four neighbours (+7..+0xa). A new child gets its two
// outer neighbours by asking the parent's neighbours for their matching children (recursively created); if any of
// those fails the new node is given back. Returns the child index, 0xff for no node, 0x101 when the pool is full
// and 0x102 beyond the depth limit (the largest failure code wins).
extern "C" int fn_8030531C(char* t, int node, int q)
{
    if (node == 0xff) return 0xff;
    char* n = F(GP(char), t, 0x144) + node * 0x1f;
    U32 c = F(U8, n, 3 + q);
    if (c != 0xff) return (int)c;
    S32 used = F(S32, t, 0x13c);
    if (used == F(S32, t, 0x138)) return 0x101;
    if ((S32)F(U8, n, 2) + 1 > (S32)F(U8, t, 0x135)) return 0x102;
    char* nn = F(GP(char), t, 0x140);
    F(S32, t, 0x13c) = used + 1;
    int id = used & 0xff;
    F(GP(char), t, 0x140) = nn + 0x1f;
    F(U8, n, 3 + q) = (U8)id;
    F(U8, nn, 6) = 0xff;
    F(U8, nn, 0) = (U8)node;
    F(U8, nn, 1) = (U8)q;
    F(U8, nn, 3) = 0xff;
    F(U8, nn, 4) = 0xff;
    F(U8, nn, 5) = 0xff;
    F(U8, nn, 2) = (U8)(F(U8, n, 2) + 1);
    int pq = F(U8, n, 1);
    int n7 = node, n8 = node, n9 = node, n10 = node;
    switch (q) {
    case 1:
        n9 = fn_8030531C(t, F(U8, n, 9), pq ^ 2);
        n8 = fn_8030531C(t, F(U8, n, 8), pq ^ 1);
        break;
    case 3:
        n10 = fn_8030531C(t, F(U8, n, 0xa), pq ^ 2);
        n8 = fn_8030531C(t, F(U8, n, 8), pq ^ 1);
        break;
    case 0:
        n9 = fn_8030531C(t, F(U8, n, 9), pq ^ 2);
        n7 = fn_8030531C(t, F(U8, n, 7), pq ^ 1);
        break;
    case 2:
        n10 = fn_8030531C(t, F(U8, n, 0xa), pq ^ 2);
        n7 = fn_8030531C(t, F(U8, n, 7), pq ^ 1);
        break;
    default:
        break;
    }
    if (n9 > 0x100 || n8 > 0x100 || n7 > 0x100 || n10 > 0x100) {
        F(GP(char), t, 0x140) = F(GP(char), t, 0x140) - 0x1f;
        F(S32, t, 0x13c) = F(S32, t, 0x13c) - 1;
        F(U8, n, 3 + q) = 0xff;
        int m1 = n10;
        if (n9 > n10) m1 = n9;
        int m2 = n8;
        if (n7 > n8) m2 = n7;
        return m1 > m2 ? m1 : m2;
    }
    F(U8, nn, 7) = (U8)n7;
    F(U8, nn, 9) = (U8)n9;
    F(U8, nn, 8) = (U8)n8;
    F(U8, nn, 0xa) = (U8)n10;
    return id;
}
