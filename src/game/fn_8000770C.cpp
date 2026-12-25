#include "port/types.h"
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
int ts_PopInt(void*, void*);
void fn_802ABA48(void*, int, int, int);
void fn_802ABA90(void*, int, int, float);
}

// Script: enable/disable the animal's fn_800078E4 update (head control, flag 0x800000).
extern "C" void Animal__EnableHeadControl(Script* a, void* b) {
    int on = ts_PopInt(a, b) != 0;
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
