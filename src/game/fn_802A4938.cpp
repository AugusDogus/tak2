// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
typedef struct VEnt { S16 off; S16 pad; void (*fn)(void *, S32); } VEnt;
typedef struct VTab { char pad[8]; VEnt e; } VTab;
typedef struct Obj { char pad[0x18]; GP(VTab) vt; } Obj;
typedef struct Entry {
    S32 f0; char pad0[0x34 - 4]; GP(void) buf;
    char pad1[0x44 - 0x38]; GP(Obj) obj; GP(void) res;
} Entry;

void fn_802C0BD8(void *, int);
int fn_801BAC74(void *);
void fn_801BBB44(void *, void *);
void fn_801BBC00(void *, void *);
extern char lbl_803D7078[];
extern char lbl_803D7084[];

void fn_802A4938(Entry *self) {
    Obj *o = self->obj;
    void *r;
    if (o != 0) {
        o->vt->e.fn((char *)o + o->vt->e.off, 3);
    }
    r = self->res;
    self->obj = 0;
    if (r != 0) {
        fn_802C0BD8(r, 3);
    }
    self->res = 0;
    fn_801BAC74(self->buf);
    self->buf = 0;
    self->f0 = 0;
    fn_801BBB44(lbl_803D7084, self);
    fn_801BBC00(lbl_803D7078, self);
}
}
