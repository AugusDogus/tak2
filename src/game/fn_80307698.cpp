#include "port/types.h"
struct Vec2f { F32 x, y; Vec2f() {} Vec2f(float ax, float ay) { x = ax; y = ay; } void Set(float ax, float ay) { x = ax; y = ay; } };
struct Vec3f { F32 x, y, z; void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; } };
// ppcdiff-run: PPC_ARGS=a1=1,a2=0xffff
#ifdef TAK2_HOST
#include <string.h>
#include <new>
#else
extern "C" void* memset(void*, int, unsigned);
inline void* operator new(unsigned, void* p) { return p; }
#endif
struct A; struct B; struct C; struct D;
extern "C" {
extern A lbl_803E02F4;
extern B lbl_803E0300;
extern Vec2f lbl_803E0330[4];         // unit-square texture coordinates
extern Vec2f lbl_803E0350[4];
extern C lbl_803E0370;
extern D lbl_803E03C4;
extern D lbl_803E3BFC;
extern Vec3f lbl_803E7434;            // gravity
extern Vec3f lbl_803E7440;            // down
extern GP(void) lbl_804060D8;
A* fn_802E7664(A*);
B* fn_802E7918(B*);
C* fn_802F39B4(C*);
D* fn_802F3DB4(D*);
void* fn_802F55C8(void*);
void fn_802EA61C(char*, int);
void fn_802F39E4(C*, int);
void fn_802E7980(B*, int);
void fn_80307564(A*, int);
}
struct Sub { char pad[0xc]; char member[1]; ~Sub() { fn_802EA61C(member, 2); } };
struct Item { char pad[0x30]; GP(Sub) sub; ~Item() { if (sub) delete sub; } };
struct Ring {
    GP(GP(Item)) data;
    S32 count;
    S32 cap;
    S32 grow;
    S32 clear;
    S32 f14;
#ifdef TAK2_HOST
    void* operator new(size_t n) { return port_alloc(n, 0); }
#endif
    Ring(int c, int g)
    {
        data = PORT_NEW_ARR(GP(Item), c);
        count = 0;
        cap = c;
        grow = g;
        clear = 0;
        f14 = 0;
    }
    ~Ring() { if (data) PORT_DELETE(data); }
    GP(Item)& operator[](int k) { return data[k]; }
    int Wrap(int k) const { int c = count; while (k < 0) k += c; while (k >= c) k -= c; return k; }
    GP(Item)& At(int k) { k = Wrap(k); return (*this)[k]; }
    void Clear()
    {
        if (clear && data) memset(data, 0, cap * 4);
        count = 0;
    }
};
struct RingRef {
    GP(Ring) r;
    S32 owns;
    RingRef(int c, int o) { r = new Ring(c, c); owns = o; }
    ~RingRef()
    {
        if (owns) {
            unsigned n = r->count;
            for (unsigned i = 0; i < n; i++) {
                Item* x = r->At(i);
                if (x) delete x;
            }
        }
        r->Clear();
        if (r) delete r;
    }
};
typedef RingRef Row[2];
extern "C" RingRef lbl_803E748C[2][2];
// Static initialisation (init != 0) / destruction (init == 0) of this TU's globals, priority 0xffff.
extern "C" void fn_80307698(int init, int prio)
{
    if (prio != 0xffff) return;
    if (init) {
        fn_802E7664(&lbl_803E02F4);
        fn_802E7918(&lbl_803E0300);
        Vec2f* v = lbl_803E0330;
        v->Set(0.0f, 0.0f);
        v++;
        v->Set(1.0f, 0.0f);
        v++;
        v->Set(1.0f, 1.0f);
        v++;
        v->Set(0.0f, 1.0f);
        Vec2f* w = lbl_803E0350;
        w->Set(0.0f, 0.0f);
        w++;
        w->Set(1.0f, 0.0f);
        w++;
        w->Set(1.0f, 1.0f);
        w++;
        w->Set(0.0f, 1.0f);
        fn_802F39B4(&lbl_803E0370);
        fn_802F3DB4(&lbl_803E03C4);
        fn_802F3DB4(&lbl_803E3BFC);
        lbl_803E7434.Set(0.0f, -9.8f, 0.0f);
        lbl_803E7440.Set(0.0f, -1.0f, 0.0f);
        lbl_804060D8 = fn_802F55C8(operator new(0x24));
        Row* row = lbl_803E748C;
        int i = 1;
        do {
            int ni = i - 1;
            int j = 1;
            Row* next = row + 1;
            RingRef* q = *row;
            do {
                new (q) RingRef(8, 1);
                q++;
            } while (--j != -1);
            i = ni;
            row = next;
        } while (i != -1);
    } else {
        if (lbl_803E748C != 0) {
            RingRef* p = &lbl_803E748C[0][0] + 4;
            while (p != &lbl_803E748C[0][0]) (--p)->~RingRef();
        }
        fn_802F39E4(&lbl_803E0370, 2);
        fn_802E7980(&lbl_803E0300, 2);
        fn_80307564(&lbl_803E02F4, 2);
    }
}
