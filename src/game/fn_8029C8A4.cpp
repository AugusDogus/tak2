#include "port/types.h"
struct Vec4 { F32 x, y, z, w; };
struct Color {
    U8 r, g, b, a;
    void Set(const Vec4& v)
    {
        r = (int)(v.x * 255.0f);
        g = (int)(v.y * 255.0f);
        b = (int)(v.z * 255.0f);
        a = (int)(v.w * 255.0f);
    }
    U32 Word() const { return *(U32*)this; }
};
struct Mtx44 {
    F32 m[4][4];
    void SetIdentity()
    {
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
};
// Vertex buffer with a run-time layout: fields of vertex i live at data + stride * i + offset.
struct VbDesc { char pad[0x24]; S32 stride; S32 v28; GP(char) data; S32 size; S32 v34; S32 colorOff; char pad2[8]; S32 uvOff; };
struct VertBuf {
    GP(VbDesc) d;
    void SetPos(int i, float x, float y, float z) { F32* p = (F32*)(d->data + d->stride * i); p[0] = x; p[1] = y; p[2] = z; }
    void SetUV(int i, float u, float v) { F32* p = (F32*)(d->data + (d->stride * i + d->uvOff)); p[0] = u; p[1] = v; }
    void SetColor(int i, U32 c) { U32* p = (U32*)(d->data + (d->stride * i + d->colorOff)); *p = c; }
};
struct Mesh;
struct O { char pad[0x344]; GP(VertBuf) vb; GP(Mesh) mesh; };
extern "C" {
void fn_8029C6AC(O*);
void fn_8029D2B0(O*, Vec4*, U32*);
int fn_802B85E0(void);
void fn_802BDD70(Mesh*, int, S16, int, int, int, int, int);
void fn_802C0C7C(VertBuf*);
void fn_802C0E3C(VertBuf*);
void RenderState__Change(int, int);
void fn_802BE39C(Mesh*, Mtx44*, Mtx44*, Mtx44*, int);
}
extern "C" int fn_8029C8A4(O* o)
{
    Vec4 col;
    U32 flags;
    fn_8029C6AC(o);
    fn_8029D2B0(o, &col, &flags);
    int blend;
    switch (flags & 3) {
    case 1: blend = 8; break;
    case 2: blend = 9; break;
case 0: blend = 1; break; case 3: blend = 1; break; default: blend = 1; break;    }
    fn_802BDD70(o->mesh, 0, fn_802B85E0(), 1, 0, 0, 0, blend);
    Color rgba;
    rgba.Set(col);
U32 c = rgba.Word();    fn_802C0C7C(o->vb);
    o->vb->SetColor(0, c);
    o->vb->SetColor(1, c);
    o->vb->SetColor(2, c);
    o->vb->SetColor(3, c);
    fn_802C0E3C(o->vb);
    Mtx44 m;
    m.SetIdentity();
    RenderState__Change(0x17, 0);
    RenderState__Change(6, 0);
    RenderState__Change(5, 0);
    fn_802BE39C(o->mesh, &m, &m, &m, 0);
    RenderState__Change(6, 1);
    RenderState__Change(0x17, 1);
    RenderState__Change(5, 1);
}
