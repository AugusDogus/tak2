#include "port/types.h"
struct VertFmt { S32 v[8]; };
// Vertex buffer with a run-time layout: fields of vertex i live at data + stride * i + offset.
struct VbDesc { char pad[0x24]; S32 stride; S32 v28; GP(char) data; S32 size; S32 v34; S32 colorOff; char pad2[8]; S32 uvOff; };
struct VertBuf {
    GP(VbDesc) d;
    void SetPos(int i, float x, float y, float z) { F32* p = (F32*)(d->data + d->stride * i); p[0] = x; p[1] = y; p[2] = z; }
    void SetUV(int i, float u, float v) { F32* p = (F32*)(d->data + (d->stride * i + d->uvOff)); p[0] = u; p[1] = v; }
    void SetColor(int i, U32 c) { *(U32*)(d->data + (d->stride * i + d->colorOff)) = c; }
};
extern "C" {
void* memset(void*, int, unsigned);
int VertexBufferRef__Create(VertBuf*, int, int, VertFmt*);
void fn_802C0C7C(VertBuf*);
void fn_802C0E3C(VertBuf*);
}
struct Mesh;
VertBuf* VbCtor(void*) asm("fn_802C0BCC");
Mesh* MeshCtor(void*) asm("ProcModel__Construct");
extern "C" {
int ProcModel__AllocateGeometry(Mesh*, int);
void fn_802BDD68(Mesh*, VertBuf*);
int fn_802BDA0C(Mesh*, U16*, int);
}
struct O { char pad[0x344]; GP(VertBuf) vb; GP(Mesh) mesh; };
extern "C" void fn_8029C6AC(O* o)
{
    if (!o->vb) {
        o->vb = VbCtor(operator new(4));
        o->mesh = MeshCtor(operator new(0x1c));
        VertFmt fmt;
        memset(&fmt, 0, sizeof(fmt));
        fmt.v[0] = 2;
        VertexBufferRef__Create(o->vb, 4, 1, &fmt);
        ProcModel__AllocateGeometry(o->mesh, 0);
        fn_802BDD68(o->mesh, o->vb);
        U16 idx[4] = { 0, 1, 2, 3 };
        fn_802BDA0C(o->mesh, idx, 4);
        fn_802C0C7C(o->vb);
        o->vb->SetUV(0, 0.0f, 0.0f);
        o->vb->SetUV(1, 1.0f, 0.0f);
        o->vb->SetUV(2, 0.0f, 1.0f);
        o->vb->SetUV(3, 1.0f, 1.0f);
        o->vb->SetPos(0, -1.0f, -1.0f, -1.0f);
        o->vb->SetPos(1, 1.0f, -1.0f, -1.0f);
        o->vb->SetPos(2, -1.0f, 1.0f, -1.0f);
        o->vb->SetPos(3, 1.0f, 1.0f, -1.0f);
        fn_802C0E3C(o->vb);
    }
}
