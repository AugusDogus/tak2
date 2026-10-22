#include "port/types.h"
extern "C" {
struct Obj { char pad[0x108]; S32 id; };
struct Rec { S32 a0, a4, a8, ac; S32 ids[3]; };
struct A {
    char pad[0x7c8]; S32 f7c8;
    char pad2[0x860 - 0x7cc]; S32 f860;
    char pad3[0x88c - 0x864]; S32 f88c; S32 f890;
    char pad4[0x8c4 - 0x894]; GP(Obj) objs[3];
};
Obj* fn_802A5D44(int id);
int fn_800DF184(A* a);
void fn_80093B94(A* a, void* p, int save);
void fn_800DF18C(A* a);
void fn_800DF1C8(A* self, Rec* r, int save) {
    int i;
    if (save) {
        r->a4 = self->f890;
        r->a0 = self->f860;
        r->ac = self->f7c8;
        r->a8 = self->f88c;
        for (i = 0; i < 3; i++)
            if (self->objs[i]) r->ids[i] = self->objs[i]->id;
            else r->ids[i] = -1;
    } else {
        self->f860 = r->a0;
        self->f7c8 = r->ac;
        self->f88c = r->a8;
        self->f890 = r->a4;
        for (i = 0; i < 3; i++)
            if (r->ids[i] != -1) self->objs[i] = fn_802A5D44(r->ids[i]);
    }
    fn_80093B94(self, (char*)r + fn_800DF184(self), save);
    fn_800DF18C(self);
}
}
