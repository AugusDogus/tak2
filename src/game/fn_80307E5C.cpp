// ppcdiff-run: --sane PPC_ARGS=a2=0
// ppcdiff-run: --sane PPC_ARGS=a2=2
// ppcdiff-run: --sane PPC_ARGS=a2=5
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a2=4
#include "port/types.h"
#include "math/vec.h"
// Vertex buffer with a run-time layout: fields of vertex i live at data + stride * i + offset.
struct VbDesc { char pad[0x24]; S32 stride; S32 v28; GP(char) data; S32 size; S32 v34; S32 colorOff; char pad2[8]; S32 uvOff; };
struct VertBuf {
    GP(VbDesc) d;
    void SetPos(int i, const Vec3f& p) { *(Vec3f*)(d->data + i * d->stride) = p; }
    void SetUV(int i, const Vec2f& t) { *(Vec2f*)(d->data + (i * d->stride + d->uvOff)) = t; }
    void SetColor(int i, U32 c) { *(U32*)(d->data + (i * d->stride + d->colorOff)) = c; }
};
struct Strips {
    char pad[0x48];
    VertBuf vb;             // +0x48
    char pad4c[0x70 - 0x4c];
    U32 color;              // +0x70
};
extern "C" {
extern F32 lbl_8040638C;
extern F32 lbl_80405968;
extern F32 lbl_80404870[];               // texture v offset per strip pair
void fn_802C0C7C(VertBuf*);              // lock a dynamic mesh
void fn_802C0E3C(VertBuf*);              // unlock it
}
// Writes one edge (vertices idx and idx + 1) of a water strip into the dynamic mesh of the strip set: both vertices
// get the strip colour and the positions p0 / p1; the texture coordinates are (1, v) and (0, 1).
extern "C" void fn_80307E5C(Strips* o, int idx, Vec3f* p0, Vec3f* p1, float t)
{
    fn_802C0C7C(&o->vb);
    o->vb.SetColor(idx, o->color);
    o->vb.SetColor(idx + 1, o->color);
    o->vb.SetPos(idx, *p0);
    o->vb.SetPos(idx + 1, *p1);
    Vec2f a, b;
    a.x = 1.0f;
    b.x = 0.0f;
    a.y = t * lbl_8040638C * lbl_80405968 + lbl_80404870[idx >> 1];
    b.y = a.x;
    o->vb.SetUV(idx, a);
    o->vb.SetUV(idx + 1, b);
    fn_802C0E3C(&o->vb);
}
