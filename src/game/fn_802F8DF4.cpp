#include "port/types.h"
struct M { char pad[0x24]; S32 stride; char pad2[0x2c - 0x28]; GP(char) data; char pad3[0x38 - 0x30]; S32 off; };
struct O { GP(M) m; };
extern "C" {
extern GP(O) lbl_804060E4;
extern S32 lbl_804060E8;
extern S32 lbl_804060EC;
extern U32 lbl_804060FC;
void fn_802C0C7C(O*);
void fn_802C0E3C(O*);
}
extern "C" void fn_802F8DF4(unsigned c)
{
    // The colour word as its big-endian bytes (the original punned it through a union; on the host a union's bytes are
    // little-endian, so the byte view is explicit here, 2026-10-07).
    unsigned char b0 = c >> 24, b1 = c >> 16, b2 = c >> 8, b3 = c;
    int v = (c >> 23) & 0x1fe;
    int a = 0xff;
    if (!(v >= 0xff))
        a = v;
    b0 = a;
    int b = b1 * 2;
    int bb = 0xff;
    if (!(b >= 0xff))
        bb = b;
    b1 = bb;
    int cc = b2 * 2;
    int c2 = 0xff;
    if (!(cc >= 0xff))
        c2 = cc;
    b2 = c2;
    int dd = b3 * 2;
    int d2 = 0xff;
    if (!(dd >= 0xff))
        d2 = dd;
    b3 = d2;
    unsigned w = ((unsigned)b3 << 24) | ((unsigned)b2 << 16) | ((unsigned)b1 << 8) | b0;   // bytes 0/3 and 1/2 swapped
    fn_802C0C7C(lbl_804060E4);
    lbl_804060FC = c;
    int i = 0;
    if (i < lbl_804060E8 + 1) {
        do {
            int j = 0;
            int ni = i + 1;
            if (j < lbl_804060EC + 1) {
                do {
                    M* m = lbl_804060E4->m;
                    int idx = j + i * (lbl_804060EC + 1);
                    j++;
                    *(U32*)(m->data + (idx * m->stride + m->off)) = w;
                } while (j < lbl_804060EC + 1);
            }
            i = ni;
        } while (i < lbl_804060E8 + 1);
    }
    fn_802C0E3C(lbl_804060E4);
}
