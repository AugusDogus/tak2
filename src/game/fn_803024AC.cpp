// ppcdiff-plain: off k is a corner index 0..3; a random k indexes the pointer array on the stack out of range, so orig and ours write different wild addresses
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a3=0x92600000,a4=0 PPC_POKE=0x92500144=0x92800000,0x9250015c=0x92700000,0x92600000=0x0500ffff,0x9260000c=0x00010203,0x92600010=0xffff0102,0x92600014=0x03ff0001,0x92600018=0x0203ff00
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a3=0x92600000,a4=0 PPC_POKE=0x92500144=0x92800000,0x9250015c=0x92700000,0x92600000=0x0201ffff,0x9260000c=0x00010203,0x92600010=0xffff0102,0x92600014=0x03ff0001,0x92600018=0x0203ff00
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a3=0x92600000,a4=0 PPC_POKE=0x92500144=0x92800000,0x9250015c=0x92700000,0x92600000=0xffffffff,0x9260000c=0x00010203,0x92600010=0xffff0102,0x92600014=0x03ff0001,0x92600018=0x0203ff00
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a3=0x92600000,a4=0 PPC_POKE=0x92500144=0x92800000,0x9250015c=0x92700000,0x92600000=0x03000102,0x9260000c=0x00010203,0x92600010=0xffff0102,0x92600014=0x03ff0001,0x92600018=0x0203ff00
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a3=0x92600000,a4=1 PPC_POKE=0x92500144=0x92800000,0x9250015c=0x92700000,0x92600000=0x0500ffff,0x9260000c=0x00010203,0x92600010=0xffff0102,0x92600014=0x03ff0001,0x92600018=0x0203ff00
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a3=0x92600000,a4=1 PPC_POKE=0x92500144=0x92800000,0x9250015c=0x92700000,0x92600000=0x0201ffff,0x9260000c=0x00010203,0x92600010=0xffff0102,0x92600014=0x03ff0001,0x92600018=0x0203ff00
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a3=0x92600000,a4=1 PPC_POKE=0x92500144=0x92800000,0x9250015c=0x92700000,0x92600000=0xffffffff,0x9260000c=0x00010203,0x92600010=0xffff0102,0x92600014=0x03ff0001,0x92600018=0x0203ff00
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a3=0x92600000,a4=1 PPC_POKE=0x92500144=0x92800000,0x9250015c=0x92700000,0x92600000=0x03000102,0x9260000c=0x00010203,0x92600010=0xffff0102,0x92600014=0x03ff0001,0x92600018=0x0203ff00
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a3=0x92600000,a4=2 PPC_POKE=0x92500144=0x92800000,0x9250015c=0x92700000,0x92600000=0x0500ffff,0x9260000c=0x00010203,0x92600010=0xffff0102,0x92600014=0x03ff0001,0x92600018=0x0203ff00
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a3=0x92600000,a4=2 PPC_POKE=0x92500144=0x92800000,0x9250015c=0x92700000,0x92600000=0x0201ffff,0x9260000c=0x00010203,0x92600010=0xffff0102,0x92600014=0x03ff0001,0x92600018=0x0203ff00
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a3=0x92600000,a4=2 PPC_POKE=0x92500144=0x92800000,0x9250015c=0x92700000,0x92600000=0xffffffff,0x9260000c=0x00010203,0x92600010=0xffff0102,0x92600014=0x03ff0001,0x92600018=0x0203ff00
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a3=0x92600000,a4=2 PPC_POKE=0x92500144=0x92800000,0x9250015c=0x92700000,0x92600000=0x03000102,0x9260000c=0x00010203,0x92600010=0xffff0102,0x92600014=0x03ff0001,0x92600018=0x0203ff00
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a3=0x92600000,a4=3 PPC_POKE=0x92500144=0x92800000,0x9250015c=0x92700000,0x92600000=0x0500ffff,0x9260000c=0x00010203,0x92600010=0xffff0102,0x92600014=0x03ff0001,0x92600018=0x0203ff00
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a3=0x92600000,a4=3 PPC_POKE=0x92500144=0x92800000,0x9250015c=0x92700000,0x92600000=0x0201ffff,0x9260000c=0x00010203,0x92600010=0xffff0102,0x92600014=0x03ff0001,0x92600018=0x0203ff00
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a3=0x92600000,a4=3 PPC_POKE=0x92500144=0x92800000,0x9250015c=0x92700000,0x92600000=0xffffffff,0x9260000c=0x00010203,0x92600010=0xffff0102,0x92600014=0x03ff0001,0x92600018=0x0203ff00
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a3=0x92600000,a4=3 PPC_POKE=0x92500144=0x92800000,0x9250015c=0x92700000,0x92600000=0x03000102,0x9260000c=0x00010203,0x92600010=0xffff0102,0x92600014=0x03ff0001,0x92600018=0x0203ff00
#include "port/types.h"
#include "math/vec.h"
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; SetCross(r, a, b); return r; }
static inline void Normalize(Vec3f& v) { float l = v.Length(); v *= 1.0f / l; }
struct Cell { Vec3f mid[4]; Vec3f ctr[4]; Vec3f midN[4]; Vec3f ctrN[4]; };   // edge mid-points, child centres, their normals
struct Node {
    U8 parent;          // 0xff = root
    U8 which;           // quadrant in the parent
    U8 a2;
    U8 kid[4];
    U8 a7[4];
    U8 nb[4][4];        // +0xb: finer neighbour cell per quadrant and edge, 0xff = none
    U8 a1b[4];
};
struct Patch {
    char pad[0x144];
    GP(Node) nodes;     // +0x144
    char pad148[0x15c - 0x148];
    GP(Cell) cells;     // +0x15c
    Vec3f corner[5];    // +0x160: four corners, then the centre
    Vec3f normal[5];    // +0x19c
};
extern "C" const S32 lbl_8038ADE0[4][2];   // the two edge vectors of each corner triangle

// Accumulate the normals around child centre `k` of quadtree node `n` (cell `idx`): the edge vectors from the centre
// to its four neighbours (the outer ones found through the parents), normalised, then the weighted normals of the
// four triangles (split in two where a finer neighbour exists) added to the centre and to the neighbours.
extern "C" void fn_803024AC(Patch* t, U8 idx, Node* n, U8 k)
{
    int a = 1;
    if ((k & 1) != 1) a = 0;
    int b = 3;
    if ((k & 2) != 2) b = 2;
    Node* m = n;
    while (m->which == k && m->parent != 0xff) m = &t->nodes[m->parent];
    Vec3f* src;
    Vec3f* acc;
    if (m->parent == 0xff) {
        src = &t->corner[k];
        acc = &t->normal[k];
    } else if ((m->which & 2) == (k & 2)) {
        src = &t->cells[m->parent].mid[b];
        acc = &t->cells[m->parent].midN[b];
    } else if ((m->which & 1) == (k & 1)) {
        src = &t->cells[m->parent].mid[a];
        acc = &t->cells[m->parent].midN[a];
    } else {
        Node* q = &t->nodes[m->parent];
        if (q->parent == 0xff) {
            src = &t->corner[4];
            acc = &t->normal[4];
        } else {
            src = &t->cells[q->parent].ctr[q->which];
            acc = &t->cells[q->parent].ctrN[q->which];
        }
    }
    Vec3f* src3;
    Vec3f* acc3;
    if (n->parent == 0xff) {
        src3 = &t->corner[4];
        acc3 = &t->normal[4];
    } else {
        src3 = &t->cells[n->parent].ctr[n->which];
        acc3 = &t->cells[n->parent].ctrN[n->which];
    }
    Cell* c = &t->cells[idx];
    Vec3f e[4];
    e[(U8)(k ^ 1)] = c->mid[b] - c->ctr[k];
    e[(U8)(k ^ 2)] = c->mid[a] - c->ctr[k];
    e[(U8)(k ^ 3)] = *src3 - c->ctr[k];
    e[k] = *src - c->ctr[k];
    Normalize(e[0]);
    Normalize(e[1]);
    Normalize(e[2]);
    Normalize(e[3]);
    Vec3f* p[4];
    p[(U8)(k ^ 1)] = &c->midN[b];
    p[(U8)(k ^ 2)] = &c->midN[a];
    p[(U8)(k ^ 3)] = acc3;
    p[k] = acc;
    for (int j = 0; j <= 3; j++) {
        Vec3f nn;
        if (n->nb[k][j] != 0xff) {
            for (int i = 0; i < 2; i++) {
                Vec3f d = t->cells[n->nb[k][j]].mid[j ^ 1] - c->ctr[k];
                int v = lbl_8038ADE0[j][i];
                nn = Cross(e[v], d);
                nn *= 0.125f;
                *p[v] += nn;
                c->ctrN[k] += nn;
            }
        } else {
            nn = Cross(e[lbl_8038ADE0[j][0]], e[lbl_8038ADE0[j][1]]);
            c->ctrN[k] += nn * 0.25f;
            nn *= 0.125f;
            *p[lbl_8038ADE0[j][0]] += nn;
            *p[lbl_8038ADE0[j][1]] += nn;
        }
    }
}
