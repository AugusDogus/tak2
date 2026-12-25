// ppcdiff-run: --sane PPC_FEWVALS=3 PPC_RET=fn_800FA0CC=0 PPC_POKE=a2+0x1c=0x92100000,0x9210001c=0x92200000,0x92100028=0,0x92200034=0x92300000,0x92300018=2,0x92300020=0x92400000,0x92400000=0x92500000,0x9240004c=0x92510000
// ppcdiff-run: --sane PPC_RETSEQ=fn_800FA0CC=0/1 PPC_POKE=a2+0x1c=0x92100000,0x9210001c=0x92200000,0x92100028=0,0x92200034=0x92300000,0x92300018=2,0x92300020=0x92400000,0x92400000=0x92500000,0x9240004c=0x92510000
// ppcdiff-run: --sane PPC_RETSEQ=fn_800FA0CC=0/0/1 PPC_POKE=a2+0x1c=0x92100000,0x9210001c=0x92200000,0x92100028=0,0x92200034=0x92300000,0x92300018=2,0x92300020=0x92400000,0x92400000=0x92500000,0x9240004c=0x92510000
// ppcdiff-run: --sane PPC_RET=fn_800FA0CC=1 PPC_POKE=a2+0x1c=0x92100000,0x9210001c=0x92200000,0x92100028=0,0x92200034=0x92300000,0x92300018=2,0x92300020=0x92400000,0x92400000=0x92500000,0x9240004c=0x92510000
// ppcdiff-run: --sane PPC_CMPVALS=1 PPC_RET=fn_800FA0CC=0 PPC_POKE=a2+0x1c=0x92100000,0x9210001c=0x92200000,0x92100028=0,0x92200034=0x92300000,0x92300018=2,0x92300020=0x92400000,0x92400000=0x92500000,0x9240004c=0x92510000
// ppcdiff-run: --sane PPC_RET=fn_800FA0CC=0 PPC_POKE=a2+0x1c=0x92100000,0x9210001c=0x92200000,0x92100028=0,0x92200034=0x92300000,0x92300018=0,0x92300020=0x92400000,0x92400000=0x92500000,0x9240004c=0x92510000
// ppcdiff-run: --sane PPC_POKE=a2+0x1c=0x92100000,0x9210001c=0x92200000,0x92100028=0,0x92200034=0,0x92300018=2,0x92300020=0x92400000,0x92400000=0x92500000,0x9240004c=0x92510000
// ppcdiff-run: PPC_POKE=a2+0x1c=0
// ppcdiff-plain: off random list lengths hit the step limit; the explicit runs cover every path
#include "port/types.h"
#include "math/vec.h"

struct Query {
    U8 pad0[0xb8];
    S32 owner;                      // +0xb8
    U8 padbc[0x220 - 0xbc];
    Vec3f pos;                      // +0x220
};

struct Index24 {
    U8 b0, b1, b2;
    int Get() const { return b0 | (b1 << 8) | (b2 << 16); }
};

extern "C" {
extern GP(Vec3f) lbl_803A81F4[];    // vertex pools by index
int fn_800FA0CC(Query* s, const Vec3f* n, const Vec3f* a, const Vec3f* b, Vec3f* out);
void fn_800FA334(Query* s, const Vec3f* p, int second);
}

struct Tri {
    U8 pad0[6];
    U8 owner;                       // +0x06
    U8 pad7;
    Vec3f normal;                   // +0x08
    S32 i0;                         // +0x14
    S32 i1;                         // +0x18
    Index24 i2;                     // +0x1c
    U8 set;                         // +0x1f
    Vec3f N() const { return normal; }
    Vec3f& P0() { return lbl_803A81F4[set][i0]; }
    Vec3f& P1() { return lbl_803A81F4[set][i1]; }
    Vec3f& P2() { return lbl_803A81F4[set][i2.Get()]; }
};
struct Rec { GP(Tri) tri; U8 pad4[0x48]; };
struct Mesh { U8 pad0[0x18]; S32 count; S32 cap; GP(Rec) recs; int Count() const { return count; } Rec& At(int i) { return recs[i]; } };
struct Group {
    U8 pad0[0xc];
    GP(Mesh) mesh;                  // +0x0c
    int Count() const { if (mesh) return mesh->Count(); return 0; }
    Tri* Get(int i) { return mesh->At(i).tri; }
};
struct Body { U8 pad0[0x28]; Group group; };
struct Node { U8 pad0[0x1c]; GP(Body) body; U8 pad20[8]; GP(Node) next; };
struct List { U8 pad0[0x1c]; GP(Node) head; };

static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }

// Sphere query against collision groups: for every triangle of every group in the list whose owner is not the
// query's own id and that has the centre in front of its plane, the closest point is looked for on the three edges
// (fn_800FA0CC), else it is the projection of the centre on the plane; the point is reported to fn_800FA334.
extern "C" void fn_800F9D80(Query* s, List* list, int second)
{
    for (Node* node = list->head; node; node = node->next) {
        Group* g = &node->body->group;
        int n = g->Count();
        for (int i = 0; i < n; i++) {
            Tri* t = g->Get(i);
            if (t->owner == s->owner) continue;
            Vec3f nrm = t->N();
            Vec3f& v0 = t->P0();
            Vec3f& v1 = t->P1();
            Vec3f& v2 = t->P2();
            Vec3f p = s->pos - v0;
            float dist = Dot(nrm, p);
            if (dist <= 0.0f) continue;
            if (!fn_800FA0CC(s, &nrm, &v0, &v1, &p) && !fn_800FA0CC(s, &nrm, &v1, &v2, &p) &&
                !fn_800FA0CC(s, &nrm, &v2, &v0, &p))
                p = s->pos - nrm * dist;
            fn_800FA334(s, &p, second);
        }
    }
}
