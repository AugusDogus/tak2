// ppcdiff-run: --sane PPC_FEWVALS=3 PPC_RET=fn_80108C38=0 PPC_POKE=a2+0x1c=0x92100000,0x9210001c=0x92200000,0x92100028=0,0x92200034=0x92300000,0x92300018=2,0x92300020=0x92400000,0x92400000=0x92500000,0x9240004c=0x92510000
// ppcdiff-run: --sane PPC_RETSEQ=fn_80108C38=0/1 PPC_POKE=a2+0x1c=0x92100000,0x9210001c=0x92200000,0x92100028=0,0x92200034=0x92300000,0x92300018=2,0x92300020=0x92400000,0x92400000=0x92500000,0x9240004c=0x92510000
// ppcdiff-run: --sane PPC_RETSEQ=fn_80108C38=0/0/1 PPC_POKE=a2+0x1c=0x92100000,0x9210001c=0x92200000,0x92100028=0,0x92200034=0x92300000,0x92300018=2,0x92300020=0x92400000,0x92400000=0x92500000,0x9240004c=0x92510000
// ppcdiff-run: --sane PPC_RET=fn_80108C38=1 PPC_POKE=a2+0x1c=0x92100000,0x9210001c=0x92200000,0x92100028=0,0x92200034=0x92300000,0x92300018=2,0x92300020=0x92400000,0x92400000=0x92500000,0x9240004c=0x92510000
// ppcdiff-run: --sane PPC_CMPVALS=1 PPC_RET=fn_80108C38=0 PPC_POKE=a2+0x1c=0x92100000,0x9210001c=0x92200000,0x92100028=0,0x92200034=0x92300000,0x92300018=2,0x92300020=0x92400000,0x92400000=0x92500000,0x9240004c=0x92510000
// ppcdiff-run: --sane PPC_RET=fn_80108C38=0 PPC_POKE=a2+0x1c=0x92100000,0x9210001c=0x92200000,0x92100028=0,0x92200034=0x92300000,0x92300018=0,0x92300020=0x92400000,0x92400000=0x92500000,0x9240004c=0x92510000
// ppcdiff-run: --sane PPC_POKE=a2+0x1c=0x92100000,0x9210001c=0x92200000,0x92100028=0,0x92200034=0,0x92300018=2,0x92300020=0x92400000,0x92400000=0x92500000,0x9240004c=0x92510000
// ppcdiff-run: PPC_POKE=a2+0x1c=0
// ppcdiff-plain: off random list lengths hit the step limit; the explicit runs cover every path
#include "port/types.h"
#include "math/vec.h"
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
struct Contact { char p0[8]; F32 radius, dist2; Vec3f p10; S32 hasAxis; F32 f20; Vec3f axis; Vec3f dir; Vec3f pos; S32 self; };
struct Idx24 { U8 b[3]; int Get() const { return b[0] | (b[1] << 8) | (b[2] << 16); } };
struct Tri { char p0[6]; U8 owner; U8 f7; Vec3f n; S32 i0, i1; Idx24 i2; U8 pool; Vec3f N() const { return n; }
    const Vec3f& V0() const; const Vec3f& V1() const; const Vec3f& V2() const; };
struct Cell { GP(Tri) tri; char p4[0x48]; };
struct TriList { char p0[0x18]; S32 count; S32 f1c; GP(Cell) cells; int Count() const { return count; } Tri* At(int i) const { return cells[i].tri; } Cell& operator[](int i) { return cells[i]; } };
struct Hits { char p0[0xc]; GP(TriList) list; int Count() const { return list ? list->Count() : 0; } Tri* At(int i) const { return (*list)[i].tri; } };
struct Body { char p0[0x28]; Hits hits; };
struct Node { char p0[0x1c]; GP(Body) body; char p20[8]; GP(Node) next; };
struct Hit { char p0[0x1c]; GP(Node) first; };
extern "C" {
extern GP(Vec3f) lbl_803A81F4[];
int fn_80108C38(Contact*, Vec3f* n, const Vec3f* a, const Vec3f* b, Vec3f* out);
void fn_80108EA0(Contact*, Vec3f*, int);
}
inline const Vec3f& Tri::V0() const { return lbl_803A81F4[pool][i0]; }
inline const Vec3f& Tri::V1() const { return lbl_803A81F4[pool][i1]; }
inline const Vec3f& Tri::V2() const { return lbl_803A81F4[pool][i2.Get()]; }
// Contacts of the query sphere with every triangle of the hit bodies that is not its own: in front of the plane, the
// closest point on an edge (fn_80108C38) or else the projection on the plane is reported to fn_80108EA0.
extern "C" void fn_80108950(Contact* c, Hit* h, int second)
{
    for (Node* k = h->first; k; k = k->next) {
        Hits& t = k->body->hits;
        int n = t.Count();
        for (int i = 0; i < n; i++) {
            Tri* r = t.At(i);
            if (r->owner == c->self) continue;
            PORT_TEMP(Vec3f, nrm)(r->N());
            const Vec3f& a = r->V0();
            const Vec3f& b = r->V1();
            const Vec3f& e = r->V2();
            PORT_TEMP(Vec3f, p)(c->pos - a);
            float d = Dot(nrm, p);
            if (d <= 0.0f) continue;
            if (!fn_80108C38(c, &nrm, &a, &b, &p) && !fn_80108C38(c, &nrm, &b, &e, &p) && !fn_80108C38(c, &nrm, &e, &a, &p))
                p = c->pos - nrm * d;
            fn_80108EA0(c, &p, second);
        }
    }
}
