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

void SwooshStreak__DestroyResource(void *, int);
int MemFree(void *);
void SList__Remove(void *, void *);
void SList__PushFront(void *, void *);
extern char lbl_803D7078[];
extern char lbl_803D7084[];

void SwooshStreak__FreeEntry(Entry *self) {
    Obj *o = self->obj;
    void *r;
    if (o != 0) {
        o->vt->e.fn((char *)o + o->vt->e.off, 3);
    }
    r = self->res;
    self->obj = 0;
    if (r != 0) {
        SwooshStreak__DestroyResource(r, 3);
    }
    self->res = 0;
    MemFree(self->buf);
    self->buf = 0;
    self->f0 = 0;
    SList__Remove(lbl_803D7084, self);
    SList__PushFront(lbl_803D7078, self);
}
}
