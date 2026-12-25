#include "port/types.h"
struct Uv { F32 u, v; void Set(float a, float b) { u = a; v = b; } };
struct VertFmt { S32 v[8]; };
// Vertex buffer with a run-time layout: fields of vertex i live at data + stride * i + offset.
struct VbDesc { char pad[0x24]; S32 stride; S32 v28; GP(char) data; S32 size; S32 v34; S32 colorOff; char pad2[8]; S32 uvOff; };
struct VertBuf {
    GP(VbDesc) d;
    Uv& UV(int i) { return *(Uv*)(d->data + (i * d->stride + d->uvOff)); }
};
struct Mesh;
struct Tmpl { U16 id; U8 life; U8 b3; U8 b4, b5; U16 tex; S32 v8; U32 fl; };
struct Seg { char a[0x2c]; F32 f2c; };
struct Ent {
    U32 id; S32 v4; U16 fl; S32 vc; char pad10[0x24]; GP(Seg) segs; S32 n; S32 v3c; F32 life;
    GP(Mesh) mesh; GP(VertBuf) vb; char pad4c[0x18]; GP(Tmpl) tmpl; S32 color; F32 f6c, f70, f74; S32 v78; F32 f7c; S32 v80; F32 f84;
};
VertBuf* VbCtor(void*) asm("fn_802C0BCC");
Mesh* MeshCtor(void*) asm("ProcModel__Construct");
extern "C" {
extern Uv lbl_80406040;     // two function-local statics with their guards
extern S32 lbl_80406048;
extern Uv lbl_8040604C;
extern S32 lbl_80406054;
void* memset(void*, int, ...);
Ent* fn_802A0A78(void);
void* MemAlloc(int, int);
int VertexBufferRef__Create(VertBuf*, int, int, VertFmt*);
void fn_802C0C7C(VertBuf*);
void fn_802C0E3C(VertBuf*);
int fn_802B85E0(void);
int ProcModel__AllocateGeometry(Mesh*, int);
void fn_802BDD70(Mesh*, int, short, int, int, int, int, int);
void fn_802BDD68(Mesh*, VertBuf*);
void fn_802BDA0C(Mesh*, U16*, unsigned short);
int MemFree(void*);
void fn_802A4D0C(unsigned, int);
}
extern "C" Ent* fn_802A2830(Tmpl* t, int ctx, float rate, int count, S32* color, float alpha, float life, int add, float f84)
{
    Ent* e = fn_802A0A78();
    if (!e) return 0;
    e->vc = ctx;
    e->fl = 0;
    e->tmpl = t;
    if (color) e->color = *color;
    e->f6c = alpha * 255.0f;
    e->f7c = 0.0f;
    e->v78 = 0;
    e->v80 = 0;
    if (t) e->life = (float)(unsigned)t->life * 0.039215688f;
    else e->life = life;
    float per = e->life * 30.0f;
    int n = (int)(rate * per);
    if (count) n = count;
    if (rate == 1.0f) e->fl |= 0x100;
    if (t) e->f84 = (float)(unsigned)t->b3 * 0.19607845f;
    else e->f84 = f84;
    if (t) add = (t->fl >> 2) & 1;
    e->segs = (Seg*)MemAlloc(n * sizeof(Seg), 8);
    e->n = n;
    e->v3c = 0;
    int i;
    for (i = 0; i < n; i++) e->segs[i].f2c = 1.0f;
    e->vb = VbCtor(operator new(4));
    e->mesh = MeshCtor(operator new(0x1c));
    VertFmt fmt;
    VertFmt* pf = &fmt;
    memset(pf, 0, sizeof(fmt));
    fmt.v[0] = 2;
    int nv = n * 2;
    VertexBufferRef__Create(e->vb, nv, 1, pf);
    fn_802C0C7C(e->vb);
    for (i = 0; i < nv; i += 2) {
        if (!lbl_80406048) { lbl_80406040.Set(0.0f, 0.0f); lbl_80406048 = 1; }
        if (!lbl_80406054) { lbl_8040604C.Set(1.0f, 0.0f); lbl_80406054 = 1; }
        e->vb->UV(i) = lbl_80406040;
        e->vb->UV(i + 1) = lbl_8040604C;
    }
    fn_802C0E3C(e->vb);
    int tex;
    if (t) tex = t->tex;
    else tex = fn_802B85E0();
    e->f70 = 1.0f;
    e->f74 = 1.0f;
    if (t) {
        e->f70 = (float)(unsigned)t->b4 * 0.003921569f;
        e->f74 = (float)(unsigned)t->b5 * 0.003921569f;
    }
    ProcModel__AllocateGeometry(e->mesh, 0);
    fn_802BDD70(e->mesh, 0, tex, 3, 1, 1, 1, add ? 8 : 1);
    fn_802BDD68(e->mesh, e->vb);
    U16* idx = (U16*)MemAlloc(nv * sizeof(U16), 8);
    for (i = 0; i < nv; i++) idx[i] = i;
    fn_802BDA0C(e->mesh, idx, nv);
    MemFree(idx);
    fn_802A4D0C(e->id, 0);
    return e;
}
