#include "port/types.h"
// ppcdiff-sweep: poke=0x925001fc PPC_RET=fn_802AB650=1 PPC_POKE=a1+0xc8=0x92500000,0x92500080=0x92510000,0x92510174=0x92520000,0x92520000=2,0x9252000c=0x92530000,0x92530008=0,0x92530024=0x800078E4,a1+0x174=0x92540000,0x92540004=0x92550000,0x92550008=0x92560000,0x92560084=0x800078E4,0x92510104=0
// ppcdiff-run: PPC_RET=fn_802AB650=0 PPC_POKE=a1+0xc8=0x92500000,0x92500080=0x92510000,0x92510174=0x92520000,0x92520000=2,0x9252000c=0x92530000,0x92530008=0,0x92530024=0x800078E4,a1+0x174=0x92540000,0x92540004=0x92550000,0x92550008=0x92560000,0x92560084=0x800078E4,0x92510104=0x800000,0x925001fc=0x28 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_802AB650=1 PPC_POKE=a1+0xc8=0x92500000,0x92500080=0x92510000,0x92510174=0x92520000,0x92520000=2,0x9252000c=0x92530000,0x92530008=0,0x92530024=0x800078E4,a1+0x174=0x92540000,0x92540004=0x92550000,0x92550008=0x92560000,0x92560084=0x800078E4,0x92510104=0x800000
// ppcdiff-run: PPC_RET=fn_802AB650=1 PPC_POKE=a1+0xc8=0x92500000,0x92500080=0x92510000,0x92510174=0x92520000,0x92520000=2,0x9252000c=0x92530000,0x92530008=0,0x92530024=0x800078E4,a1+0x174=0x92540000,0x92540004=0x92550000,0x92550008=0x92560000,0x92560084=0x800078E4,0x92510104=0,0x925001fc=0x1f,0x92560084=0
extern "C" void fn_800078E4(void*);
struct CbEntry { S32 state; S32 f4; GP(void) fn; char pad[0x1c - 0xc]; };
struct CbList {
    U32 count; S32 f4, f8; GP(CbEntry) entries;
    // names the function here: as a parameter its address is hoisted out of the loop
    CbEntry* FindHeadControl() {
        CbEntry* r = 0;
        for (unsigned i = 0; i < count; i++) {
            if (entries[i].fn == (void*)fn_800078E4) { r = &entries[i]; break; }
        }
        return r;
    }
};
struct Model { char p0[0x104]; U32 flags; char p108[0x174 - 0x108]; GP(CbList) cbs; };
struct Animal { char p0[0x80]; GP(Model) model; char p84[0x1fc - 0x84]; S32 kind; };
struct Frame { char p0[0x84]; GP(void) fn; char p88[0xa8 - 0x88]; S32 state; };
struct Frames { S32 f0, f4; GP(Frame) cur; };
struct Thread { S32 f0; GP(Frames) frames; };
struct Script { char p0[0xc8]; GP(Animal) self; char pcc[0x174 - 0xcc]; GP(Thread) thread; };
extern "C" {
extern S32 lbl_80404D48, lbl_80404D54, lbl_80404D58, lbl_80404D64, lbl_80404D68;
extern S32 lbl_80404D74, lbl_80404D78, lbl_80404D84, lbl_80404D88, lbl_80404D94;
int fn_802AB650(void*, void*);
void fn_802ABA48(void*, int, int, int);
void fn_802ABA90(void*, int, int, float);
}

// Script: enable/disable the animal's fn_800078E4 update (head control, flag 0x800000).
extern "C" void fn_8000770C(Script* a, void* b) {
    int on = fn_802AB650(a, b) != 0;
    Animal* self = a->self;
    if (((self->model->flags >> 23) & 1) == on) return;
    self->model->flags ^= 0x800000;
    CbEntry* e = self->model->cbs->FindHeadControl();
    if (on) e->state = 0; else e->state = 3;
    Frame* cur = a->thread->frames->cur;
    if (cur->fn == e->fn) cur->state = e->state;
    int h1 = -1, h2 = -1, n = 0;
    switch (self->kind) {
    case 0x1e: n = 2; h1 = lbl_80404D48; break;
    case 0x28: n = 4; h1 = lbl_80404D54; h2 = lbl_80404D58; break;
    case 0x1a: n = 4; h1 = lbl_80404D64; h2 = lbl_80404D68; break;
    case 0x14: n = 4; h1 = lbl_80404D74; h2 = lbl_80404D78; break;
    case 0x15: n = 4; h1 = lbl_80404D84; h2 = lbl_80404D88; break;
    case 0x1f: h1 = lbl_80404D94; n = 8; break;
    }
    fn_802ABA48(self->model, 3, h1, n);
    if (h2 != -1) fn_802ABA90(self->model, 3, h2, 0.0f);
}
