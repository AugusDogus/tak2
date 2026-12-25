#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
#include "game/vtab.h"
#include "math/vec.h"
struct TypeId { U32 value, mask; };
struct VC { VS8(a) VS3(b) virtual int Q(Vec3f* pos, int a5, int k); };
struct Obj { U32 type; char pad4[0x94]; GP(VC) query; };
struct Ent { char pad[0x24]; GP(Vec3f) pos; char pad28[0x5a - 0x28]; unsigned char id; };
struct Node { char pad[0x18]; GP(Ent) ent; char pad1c[0xc]; GP(Node) next; };
struct Tri { char pad[6]; unsigned char id; };
struct Key { GP(Tri) tri; char pad4[0x48]; };
struct Track {
    char pad[0x18];
    S32 count;
    char pad1c[4];
    GP(Key) keys;
    int Count() const { return count; }
    const Key& Get(int i) const { return keys[i]; }
};
struct Path { char pad[0xc]; GP(Track) track; int Count() const { return track ? track->Count() : 0; } };
struct Shape { char pad[0x14]; S32 kind; char pad18[0x10]; Path path; };
struct Holder { char pad[0x1c]; GP(Shape) shape; };
struct Link { char pad[0x14]; GP(Obj) a; GP(Obj) b; union { GP(Node) list; GP(Holder) holder; }; };
extern "C" {
extern TypeId lbl_803C5CFC[];
extern TypeId lbl_803C5C6C[];
extern TypeId lbl_803C5C5C[];
int fn_80237668(Path*, int, Vec3f*);        // position of key i, 0 when out of range
void fn_802377A8(Vec3f*, Path*, int);       // position of key i
}
static inline void Diff(Vec3f& d, const Vec3f& a, const Vec3f& b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    d.x = x;
    d.y = y;
    d.z = z;
}
// Id of the list entry nearest to pos.
static inline void NearestNode(Node* n, const Vec3f* pos, unsigned char* outB)
{
    if (!n) return;
    Vec3f d;
    Ent* e = n->ent;
    Diff(d, *pos, *e->pos);
    Vec3f sq = d.Ref() * d.Ref();
    float best = sq.Ref().Sum();
    *outB = e->id;
    for (n = n->next; n; n = n->next) {
        Ent* e = n->ent;
        Diff(d, *pos, *e->pos);
        Vec3f sq = d.Ref() * d.Ref();
        float dist = sq.Ref().Sum();
        if (dist < best) {
            best = dist;
            *outB = e->id;
        }
    }
}
extern "C" void fn_802C2FD8(Link* node, Vec3f* pos, int a5, unsigned char* outA, unsigned char* outB)
{
    *outA = 0xff;
    *outB = 0xff;
    if (!node) return;
    if ((node->a->type & lbl_803C5CFC[0].mask) == lbl_803C5CFC[0].value) {
        VC* c = node->a->query;
        if (c) *outA = c->Q(pos, a5, -1);
    }
    Obj* b = node->b;
    if ((b->type & lbl_803C5C6C[0].mask) == lbl_803C5C6C[0].value) {
        NearestNode(node->list, pos, outB);
    } else if ((b->type & lbl_803C5C5C[0].mask) == lbl_803C5C5C[0].value) {
        Shape* s = node->holder->shape;
        Path* path = 0;
        if (s->kind == 2) path = &s->path;
        if (!path) return;
        PORT_TEMP0(Vec3f, p);
        if (!fn_80237668(path, 0, &p)) return;
        Vec3f d;
        PORT_TEMP0(Vec3f, q);
        Diff(d, *pos, p);
        Vec3f sq = d * d;
        float best = sq.Ref().Sum();
        int near = 0;
        int count = path->Count();
        for (int i = 1; i < count; i++) {
            fn_802377A8(&q, path, i);
            Diff(d, *pos, q);
            Vec3f sq = d * d;
            float dist = sq.Ref().Sum();
            if (dist < best) {
                best = dist;
                near = i;
            }
        }
        *outB = path->track->Get(near).tri->id;
    } else if ((b->type & lbl_803C5CFC[0].mask) == lbl_803C5CFC[0].value) {
        VC* c = b->query;
        if (c) *outB = c->Q(pos, a5, -1);
    }
}
