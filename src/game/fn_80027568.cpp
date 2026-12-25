#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_802AB650=0x92500000,fn_801D5FBC=0x92510000 PPC_POKE=0x92500080=0x92520000,0x925200f0=0x92530000,0x92530008=0x3e01
// ppcdiff-run: PPC_RET=fn_802AB650=0x92500000,fn_801D5FBC=0x92510000 PPC_POKE=0x92500080=0x92520000,0x925200f0=0x92530000,0x92530008=0x3e02
// ppcdiff-run: PPC_RET=fn_802AB650=0x92500000,fn_801D5FBC=0x92510000 PPC_POKE=0x92500080=0x92520000,0x925200f0=0x92530000,0x92530008=0x3e04
// ppcdiff-run: PPC_RET=fn_802AB650=0x92500000,fn_801D5FBC=0x92510000 PPC_POKE=0x92500080=0x92520000,0x925200f0=0x92530000,0x92530008=0x3e08
// ppcdiff-run: PPC_RET=fn_802AB650=0x92500000,fn_801D5FBC=0x92510000 PPC_POKE=0x92500080=0x92520000,0x925200f0=0x92530000,0x92530008=0x0007
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern S32 lbl_80405F88;                // random seed
extern S32 lbl_80405BF8, lbl_80405C0C;
char* fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
char* fn_801D5FBC(void*, void*, int);
void* fn_801BB8D8(int);                 // new
float fn_801CDFCC(S32*, float, float);  // random float in [lo, hi]
Mtx33 fn_8020D210(Vec3f* dir, int, int, int);    // look-along matrix
char* fn_80099AD4(void*, int, Vec3f, int);       // spawn debris object
void fn_8009C0C4(char*);
}
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
struct Debris { char p0[0x64]; Vec3f vel; void SetVel(const Vec3f& v) { vel = v; } };
struct G { U32 v; G() : v(0) {} G(const G& o) : v(o.v) {} G operator|(unsigned x) const { G r; r.v = v | x; return r; } };

// Script (target, object, x, y, z): spawn three debris pieces at (x, y, z) flying away from the
// target in the object's frame, with a random spread that depends on the target's model kind.
extern "C" void fn_80027568(char* a, void* b) {
    char* t = (char*)fn_802AB650(a, b);
    char* o = fn_801D5FBC(a, b, 0);
    PORT_TEMP0(Vec3f, d);   // passed by address to fn_8020D210 (assigned inside the argument)
    Vec3f p;
    p.x = fn_802AB6B8(a, b);
    p.y = fn_802AB6B8(a, b);
    p.z = fn_802AB6B8(a, b);
    Mtx33 M = fn_8020D210(&(d = F(Vec3f, o, 0x34) - F(Vec3f, t, 0x34)), 2, 1, 1);
    for (int i = 0; i < 3; i++) {
        Vec3f v;
        v.x = 0.0f; v.y = 0.0f; v.z = 0.0f;
        switch (F(short, F(char*, F(char*, t, 0x80), 0xf0), 0xa)) {
        case 0x3e01:
            v.x = fn_801CDFCC(&lbl_80405F88, 2.5f, 1.5f);
            v.z = fn_801CDFCC(&lbl_80405F88, 1.5f, 0.5f);
            SetY(v, 4.0f);
            break;
        case 0x3e02:
            v.x = fn_801CDFCC(&lbl_80405F88, -2.5f, -1.5f);
            v.z = fn_801CDFCC(&lbl_80405F88, 1.5f, 0.5f);
            SetY(v, 4.0f);
            break;
        case 0x3e04:
            v.x = fn_801CDFCC(&lbl_80405F88, -0.75f, 0.75f);
            v.z = fn_801CDFCC(&lbl_80405F88, 3.5f, 2.0f);
            SetY(v, 7.0f);
            break;
        default:
            v.x = fn_801CDFCC(&lbl_80405F88, -0.75f, 0.75f);
            v.z = fn_801CDFCC(&lbl_80405F88, -2.5f, -1.5f);
            SetY(v, 3.0f);
            break;
        }
        v = v * M;
        char* n = fn_80099AD4(fn_801BB8D8(0x648), 0x13, p, F(int, o, 0x408));
        ((Debris*)n)->SetVel(v);
        F(G, n, 0x1c) = F(G, n, 0x1c) | lbl_80405BF8 | lbl_80405C0C;
        F(float, n, 0x5d0) = 1.0f;
        fn_801CDFCC(&lbl_80405F88, 3.0f, 4.0f);
        fn_8009C0C4(n);
    }
}
