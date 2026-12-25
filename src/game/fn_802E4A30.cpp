// ppcdiff-plain: off random grid sizes (+0x94 x +0x98 cells, +0x120 layers) loop past the step limit; steered 2x3 grid with 2 layers below
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000094=2,0x81000098=3,0x81000090=0x82000000,0x81000120=2,0x8100009c=0x3f800000,0x810000a0=0x40000000,0x8100012c=0x3f000000,0x81000130=0x40000000,0x8100018c=0x40400000,0x81000190=0x3e800000,0x81000364=1,0x810000d0=0,0x82000008=0,0x8200000c=0x83000000
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000094=2,0x81000098=3,0x81000090=0x82000000,0x81000120=2,0x8100009c=0x3f800000,0x810000a0=0x40000000,0x8100012c=0x3f000000,0x81000130=0x40000000,0x8100018c=0x40400000,0x81000190=0x3e800000,0x81000364=1,0x810000d0=0 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000094=2,0x81000098=3,0x81000090=0x82000000,0x81000120=2,0x8100009c=0x3f800000,0x810000a0=0x40000000,0x8100012c=0x3f000000,0x81000130=0x40000000,0x8100018c=0x40400000,0x81000190=0x3e800000,0x81000364=0
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000094=2,0x81000098=3,0x81000090=0x82000000,0x81000120=2,0x8100009c=0x3f800000,0x810000a0=0x40000000,0x8100012c=0x3f000000,0x81000130=0x40000000,0x8100018c=0x40400000,0x81000190=0x3e800000,0x81000364=1,0x810000d0=1,0x81000120=0
#include "port/types.h"
struct Vec2f {
    F32 x, y;
    void SetX(float a) { x = a; }
    void SetY(float a) { y = a; }
};
struct Vec4f { F32 x, y, z, w; Vec4f() {} Vec4f(float a, float b, float c, float d) { x = a; y = b; z = c; w = d; } };
struct Vec3f { F32 x, y, z; Vec3f() {} Vec3f(float a, float b, float c) { x = a; y = b; z = c; } void Set(float a, float b, float c) { x = a; y = b; z = c; } };
extern "C" {
extern const F32 lbl_80406F6C;              // two pi
int fn_8030C594(void);
}
static inline float Random() { return (float)(int)(U16)fn_8030C594() * (1.0f / 65535.0f); }
struct Cell {
    S32 z0[2];
    GP(Vec3f) nrm[2];
    char pad[0x4c - 0x10];
    Vec3f pos;                  // +0x4c
    Vec2f uv[6];                // +0x58
    Vec3f phase;                // +0x88
    Vec2f uvPhase[7];           // +0x94
    char padcc[4];
    F32 fd0, fd4, fd8, fdc;
    void Add(Vec3f* p) { for (int k = 0; k < 2; k++) if (!nrm[k]) { nrm[k] = p; return; } }
};
struct Layer { S32 f0, kind; Vec2f size; char pad[0x50]; };
struct Water {
    char pad[0x90];
    GP(Cell) cells;             // +0x90
    S32 w, h;
    F32 dx, dy;
    char pada4[0xd0 - 0xa4];
    S32 fd0;                    // +0xd0
    char padd4[0x120 - 0xd4];
    S32 count;                  // +0x120
    Layer layers[6];            // +0x124
    S32 lit;                    // +0x364
    char pad368[8];
    GP(Vec3f) normals;          // +0x370
    Vec4f Grid(int i, int j) { Vec4f r((float)i * dx, (float)j * dy, 0.0f, 0.0f); return r; }
    // Texture position of cell (i, j) in layer k, centred on the grid.
    Vec2f Uv(int i, int j, int k)
    {
        Vec2f r;
        float u = (float)i / (float)(w - 1) * layers[k].size.x - layers[k].size.x * 0.5f;
        float v = (float)j / (float)(h - 1) * layers[k].size.y - layers[k].size.y * 0.5f;
        r.x = u;
        r.y = v;
        return r;
    }
};
static inline void SetNrm(GP(Vec3f)* l, const Vec3f& v)
{
    for (int k = 0; k < 2; k++) if (l[k]) *l[k] = v;
}
// Sets up the cells of a water grid: rest position, random phases, texture positions and, if lit, a normal pointing up.
extern "C" void fn_802E4A30(Water* o)
{
    Vec3f up(0.0f, 0.0f, 1.0f);
    int n;
    if (o->lit && !o->fd0) {
        o->normals = new Vec3f[o->w * o->h];
        n = 0;
    }
    for (int j = 0; j < o->h; j++) {
        for (int i = 0; i < o->w; i++) {
            Cell* c = &o->cells[i + j * o->w];
            Vec4f p = o->Grid(i, j);
            c->pos = *(Vec3f*)&p;
            c->phase.Set(Random() * lbl_80406F6C, Random() * lbl_80406F6C, Random() * lbl_80406F6C);
            c->fd0 = 0.0f;
            c->fd4 = 0.0f;
            c->fd8 = 0.0f;
            c->fdc = 0.0f;
            for (int k = 0; k < o->count; k++) {
                c->uv[k] = o->Uv(i, j, k);
                c->uvPhase[k].SetX(Random() * lbl_80406F6C);
                c->uvPhase[k].SetY(Random() * lbl_80406F6C);
            }
            if (o->lit && !o->fd0) {
                c->Add(&o->normals[n++]);
                SetNrm(c->nrm, up);
            }
        }
    }
}
