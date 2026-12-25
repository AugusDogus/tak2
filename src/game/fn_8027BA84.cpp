// ppcdiff-plain: off random 16-bit element counts make the four loops run past the step limit with --sane; steered mesh (3 verts, 2 edges, 2 tris, 2 quads) below
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000004=0x82000000,0x82000028=0x00030002,0x8200002c=0x00020002,0x82000004=0x83000000,0x82000008=0x84000000,0x8200000c=0x85000000,0x82000010=0x86000000,0x84000000=0x00000001,0x84000004=0x00010002,0x85000000=0x00000001,0x85000004=0x00020001,0x85000008=0,0x86000000=0x00010002,0x86000004=0x00000002,0x83000000=0x3f800000,0x83000004=0,0x83000008=0,0x83000014=0x3f000000,0x83000018=0x00010000,0x8300001c=0,0x83000020=0x3f800000,0x83000024=0,0x83000030=0x40000000,0x83000034=0x00010000,0x83000038=0,0x8300003c=0,0x83000040=0x40000000,0x8300004c=0x3e800000,0x83000050=0,0x81000008=0x87000000,0x87000010=0x3f800000,0x87000014=0,0x87000018=0,0x87000020=0,0x87000024=0x3f800000,0x87000028=0,0x87000030=0,0x87000034=0,0x87000038=0x3f800000,0x8100000c=0x88000000,0x8100001c=0x89000000,0x81000020=0x8a000000,0x81000024=0x8b000000
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_RET=fn_8027BEB8=0 PPC_POKE=0x81000004=0x82000000,0x82000028=0x00030002,0x8200002c=0x00020002,0x82000004=0x83000000,0x82000008=0x84000000,0x8200000c=0x85000000,0x82000010=0x86000000,0x84000000=0x00000001,0x84000004=0x00010002,0x85000000=0x00000001,0x85000004=0x00020001,0x85000008=0,0x86000000=0x00010002,0x86000004=0x00000002,0x83000000=0x3f800000,0x83000004=0,0x83000008=0,0x83000014=0x3f000000,0x83000018=0x00010000,0x8300001c=0,0x83000020=0x3f800000,0x83000024=0,0x83000030=0x40000000,0x83000034=0x00010000,0x83000038=0,0x8300003c=0,0x83000040=0x40000000,0x8300004c=0x3e800000,0x83000050=0,0x81000008=0x87000000,0x87000010=0x3f800000,0x87000014=0,0x87000018=0,0x87000020=0,0x87000024=0x3f800000,0x87000028=0,0x87000030=0,0x87000034=0,0x87000038=0x3f800000,0x8100000c=0x88000000,0x8100001c=0x89000000,0x81000020=0x8a000000,0x81000024=0x8b000000
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_RET=fn_8027BEB8=1 PPC_POKE=0x81000004=0x82000000,0x82000028=0x00030002,0x8200002c=0x00020002,0x82000004=0x83000000,0x82000008=0x84000000,0x8200000c=0x85000000,0x82000010=0x86000000,0x84000000=0x00000001,0x84000004=0x00010002,0x85000000=0x00000001,0x85000004=0x00020001,0x85000008=0,0x86000000=0x00010002,0x86000004=0x00000002,0x83000000=0x3f800000,0x83000004=0,0x83000008=0,0x83000014=0x3f000000,0x83000018=0x00010000,0x8300001c=0,0x83000020=0x3f800000,0x83000024=0,0x83000030=0x40000000,0x83000034=0x00010000,0x83000038=0,0x8300003c=0,0x83000040=0x40000000,0x8300004c=0x3e800000,0x83000050=0,0x81000008=0x87000000,0x87000010=0x3f800000,0x87000014=0,0x87000018=0,0x87000020=0,0x87000024=0x3f800000,0x87000028=0,0x87000030=0,0x87000034=0,0x87000038=0x3f800000,0x8100000c=0x88000000,0x8100001c=0x89000000,0x81000020=0x8a000000,0x81000024=0x8b000000
#include "port/types.h"
#include "math/vec.h"
struct Mtx44 { F32 m[4][4]; };
struct M33 : Mtx33 {
    M33() {}
    void Set(const Mtx44& o)
    {
        m[0] = o.m[0][0]; m[1] = o.m[0][1]; m[2] = o.m[0][2];
        m[3] = o.m[1][0]; m[4] = o.m[1][1]; m[5] = o.m[1][2];
        m[6] = o.m[2][0]; m[7] = o.m[2][1]; m[8] = o.m[2][2];
    }
};
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
struct Vert { Vec3f pos; char padc[8]; F32 radius; U8 pad18; U8 flags; char pad1a[2]; };
struct Edge { U16 a, b; };
struct Tri { U16 a, b, c; };
struct Mesh {
    char pad0[4];
    GP(Vert) verts;
    GP(Edge) edges;
    GP(Tri) tris;
    GP(Edge) links;
    char pad14[0x14];
    U16 vertCount, edgeCount, triCount, linkCount;
    const Vec3f& Pos(int i) const { return verts[i].pos; }
};
struct Inst { char pad0[0x10]; Mtx44 mtx; };
struct Particle { char pad0[0x1c]; F32 radius; char pad20[4]; };
struct Cloth {
    char pad0[4];
    GP(Mesh) mesh;
    GP(Inst) inst;
    GP(Particle) parts;
    char pad10[0xc];
    GP(F32) edgeLenSq;
    GP(F32) triRadius;
    GP(F32) linkRadius;
    Vec3f* VertPos(int) asm("fn_802B165C");
};
typedef Vec3f* (Cloth::*Fold)(int);
extern "C" int fn_8027BEB8(Cloth*, int, Vec3f*, Fold);  // out a3=3
// Rest lengths and radii of a cloth from its mesh, in the scale of the instance matrix.
extern "C" void fn_8027BA84(Cloth* o)
{
    M33 mat;
    mat.Set(o->inst->mtx);
    unsigned i;
    for (i = 0; i < o->mesh->edgeCount; i++) {
        const Vert& a = o->mesh->verts[o->mesh->edges[i].a];
        const Vert& b = o->mesh->verts[o->mesh->edges[i].b];
        Vec3f d = (a.pos - b.pos) * mat;
        o->edgeLenSq[i] = LenSq(d);
    }
    for (i = 0; i < o->mesh->vertCount; i++) {
        if (o->mesh->verts[i].flags & 1) {
            Vec3f n;
            if (fn_8027BEB8(o, i, &n, &Cloth::VertPos))
                o->parts[i].radius = (n * o->mesh->verts[i].radius * mat).Length();
            else
                o->parts[i].radius = o->mesh->verts[i].radius;
        } else {
            o->parts[i].radius = 0.005f;
        }
    }
    for (i = 0; i < o->mesh->triCount; i++) {
        o->triRadius[i] = (o->parts[o->mesh->tris[i].a].radius + o->parts[o->mesh->tris[i].b].radius
                           + o->parts[o->mesh->tris[i].c].radius) * 0.33333334f;
    }
    for (i = 0; i < o->mesh->linkCount; i++) {
        o->linkRadius[i] = (o->parts[o->mesh->links[i].a].radius + o->parts[o->mesh->links[i].b].radius) * 0.5f;
    }
}
