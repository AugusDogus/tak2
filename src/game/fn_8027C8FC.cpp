#include "port/types.h"
#include "math/vec.h"
struct Buf { char pad[0x24]; S32 stride; S32 pad28; GP(char) data; char pad30[0x10]; S32 normal; };
struct Mesh { GP(Buf) buf; };
struct Ref {
    GP(Mesh) mesh; S32 index;
    Vec3f& Pos() { return *(Vec3f*)(mesh->buf->data + index * mesh->buf->stride); }
    Vec3f& Normal() { return *(Vec3f*)(mesh->buf->data + (index * mesh->buf->stride + mesh->buf->normal)); }
};
struct Def { char pad[0xc]; U16 front, back; char pad10[9]; U8 flags; char pad1a[2]; };
struct Defs { S32 pad; GP(Def) defs; };
struct Inst { GP(Ref) refs; char pad4[0x18]; F32 thickness; S32 pad20; };
struct Obj { S32 pad; GP(Defs) d; S32 pad8; GP(Inst) inst; };
extern "C" void fn_8027C8FC(Obj* o, int i)
{
    Ref* first = o->inst[i].refs;
    Vec3f* pos = &first->Pos();
    Vec3f* nrm = &first->Normal();
    Ref* r = first + 1;
    unsigned j;
    for (j = 1; j < o->d->defs[i].front; j++) {
        r->Pos() = *pos;
        r->Normal() = *nrm;
        r++;
    }
    if (o->d->defs[i].back) {
        float x = -nrm->x, y = -nrm->y, z = -nrm->z;
        Vec3f n;
        n.x = x;
        n.y = y;
        n.z = z;
        Vec3f p = *pos;
        if (o->d->defs[i].flags & 1) p += n * o->inst[i].thickness;
        for (j = 0; j < o->d->defs[i].back; j++) {
            r->Pos() = p;
            r->Normal() = n;
            r++;
        }
    }
}
