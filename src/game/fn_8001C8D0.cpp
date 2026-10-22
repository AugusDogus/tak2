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
extern char* lbl_80405750;
extern char lbl_803D5340[];   // message dispatcher
struct TypeId { U32 value, mask; };
extern TypeId lbl_803C5D4C[];
void fn_801CA81C(void*, int, int, void*, void*);
}

extern "C" void fn_802378E0(float* rect, void* poly);

// 2D (XZ) region: rectangle, origin + size, or a polygon converted by fn_802378E0.
struct Region2 {
    S32 type;
    F32 x0, z0, x1, z1;
    Vec3f o;
    Vec3f size;
    char poly[0x3c];

    Region2(const Vec3f& lo, const Vec3f& hi) {
        type = 0;
        x0 = lo.x;
        z0 = lo.z;
        x1 = hi.x;
        z1 = hi.z;
        // Update(), written out: g++ 2.95 will not inline it here and the game has no
        // out-of-line copy
        switch (type) {
        case 1: {
            const Vec3f& p = o;
            const Vec3f& s = size;
            if (s.x >= 0.0f) { x0 = p.x; x1 = p.x + s.x; }
            else { x1 = p.x; x0 = p.x + s.x; }
            if (s.z >= 0.0f) { z0 = p.z; z1 = p.z + s.z; }
            else { z0 = p.z + s.z; z1 = p.z; }
            break;
        }
        case 2:
            fn_802378E0(&x0, poly);
            break;
        }
    }
    void Update() {
        switch (type) {
        case 1: {
            const Vec3f& p = o;
            const Vec3f& s = size;
            if (s.x >= 0.0f) { x0 = p.x; x1 = p.x + s.x; }
            else { x1 = p.x; x0 = p.x + s.x; }
            if (s.z >= 0.0f) { z0 = p.z; z1 = p.z + s.z; }
            else { z0 = p.z + s.z; z1 = p.z; }
            break;
        }
        case 2:
            fn_802378E0(&x0, poly);
            break;
        }
    }
};


struct QNode;
struct Box { F32 x0, z0, x1, z1; };   // the region's float box: the query functions take &r.x0, not the Region2
extern "C" void fn_8002E788(QNode*, Array<GP(char)>*, Box*);

struct QItem {
    char pad[0x14];
    GP(char) obj;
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
    Array<GP(char)> results;

    bool Overlaps(const Box* r) const {
        return x1 >= r->x0 && x0 <= r->x1 && z0 <= r->z1 && z1 >= r->z0;
    }
    void Query(Array<GP(char)>* out, Box* r) {
        if (Overlaps(r)) {
            for (QItem* it = items; it; it = it->next) out->Add(it->obj);
            if (kids[0]) fn_8002E788(kids[0], out, r);
            if (kids[1]) fn_8002E788(kids[1], out, r);
            if (kids[2]) fn_8002E788(kids[2], out, r);
            if (kids[3]) fn_8002E788(kids[3], out, r);
        }
    }
};

struct ObjList {
    GP(char)* data;   // host-side view of the guest array (returned by value)
    S32 count;
};

struct QTree {
    GP(QNode) root;
    ObjList Find(Region2* r) {
        QNode* n = root;
        Array<GP(char)>* out = &n->results;
        out->Clear();
        n->Query(out, (Box*)&r->x0);
        ObjList l;
        l.count = out->count;
        l.data = l.count ? out->data : 0;
        return l;
    }
};

static inline Vec3f Fwd(char* o) {
    float* m = &F(float, o, 0x40);
    return Vec3f(m[6], m[7], m[8]);
}

// Script: send message 0x2007f to each object of type lbl_803C5D4C (state 0x27) within
// half a unit of the caller and roughly in front of it (cos < 30 degrees).
extern "C" void fn_8001C8D0(char* a) {
    char* self = F(char*, a, 0xc8);
    Vec3f p = F(Vec3f, self, 0x34);
    Vec3f fwd = Fwd(self);
    Vec3f lo = F(Vec3f, self, 0x34);
    Vec3f hi = F(Vec3f, self, 0x34);
    lo = Vec3f(lo.x - 0.5f, lo.y - 0.5f, lo.z - 0.5f);
    hi = Vec3f(hi.x + 0.5f, hi.y + 0.5f, hi.z + 0.5f);
    Region2 r(lo, hi);
    ObjList l = ((QTree*)(lbl_80405750 + 0x10e4))->Find(&r);
    for (int i = 0; i < l.count; i++) {
        char* o = l.data[i];
        if ((F(unsigned, o, 0) & lbl_803C5D4C[0].mask) == lbl_803C5D4C[0].value && F(int, o, 0x1fc) == 0x27) {
            Vec3f v = F(Vec3f, o, 0x34);
            Vec3f d = v - p;
            d.Normalize();
            fwd.Normalize();
            if ((d * fwd).Ref().Sum() > 0.866f)
                fn_801CA81C(lbl_803D5340, 0x2007f, 0, self, o);
        }
    }
}
