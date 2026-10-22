#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct TypeId { U32 value, mask; };
extern "C" {
extern char lbl_803D5340[];             // message dispatcher
extern GP(char) lbl_80405778;              // object list (head at +0x2c)
extern GP(char) lbl_80404F64;              // game globals (+0x3dc/+0x3e0 players, +0x3e4 count)
extern TypeId lbl_803C5D5C[], lbl_803C5E8C[], lbl_803C5E7C[], lbl_803C5D1C[];
extern F32 lbl_80406F68;              // pi
extern F32 lbl_80406F88;              // degrees -> radians
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
void fn_801CA81C(void*, int, void*, void*, void*);
int fn_8002F420(void*, void*);          // object matches the find request
float fn_8018C24C(float, float);        // atan2f
int fn_800F647C(void*, F32*, float, float);
}
struct FindMsg2 {
    Vec3f pos;
    F32 e, a, b2, d;
    S32 id;
    GP(char) found;
    F32 f, g;
};
struct ListNode { GP(char) obj; char pad[0x10]; GP(ListNode) next; };
static inline ListNode* Next(char* list, ListNode* n) { return n ? n->next : F(ListNode*, list, 0x2c); }
static inline bool IsType(char* o, TypeId* t) { return (F(unsigned, o, 0x0) & t->mask) == t->value; }
static inline char* Player(unsigned i) {
    char* g = lbl_80404F64;
    return i < F(unsigned, g, 0x3e4) ? ((GP(char)*)(g + 0x3dc))[i] : 0;
}
static inline float Atan2(float y, float x) {
    float z = 0.0f;
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(y, x);
}

// Script (x, y, z, a, b, c): find request 0x200dc (range 20) sent to the players, to every
// object of type lbl_803C5E8C, and tested against objects of types lbl_803C5E7C / lbl_803C5D1C
// (selected kinds, confirmed with message 0x20134). Returns (0, 0, 0, 0) if nothing was
// found, else (1, found position). A heading is computed and adjusted but not returned, as in
// the original.
extern "C" void fn_800162CC(char* a, void* b) {
    FindMsg2 m;
    Vec3f* pp = &m.pos;
    pp->x = fn_802AB6B8(a, b);
    Vec3f* pp2 = pp;
    pp->y = fn_802AB6B8(a, b);
    pp->z = fn_802AB6B8(a, b);
    m.a = fn_802AB6B8(a, b);
    m.b2 = fn_802AB6B8(a, b);
    m.d = fn_802AB6B8(a, b);
    m.found = 0;
    m.f = 0.0f;
    m.g = 20.0f;
    m.id = 0;
    m.e = 0.0f;
    for (ListNode* n = F(ListNode*, lbl_80405778, 0x2c); n; n = Next(lbl_80405778, n)) {
        char* o = n->obj;
        if (IsType(o, lbl_803C5D5C)) {
            if (F(int, F(char*, lbl_80404F64, 0x3a0), 0x10) > 1) {
                fn_801CA81C(lbl_803D5340, 0x200dc, &m, a, Player(0));
                fn_801CA81C(lbl_803D5340, 0x200dc, &m, a, Player(1));
            }
        } else if (IsType(o, lbl_803C5E8C)) {
            fn_801CA81C(lbl_803D5340, 0x200dc, &m, a, o);
        } else if (IsType(o, lbl_803C5E7C)) {
            if (F(int, o, 0x728) || F(int, o, 0x734)) {
                if (fn_8002F420(&m, o)) m.found = o;
            }
        } else if (IsType(o, lbl_803C5D1C)) {
            switch (F(int, o, 0x1fc)) {
            case 0x14: case 0x15: case 0x1a: case 0x1e: case 0x1f: case 0x28: case 0x29:
            case 0x38: case 0x3a: case 0x3f: case 0x40: case 0x43: case 0x52: case 0x53:
            case 0xc7: case 0xdc:
                if (fn_8002F420(&m, o)) {
                    int ok = 1;
                    fn_801CA81C(lbl_803D5340, 0x20134, &ok, a, o);
                    if (ok == 1) m.found = o;
                }
                break;
            }
        }
    }
    if (!m.found) {
        fn_802AB564(a, b, 0);
        fn_802AB5A4(a, b, 0.0f);
        fn_802AB5A4(a, b, 0.0f);
        fn_802AB5A4(a, b, 0.0f);
    } else {
        Vec3f d;
        d = F(Vec3f, m.found, 0x34) - *pp2;
        d.Normalize();
        float ang = Atan2(d.x, d.z);
        fn_800F647C(&m, &ang, F(float, m.found, 0x34), F(float, m.found, 0x3c));
        ang = ang * lbl_80406F88;
        fn_802AB564(a, b, 1);
        fn_802AB5A4(a, b, F(float, m.found, 0x34));
        fn_802AB5A4(a, b, F(float, m.found, 0x38));
        fn_802AB5A4(a, b, F(float, m.found, 0x3c));
    }
}
