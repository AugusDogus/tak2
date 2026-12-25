#include "port/types.h"
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
struct Vec3f { F32 x, y, z; Vec3f() {} void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; } };
struct Vec2f { F32 x, y; Vec2f() {} };
struct Color { U8 a, r, g, b; };
struct Rect {
    F32 x0, y0, x1, y1;
    void Set(float a, float b, float c, float d) { x0 = a; y0 = b; x1 = c; y1 = d; }
};
struct UV { F32 u, v; };
struct Cell {
    S32 z0[2], nrm[2], z2[2];
    S32 nbr[2][6];
    U32 flags;
    Vec3f pos;           // 0x4c
    Vec2f uv[6];         // 0x58
    F32 rnd[3];          // 0x88
    UV rate[6];          // 0x94
    Vec3f vel;           // 0xc4
    F32 d0[4];
    Cell() {
        for (int i = 0; i < 2; i++) {
            z0[i] = 0;
            nrm[i] = 0;
            z2[i] = 0;
            for (int j = 0; j < 6; j++) nbr[i][j] = 0;
        }
        flags = 0;
    }
};
struct Tex { S16 id; U8 b8, b9, ba, bb, bc; };
struct Layer { char pad[6]; Tex t; char pade[0x1a]; };
struct VbDesc { char pad[0x24]; S32 stride; S32 v28; GP(char) data; S32 size; S32 v34[4]; S32 uvOff[8]; };
struct VertBuf {
    GP(VbDesc) d;
    UV& Uv(int i, int k) { return *(UV*)(d->data + (i * d->stride + d->uvOff[k])); }
};
struct Prim { S32 v[7]; };
struct Water {
    // the offset of the texture part is added to the scaled index before the array base, as retail does
    Tex& LayerTex(int k) { return *(Tex*)((char*)(Layer*)layers + (k * sizeof(Layer) + 6)); }
    char pad[0x8c]; GP(char) inst;
    GP(Cell) cells; S32 w, h; F32 dx, dy, idx, idy; VertBuf mesh; Prim prim; S32 fcc; S32 fd0;
    char padd4[0x48]; GP(Layer) layers; S32 n;
    char pad124[0x240]; S32 f364; S32 f368; S32 f36c; char pad370[0xc];
    S32 clip; Rect rect; GP(char) box;
};
extern "C" {
Cell* fn_80308024(Water*, int, int);
void fn_802BDD70(Prim*, int, int, int, int, int, int, int);
int fn_802C0C28(VertBuf*, int, int, S32*);
void fn_802C0C7C(VertBuf*);
void fn_802BDD68(Prim*, VertBuf*);
void fn_802BDA0C(Prim*, S16*, U16);
int fn_802E42DC(Water*, int, int);
int fn_802E4618(Water*, int, int);
void fn_802E49BC(Water*, Color*);
void fn_802E4A30(Water*);
void fn_802C0E3C(VertBuf*);
}
extern "C" int fn_802E0DF4(Water* o, int W, int H, float cx, float cy, int flag, int edge, int tint, int a7, int a8, Color* col)
{
    if (!o->layers || W <= 1 || H <= 1) return 0;
    o->fd0 = flag;
    if (flag) o->f364 = 1;
    o->w = W;
    o->h = H;
    o->dx = cx / (float)(W - 1);
    o->dy = cy / (float)(H - 1);
    o->idx = 1.0f / o->dx;
    o->idy = 1.0f / o->dy;
    o->cells = new Cell[W * H];
    for (int i = 0; i < o->w * o->h; i++) o->cells[i].vel.Zero();
    if (!o->cells) return 0;
    if (edge) {
        for (int y = 0; y < o->h; y++) {
            Cell* a = fn_80308024(o, 0, y);
            Cell* b = fn_80308024(o, o->w - 1, y);
            a->flags |= 1;
            b->flags |= 1;
        }
        for (int x = 1; x < o->w - 1; x++) {
            Cell* a = fn_80308024(o, x, 0);
            Cell* b = fn_80308024(o, x, o->h - 1);
            a->flags |= 1;
            b->flags |= 1;
        }
    }
    S32 uvs[8] = { 0 };
    if (o->n > 0) uvs[0] = 2;
    if (o->n > 1) uvs[1] = 2;
    if (o->n > 2) uvs[2] = 2;
    if (o->n > 3) uvs[3] = 2;
    if (o->n > 4) uvs[4] = 2;
    if (o->n > 5) uvs[5] = 2;
    if (o->n > 6) uvs[6] = 2;
    if (o->n > 7) uvs[7] = 2;
    fn_802C0C28(&o->mesh, o->h * o->w, 1, uvs);
    fn_802C0C7C(&o->mesh);
    int x, y, j;
    for (x = 0; x < o->n; x++) {
        Tex& t = o->LayerTex(x);
        fn_802BDD70(&o->prim, x, t.id, t.b8, t.ba, t.bb, t.bc, t.b9);
    }
    for (x = 0; x < o->w; x++)
        for (y = 0; y < o->h; y++)
            for (j = 0; j < o->n; j++) {
                UV& t = o->mesh.Uv(x + y * o->w, j);
                t.u = 0.0f;
                t.v = 0.0f;
            }
    fn_802BDD68(&o->prim, &o->mesh);
    S16* tmp = new S16[o->w * 2];
    for (y = 0; y < o->h - 1; y++) {
        for (x = 0; x < o->w; x++) {
            tmp[x * 2] = x + y * o->w;
            tmp[x * 2 + 1] = x + (y + 1) * o->w;
        }
        fn_802BDA0C(&o->prim, tmp, o->w * 2);
    }
    delete[] tmp;
    int ok = 1;
    for (y = 0; y < o->w - 1 && ok; y++)
        if (!fn_802E42DC(o, y, y + 1)) ok = 0;
    if (!ok) {
        delete[] (char*)o->cells;
        o->cells = 0;
        return 0;
    }
    if (!fn_802E4618(o, a7, a8)) return 0;
    Color c = { 0xff, 0, 0, 0 };
    c.r = 0xff; c.g = 0xff; c.b = 0xff;
    if (!col) col = &c;
    if (tint || o->f36c) fn_802E49BC(o, col);
    fn_802E4A30(o);
    F32 x0 = 0.0f, y0 = 0.0f, x1 = o->dx * (float)(o->w - 1), y1 = o->dy * (float)(o->h - 1);
    ++*(S32*)&x0;
    ++*(S32*)&y0;
    --*(S32*)&x1;
    --*(S32*)&y1;
    o->clip = 1;
    o->rect.Set(x0, y0, x1, y1);
    o->box = o->inst + 0x60;
    fn_802C0E3C(&o->mesh);
    return 1;
}
