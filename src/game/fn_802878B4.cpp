#include "port/types.h"
struct P {
    char pad0[2]; U16 fl; char pad1[4]; F32 f8; F32 fc; F32 f10; F32 f14; F32 f18; F32 f1c; F32 f20; F32 f24; GP(P) next;
};
struct G { char pad[0xc]; GP(P) head; char pad2[0x1c - 0x10]; GP(GP(P)) arr; S32 n; };
extern "C" {
extern G lbl_803D6E88;
extern F32 gSecPerTick;
void Oscillator__Evaluate(P*);
void fn_80287864(P*);
}
extern "C" void fn_802878B4(void)
{
    P* q;
    if (!lbl_803D6E88.head) return;
    lbl_803D6E88.n = 0;
    for (q = lbl_803D6E88.head; q; q = q->next) {
        lbl_803D6E88.arr[lbl_803D6E88.n++] = q;
        q->fl |= 1;
    }
    for (int i = 0; i < lbl_803D6E88.n; i++) {
        q = lbl_803D6E88.arr[i];
        if ((q->fl & 1) == 0) continue;
        int die = 0;
        if (q->fl & 2) q->f14 += q->f18 * gSecPerTick;
        if (q->fl & 8) {
            q->fc += q->f10 * gSecPerTick;
            if (q->fc <= 0.0f) q->fl |= 0x20;
        }
        if (q->fl & 4) {
            q->f1c += q->f20 * gSecPerTick;
            if (q->f1c <= 0.0f) q->fl &= ~4;
        }
        if (q->f24 != 0.0f) {
            q->f24 -= gSecPerTick;
            if (q->f24 <= 0.0f) {
                q->f24 = 0.0f;
                if ((q->fl & 0x10) && q->f10 != 0.0f)
                    q->fl |= 8;
                else
                    die = 1;
            }
        }
        Oscillator__Evaluate(q);
        if (q->f8 <= 0.0f && (q->fl & 0x20)) die = 1;
        if (die) fn_80287864(q);
    }
}
