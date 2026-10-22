// ppcdiff-run: --sane PPC_ARGS=a2=0 PPC_POKE=a1+0x144=0x92000000,0x92000000=0x000000ff,0x92000004=0xff00ff00,a1+0x1dc=2,a1+0x43c=0x00010000 PPC_RET=fn_80301CB0=3
// ppcdiff-run: --sane PPC_ARGS=a2=1 PPC_POKE=a1+0x144=0x92000000,0x9200001c=0x00000002,0x92000020=0xffffff00,a1+0x1dc=0,a1+0x43c=0 PPC_RET=fn_80301CB0=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a2=0 PPC_POKE=a1+0x144=0x92000000,0x92000000=0x000000ff,0x92000004=0xff00ff00,a1+0x1dc=1,a1+0x43c=0x00010000 PPC_RET=fn_80301CB0=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
void fn_80303144(char*, float, S32);
int fn_80301CB0(char* t, U8 q, char* rec, S32 i, S32 b, U8* ctrl);   // out a6=1   (builds a leaf cell; number of entries)
void fn_80302F64(char* o, S32 kind, void* a, S32 b);                   // index strips of one mesh part
extern S32 lbl_804060D4;                                               // running entry index
extern const float lbl_8038AE2C[];                                     // 0.5
}
// Water mesh build over the node hierarchy (31-byte records at +0x144, children at +3..+6, 0xff = none): recurses
// into children at half the size; a leaf quadrant builds a cell and indexes the strips of every part (+0x204 list of
// +0x1dc entries, the +0x294 list of as many entries as the view set's +4 count, the single +0x41c part if +0x43c is
// set). The running entry index (lbl_804060D4) restarts at the root and advances by the cell's count.
extern "C" void fn_80303144(char* o, float size, S32 node)
{
    S32 n2 = F(S32, F(GP(char), F(GP(char), o, 0x40), 0x10), 4);
    float h = size * lbl_8038AE2C[0];
    char* rec = F(GP(char), o, 0x144) + node * 31;
    if (node == 0) lbl_804060D4 = node;
    for (U8 i = 0; i <= 3; i++) {
        U8* kids = (U8*)(rec + 3);
        S32 child = kids[i];
        if (child != 0xff) {
            fn_80303144(o, h, child);
        } else {
            U8 q;
            S32 n = fn_80301CB0(o, (U8)node, rec, i, lbl_804060D4, &q);
            S32 j;
            for (j = 0; j < F(S32, o, 0x1dc); j++) fn_80302F64(o, q, o + 0x204 + j * 0x1c, lbl_804060D4);
            for (j = 0; j < n2; j++) fn_80302F64(o, q, o + 0x294 + j * 0x1c, lbl_804060D4);
            if (F(S16, o, 0x43c) != 0) fn_80302F64(o, q, o + 0x41c, lbl_804060D4);
            lbl_804060D4 += n;
        }
    }
}
