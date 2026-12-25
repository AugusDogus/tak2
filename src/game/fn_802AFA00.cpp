#include "port/types.h"
struct Track {
    U16 frame; S16 left; S16 h4; S16 speed; U32 fl; S32 anim; S32 next;
};
struct Skel { char a[0x18]; S32 dirty; };
struct Slot {
    GFN(void, fn, (int arg, Skel* skel, int index, Track* t, int dt));
    S32 arg; GP(Track) out; Track t; U16 fl; S16 dt; S32 v24; U16 delay; 
    int On() { return fl & 1; }
};
struct Mixer { U32 n; GP(Skel) skel; GP(Slot) slots; };
extern "C" {
void fn_802B0010(Track*, int);
void Bone__UpdateTransform(Skel*);
}
extern "C" void fn_802AFA00(Mixer* o)
{
    int any = 0;
    Slot* slots = o->slots;
    for (unsigned i = 0; i < o->n; i++) {
        if (slots[i].fn) {
            if (slots[i].fl & 1) {
                if (!(slots[i].t.fl & 0x22)) {
                    if ((S16)slots[i].delay <= 0) {
                        slots[i].fl &= ~1;
                        slots[i].t.fl &= ~0xa;
                    } else {
                        slots[i].t.fl |= 0xa;
                        slots[i].t.left = slots[i].delay;
                        slots[i].delay -= slots[i].dt;
                    }
                } else
                    slots[i].fl &= ~1;
            }
            if (slots[i].fl & 2) {
                if (slots[i].fl & 4) slots[i].t.fl |= 0x8000;
                else slots[i].t.fl &= ~0x8000;
                slots[i].fn(slots[i].arg, o->skel, (U8)i, &slots[i].t, slots[i].dt);
                any = 1;
            }
            if (slots[i].out && !slots[i].On()) *slots[i].out = slots[i].t;
            else fn_802B0010(&slots[i].t, slots[i].dt);
        }
    }
    if (any || o->skel->dirty) Bone__UpdateTransform(o->skel);
}
