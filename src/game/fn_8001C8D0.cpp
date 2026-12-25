// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
#include "port/types.h"
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x921010e4=0x92110000,0x92110000=0xcf000000,0x92110004=0xcf000000,0x92110008=0x4f000000,0x9211000c=0x4f000000,0x92110010=0x92120000,0x92120014=0x92130000,0x9212001c=0,0x92110020=0,0x92110024=0,0x92110028=0,0x9211002c=0,0x9211005c=0x92140000,0x92110060=0,0x92110064=0x10,0x92110068=4,0x9211006c=0,0x803C5D4C=0,0x803C5D50=0,0x921301fc=0x27,a1+0xc8=0x92500000
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x921010e4=0x92110000,0x92110000=0xcf000000,0x92110004=0xcf000000,0x92110008=0x4f000000,0x9211000c=0x4f000000,0x92110010=0x92120000,0x92120014=0x92130000,0x9212001c=0,0x92110020=0,0x92110024=0,0x92110028=0,0x9211002c=0,0x9211005c=0x92140000,0x92110060=0,0x92110064=0x10,0x92110068=4,0x9211006c=0,0x803C5D4C=0,0x803C5D50=0,0x921301fc=0x27,a1+0xc8=0x92500000 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x921010e4=0x92110000,0x92110000=0xcf000000,0x92110004=0xcf000000,0x92110008=0x4f000000,0x9211000c=0x4f000000,0x92110010=0x92120000,0x92120014=0x92130000,0x9212001c=0,0x92110020=0,0x92110024=0,0x92110028=0,0x9211002c=0,0x9211005c=0x92140000,0x92110060=0,0x92110064=0x10,0x92110068=4,0x9211006c=0,0x803C5D4C=0,0x803C5D50=0,0x921301fc=0x27,a1+0xc8=0x92500000 PPC_SEEDSTUB=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
#include "game/array.h"
extern "C" {
extern GP(char) lbl_80405750;
extern char lbl_803D5340[];   // message dispatcher
struct TypeId { U32 value, mask; };
extern TypeId lbl_803C5D4C[];
void fn_801CA81C(void*, int, int, void*, void*);
}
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
struct Shape;
struct QNode;
extern "C" void fn_8002E788(QNode*, Array<GP(Shape)>*, QBox*);
struct QItem {
    char pad[0x14];
    GP(Shape) obj;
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
    Array<GP(Shape)> results;

    bool Overlaps(const QBox* r) const {
        return x1 >= r->x0 && x0 <= r->x1 && z0 <= r->z1 && z1 >= r->z0;
    }
    void Query(Array<GP(Shape)>* out, QBox* r) {
        if (Overlaps(r)) {
            for (QItem* it = items; it; it = it->next) out->Add(it->obj);
            if (kids[0]) fn_8002E788(kids[0], out, r);
            if (kids[1]) fn_8002E788(kids[1], out, r);
            if (kids[2]) fn_8002E788(kids[2], out, r);
            if (kids[3]) fn_8002E788(kids[3], out, r);
        }
    }
};
static inline S32 Count(const Array<GP(Shape)>& a) { return a.count; }
static inline GP(Shape)& At(const Array<GP(Shape)>& a, int i) { return a.data[i]; }
struct QTree {
    GP(QNode) root;
    // &At(.., 0): the inline element access is needed for the retail order of the null case
    void Find(GP(GP(Shape))& list, QBox* r, S32& n) {
        QNode* q = root;
        q->results.Clear();
        q->Query(&q->results, r);
        n = Count(q->results);
        list = n ? &At(q->results, 0) : 0;
    }
    S32 Get(GP(GP(Shape))& list, Region2& r, F32* pts) { S32 n; Find(list, &r.Updated(pts)->box, n); return n; }
};

static inline bool IsType(char* o, TypeId* t) { return (F(unsigned, o, 0x0) & t->mask) == t->value; }
static inline Shape* Rd(GP(Shape)* p) { return *p; }
static inline Vec3f operator-(const Vec3f& v, float s) { return Vec3f(v.x - s, v.y - s, v.z - s); }
static inline Vec3f operator+(const Vec3f& v, float s) { return Vec3f(v.x + s, v.y + s, v.z + s); }
static inline Vec3f operator-=(Vec3f& v, float s) { v = v - s; return v; }
static inline Vec3f operator+=(Vec3f& v, float s) { v = v + s; return v; }
struct Rot {                             // object +0x40 rotation matrix
    F32 m[9];
    Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); }
};

// Script: send message 0x2007f to each object of type lbl_803C5D4C (state 0x27) within
// half a unit of the caller and roughly in front of it (cos < 30 degrees).
extern "C" void fn_8001C8D0(char* a) {
    char* self = F(char*, a, 0xc8);
    Vec3f p = F(Vec3f, self, 0x34);
    Vec3f fwd, lo, hi;
    fwd = F(Rot, self, 0x40).Fwd();
    lo = F(Vec3f, self, 0x34);
    hi = F(Vec3f, self, 0x34);
    lo -= 0.5f;
    hi += 0.5f;
    Region2 r;
    r.type = 0;
    QBox& box = r.box;
    box.Set(lo.x, lo.z, hi.x, hi.z);
    F32* pts = r.poly;
    GP(GP(Shape)) list;
    int n = ((QTree*)(lbl_80405750 + 0x10e4))->Get(list, r, pts);
    for (int i = 0; i < n; i++) {
        char* o = (char*)Rd(&list[i]);
        if (IsType(o, lbl_803C5D4C) && F(int, o, 0x1fc) == 0x27) {
            Vec3f v = F(Vec3f, o, 0x34);
            Vec3f d;
            Vec3f t = v - p;
            d = t;
            d.Normalize();
            fwd.Normalize();
            if ((d * fwd).Ref().Sum() > 0.866f)
                fn_801CA81C(lbl_803D5340, 0x2007f, 0, self, o);
        }
    }
}
