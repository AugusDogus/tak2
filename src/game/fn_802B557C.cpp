#include "port/types.h"
struct Packet { GP(Packet) next; char pad[0xc]; S32 size; char pad2[2]; U16 tris; char pad3[1]; U8 flags; char pad1a[6]; char data[1]; };
struct Stats { char pad[0x35c]; S32 tris, stripTris, listTris, verts, drawn; void Add(int n, int strip) { tris += n; if (strip) stripTris += n; else listTris += n; } };
struct Mgr { char pad[0x3c]; GP(Stats) stats; };
struct W { char pad[1]; U8 flags; };
struct Mesh { char pad[0x54]; S32 pos; char pad58[0x1c]; S32 verts; GP(Packet) packets; char pad7c[0x14]; S32 uv; };
extern "C" {
extern Mgr lbl_803D6A08;
extern GP(W) lbl_804057E4;
void fn_802BA2C4(int);
void MatrixStack__Load(void* m);   // load a 4x4 matrix
void GXSetArray(int, int, int);
void GXFlush(void);
void RenderState__Change(int, int);
void GXCallDisplayList(void*, int);
}
// a = the 4x4 matrix to load (the caller passes its current matrix)
extern "C" void fn_802B557C(Mesh* o, void* a)
{
    fn_802BA2C4(1);
    MatrixStack__Load(a);
    GXSetArray(9, o->pos, 0xc);
    GXSetArray(0xd, o->uv, 8);
    GXFlush();
    for (Packet* n = o->packets; n; n = n->next) {
        if (n->flags & 0x20) {
            RenderState__Change(2, n->flags & 2 ? 2 : 1);
            GXCallDisplayList(n->data, n->size);
            if (lbl_803D6A08.stats) {
                lbl_803D6A08.stats->tris += n->tris;
                if (lbl_804057E4->flags & 4)
                    lbl_803D6A08.stats->stripTris += n->tris;
                else
                    lbl_803D6A08.stats->listTris += n->tris;
            }
            if (lbl_803D6A08.stats)
                lbl_803D6A08.stats->drawn += n->tris;
        }
    }
    if (lbl_803D6A08.stats)
        lbl_803D6A08.stats->verts += o->verts;
}
