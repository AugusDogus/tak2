#include "port/types.h"
#include "math/vec.h"
struct Buf { char pad0[0x24]; S32 stride; char pad28[4]; GP(char) data; char pad30[0x10]; S32 normal; };
struct Mesh { GP(Buf) buf; };
struct Ref {
    GP(Mesh) mesh; S32 index;
    char* Pos() { return mesh->buf->data + index * mesh->buf->stride; }
    char* Normal() { return mesh->buf->data + (index * mesh->buf->stride + mesh->buf->normal); }
};
struct Inst { GP(Ref) refs; char pad4[0x20]; };
struct Model { char pad0[0x28]; U16 vertCount; char pad2a[8]; U16 meshCount; U16 root; };
struct Lods { char pad0[0x1c]; U8 mask[1]; };
struct Obj;
typedef void (Obj::*Fold)(Vec3f*, int);
struct Obj {
    void Keep(Vec3f*, int) asm("SecondaryModel__GetVertexPosition");
    GP(void) vt; GP(Model) model; GP(void) owner; GP(Inst) inst; GP(Ref) refs; GP(Mesh) buffers;
    char pad18[0x2c]; GP(Lods) lods; GP(void) view; U8 flags;
};
extern "C" {
extern U8 lbl_804070F9, lbl_804070FA, lbl_804070FB, lbl_804070FF, lbl_80407101, lbl_80407102;
void fn_802C0C7C(Mesh*);
void fn_802C0E3C(Mesh*);
int fn_80280BD0(void*, void*, int);
void fn_8027BA84(Obj*);
void fn_8027A6C0(Obj*, float, unsigned);
void fn_80279F90(Obj*);
void fn_8027A224(Obj*, float);
int fn_8027BEB8(Obj*, int, void*, Fold);
void fn_8027C8FC(Obj*, int);
}
extern "C" int fn_80279C40(Obj* o, float dt, int arg)
{
    unsigned i;
    for (i = 0; i < o->model->meshCount; i++) fn_802C0C7C(&o->buffers[i]);
    U8 mask;
    if (o->flags & 1) {
        mask = lbl_804070FB | lbl_80407101 | lbl_80407102;
    } else {
        mask = o->lods->mask[fn_80280BD0(o->view, o->inst[o->model->root].refs->Pos(), arg)];
        if ((lbl_804070F9 & mask) && (o->flags & 2)) {
            mask &= ~lbl_804070FA;
            mask |= lbl_804070FB | lbl_80407101;
        }
    }
    if (lbl_804070F9 & mask) {
        if (o->flags & 2) fn_8027BA84(o);
        if (lbl_804070FA & mask) fn_8027A6C0(o, dt, mask);
        else if (lbl_804070FB & mask) fn_80279F90(o);
        else fn_8027A224(o, dt);
        o->flags = 0;
    } else
        o->flags |= 2;
    if (lbl_80407101 & mask) {
        for (i = 0; i < o->model->vertCount; i++) {
            fn_8027BEB8(o, i, o->inst[i].refs->Normal(), &Obj::Keep);
        }
    }
    if (lbl_80407102 & mask)
        for (i = 0; i < o->model->vertCount; i++) fn_8027C8FC(o, i);
    for (i = 0; i < o->model->meshCount; i++) fn_802C0E3C(&o->buffers[i]);
    return (lbl_804070FA & mask) && (lbl_804070FF & mask);
}
