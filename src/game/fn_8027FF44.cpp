#include "port/types.h"
struct Buf { char pad[0x24]; S32 stride; char pad2[4]; GP(char) data; };
struct Owner { GP(Buf) buf; };
struct Ref { GP(Owner) owner; S32 idx; };
struct Vert { GP(Ref) ref; F32 x, y, z; char pad[0x20 - 0x10]; S32 fixed; };
struct Src { char pad[0x19]; U8 flags; char pad2[2]; };
struct Tri { U16 a, b, c; };
struct Edge { U16 a, b; };
struct Desc {
    S32 w0;
    GP(Src) src;
    S32 w8;
    GP(Tri) tris;
    GP(Edge) edges;
    GP(U16) points;
    char pad[0x28 - 0x18];
    U16 nVerts, h2a, nTris, nEdges, nPoints;
};
struct O { S32 w0; GP(Desc) desc; S32 w8; GP(Vert) verts; };
extern "C" {
void fn_801BDB9C(float, void*, int);
void fn_801BE82C(float, float, void*, void*, void*, int);
void fn_801BDA74(void*, void*, int);
}
extern "C" void fn_8027FF44(O* o)
{
    unsigned i;
    for (i = 0; i < o->desc->nVerts; i++) {
        if (o->verts[i].fixed) {
            Ref* r = o->verts[i].ref;
            Buf* b = r->owner->buf;
            fn_801BDB9C(0.025f, b->data + r->idx * b->stride, 4);
        } else if (o->desc->src[i].flags & 2) {
            Ref* r = o->verts[i].ref;
            Buf* b = r->owner->buf;
            fn_801BDB9C(0.025f, b->data + r->idx * b->stride, 0);
        }
    }
    for (i = 0; i < o->desc->nTris; i++) {
        fn_801BE82C(0.025f, 0.5f, &o->verts[o->desc->tris[i].a].x, &o->verts[o->desc->tris[i].b].x, &o->verts[o->desc->tris[i].c].x, 6);
    }
    for (i = 0; i < o->desc->nEdges; i++) {
        fn_801BDA74(&o->verts[o->desc->edges[i].a].x, &o->verts[o->desc->edges[i].b].x, 1);
    }
    for (i = 0; i < o->desc->nPoints; i++) {
        fn_801BDB9C(0.025f, &o->verts[o->desc->points[i]].x, 2);
    }
}
