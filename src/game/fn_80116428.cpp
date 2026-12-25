// ppcdiff-run: PPC_CMPVALS=1 PPC_POKE=0x803C5D1C=0,0x803C5D20=0,0x803C5D5C=1,0x803C5D60=0
// ppcdiff-run: PPC_CMPVALS=1 PPC_FEWVALS=3 PPC_POKE=0x803C5D1C=0,0x803C5D20=0,0x803C5D5C=1,0x803C5D60=0
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1 PPC_POKE=0x803C5D1C=0,0x803C5D20=0,0x803C5D5C=1,0x803C5D60=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_RET=fn_801BB95C=0 PPC_POKE=0x803C5D1C=0,0x803C5D20=0,0x803C5D5C=1,0x803C5D60=0
// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1 PPC_FEWVALS=3
#include "port/types.h"
#include "math/vec.h"
#include "game/array.h"
extern "C" void fn_802378E0(F32* rect, F32* poly);
struct V3 { F32 x, y, z; };
// 2D (XZ) region: rectangle, origin + size, or a polygon converted by fn_802378E0.
struct QBox {
    F32 x0, z0, x1, z1;
    void Set(float ax0, float az0, float ax1, float az1) { x0 = ax0; z0 = az0; x1 = ax1; z1 = az1; }
};
struct Region2 {
    S32 type;
    QBox box;
    V3 o;
    V3 size;
    F32 poly[7];
    void Update(F32* pts) {
        QBox& b = box;
        switch (type) {
        case 1: {
            const V3& p = o;
            const V3& s = size;
            if (s.x >= 0.0f) { b.x0 = p.x; b.x1 = p.x + s.x; }
            else { b.x0 = p.x + s.x; b.x1 = p.x; }
            if (s.z >= 0.0f) { b.z0 = p.z; b.z1 = p.z + s.z; }
            else { b.z0 = p.z + s.z; b.z1 = p.z; }
            break;
        }
        case 2:
            fn_802378E0(&b.x0, pts);
            break;
        }
    }
    Region2* Updated(F32* pts) { Update(pts); return this; }
};
struct Object;
struct QNode;
extern "C" void fn_8002E788(QNode*, Array<GP(Object)>*, QBox*);
struct QItem {
    char pad[0x14];
    GP(Object) obj;
    char pad2[4];
    GP(QItem) next;
};
// Quadtree node; results array at +0x5c in the root.
struct QNode {
    F32 x0, z0, x1, z1;
    GP(QItem) items;
    char pad[0xc];
    GP(QNode) kids[4];
    char pad2[0x2c];
    Array<GP(Object)> results;

    bool Overlaps(const QBox* r) const {
        return x1 >= r->x0 && x0 <= r->x1 && z0 <= r->z1 && z1 >= r->z0;
    }
    void Query(Array<GP(Object)>* out, QBox* r) {
        if (Overlaps(r)) {
            for (QItem* it = items; it; it = it->next) out->Add(it->obj);
            if (kids[0]) fn_8002E788(kids[0], out, r);
            if (kids[1]) fn_8002E788(kids[1], out, r);
            if (kids[2]) fn_8002E788(kids[2], out, r);
            if (kids[3]) fn_8002E788(kids[3], out, r);
        }
    }
};
static inline S32 Count(const Array<GP(Object)>& a) { return a.count; }
static inline GP(Object)& At(const Array<GP(Object)>& a, int i) { return a.data[i]; }
struct QTree {
    GP(QNode) root;
    // &At(.., 0): the inline element access is needed for the retail order of the null case
    void Find(GP(GP(Object))& list, QBox* r, S32& n) {
        QNode* q = root;
        q->results.Clear();
        q->Query(&q->results, r);
        n = Count(q->results);
        list = n ? &At(q->results, 0) : 0;
    }
    S32 Get(GP(GP(Object))& list, Region2& r, F32* pts) { S32 n; Find(list, &r.Updated(pts)->box, n); return n; }
};

struct TypeId { U32 value, mask; };
struct Object { U32 type; char p4[0x1fc - 4]; S32 kind; };
struct World { char pad[0x10e4]; QTree tree; };
struct Player {
    char pad[0x34];
    Vec3f pos;
    char p40[0x6378 - 0x40];
    Array<GP(Object)> near;
    U32 nearKinds;
    const Vec3f& Pos() const { return pos; }
};
extern "C" {
extern GP(World) lbl_80405750;
extern TypeId lbl_803C5D5C[], lbl_803C5D1C[];
}
static inline void Reset(Array<GP(Object)>& a) { if (a.data) ARR_DEL(a.data); a.count = 0; a.cap = 0; a.data = 0; }
static inline bool IsType(const Object* o, const TypeId* t) { return (o->type & t->mask) == t->value; }
// Rebuild the list of nearby objects of p (+0x6378): everything of the quadtree within +-5 of p's
// position except the type lbl_803C5D5C; also sets the flags at +0x6390 for objects of kinds 0x27/7/0xba.
extern "C" void fn_80116428(Player* p)
{
    int n = 0;                           // the count shares its register with the zeros below
    Reset(p->near);
    Vec3f lo(-5.0f, -5.0f, -5.0f);
    Vec3f hi(5.0f, 5.0f, 5.0f);
    lo += p->Pos();
    hi += p->Pos();
    Region2 r;
    r.type = 0;
    QBox& box = r.box;
    box.Set(lo.x, lo.Ref().z, hi.x, hi.z);
    F32* pts = r.poly;
    GP(GP(Object)) list;
    n = lbl_80405750->tree.Get(list, r, pts);
    p->nearKinds = 0;
    for (int i = 0; i < n; i++) {
        if (IsType(list[i], lbl_803C5D5C)) continue;
        p->near.Add(list[i]);
        if (IsType(list[i], lbl_803C5D1C)) {
            switch (list[i]->kind) {
            case 0x27: p->nearKinds |= 1; break;
            case 7: p->nearKinds |= 2; break;
            case 0xba: p->nearKinds |= 4; break;
            }
        }
    }
}
