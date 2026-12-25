// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
typedef struct Key { GP(Key) prev; GP(Key) next; F32 time; } Key;
typedef struct UaVt {
    char pad[0xD8];
    S16 adjD8; S16 padDA;
    GFN(void, fnDC, (void *));
    char padE0[0xF0 - 0xE0];
    S16 adjF0; S16 padF2;
    GFN(S32, fnF4, (void *));
    char padF8[0x100 - 0xF8];
    S16 adj100; S16 pad102;
    GFN(S32, fn104, (void *));
    char pad108[0x110 - 0x108];
    S16 adj110; S16 pad112;
    GFN(void, fn114, (void *));
} UaVt;
typedef struct UiAnimator {
    char pad[4];
    F32 f4;
    F32 f8;
    char pad2[8];
    GP(Key) w20;
    GP(Key) w24;
    char pad3[16];
    GP(UaVt) vt;
} UiAnimator;

void fn_802C6A38(UiAnimator *self, float dt) {
    Key *node;
    Key *k;
    float t;
    float f12;
    float st;
    float ttime;
    float tf4;

    if (self->vt->fnF4((char *)self + self->vt->adjF0) != 0) {
        t = self->f4;
        node = self->w24;
        self->f4 = t + dt;
        if (node != 0 && node->next == 0 && !(node->time > self->f4)) {
            if (self->vt->fn104((char *)self + self->vt->adj100) == 0) {
                self->f4 = self->w24->time;
            } else {
                Key *nd = self->w24;
                f12 = self->f4;
                if (!(f12 < nd->time)) {
                    do {
                        st = f12 - nd->time;
                        self->f4 = st;
                        f12 = st;
                    } while (f12 >= nd->time);
                }
                self->f4 = self->f4 + self->f8;
            }
        }
        if (self->vt->fnF4((char *)self + self->vt->adjF0) != 0) {
            k = self->w20;
            if (k != 0) {
                if (k->prev != 0) {
                    ttime = k->time;
                    tf4 = self->f4;
                    if (!(ttime <= tf4)) {
                    loopA:
                        k = k->prev;
                        self->w20 = k;
                        if (k->prev != 0) {
                            if (k->time > tf4)
                                goto loopA;
                        }
                    }
                }
                {
                    Key *n2 = self->w20;
                    self->w24 = n2;
                    if (n2->next != 0) {
                        float tf4b = self->f4;
                        if (!(n2->time > tf4b)) {
                        loopB:
                            {
                                Key *nx = self->w24->next;
                                self->w24 = nx;
                                if (nx->next != 0) {
                                    if (nx->time <= tf4b)
                                        goto loopB;
                                }
                            }
                        }
                    }
                }
                {
                    Key *n3 = self->w24;
                    Key *pv = n3->prev;
                    self->w20 = pv;
                    if (pv == 0)
                        self->w20 = n3;
                }
                self->vt->fn114((char *)self + self->vt->adj110);
            }
            node = self->w24;
            if (node->time == self->f4) {
                if (self->vt->fn104((char *)self + self->vt->adj100) == 0)
                    self->vt->fnDC((char *)self + self->vt->adjD8);
            }
        }
    }
}
}
