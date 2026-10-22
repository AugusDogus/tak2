#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct TypeId { U32 value, mask; };
extern "C" {
extern TypeId lbl_803C5D5C[], lbl_803C5D1C[];
char* fn_802AB650(void*, void*);
void fn_802AB5A4(void*, void*, float);
}
static inline bool IsType(char* o, TypeId* t) { return (F(unsigned, o, 0x0) & t->mask) == t->value; }

// Script: attachment point on object arg0 (a local offset chosen by object type/kind), stored in
// the caller's +0x584 record and returned in world space (x, y, z).
extern "C" void fn_8000E884(char* a, void* b) {
    char* o = fn_802AB650(a, b);
    char* self = F(char*, a, 0xc8);
    Vec3f v(0.0f, 0.0f, 0.0f);
    if (IsType(o, lbl_803C5D5C)) {
        v.Set(0.0f, 1.2f, 0.0f);
    } else if (IsType(o, lbl_803C5D1C)) {
        switch (F(int, o, 0x1fc)) {
        case 0x1e: v.Set(0.0f, 2.0f, 1.0f); break;
        case 0x1f: v.Set(0.0f, 1.5f, 0.0f); break;
        case 0x1a: v.Set(0.0f, 1.0f, 0.0f); break;
        case 0x14: v.Set(0.0f, 1.5f, 1.0f); break;
        case 0x15: v.Set(0.0f, 1.0f, 0.0f); break;
        case 0x29: v.Set(0.0f, 0.5f, 0.0f); break;
        case 0x28: v.Set(0.0f, 0.5f, 1.0f); break;
        case 0x2a: v.Set(-0.4f, 0.75f, -0.4f); break;
        case 0x2b: v.Set(-0.4f, 2.0f, -0.4f); break;
        case 0x2c: v.Set(-0.4f, 1.3f, -0.4f); break;
        case 0x2d: v.Set(-0.4f, 2.0f, -0.4f); break;
        case 0x2e: v.Set(-0.4f, 1.6f, -0.4f); break;
        case 0x2f: v.Set(-0.4f, 0.75f, -0.4f); break;
        case 0x30: v.Set(-0.4f, 0.2f, -0.4f); break;
        case 0x31: v.Set(-0.4f, 0.8f, -0.4f); break;
        case 0x32: v.Set(-0.4f, 0.8f, -0.4f); break;
        case 0x33: v.Set(-0.4f, 1.6f, -0.4f); break;
        case 0x34: v.Set(-0.4f, 1.6f, -0.4f); break;
        }
    }
    F(Vec3f, F(char*, self, 0x584), 0x28) = v;
    Vec3f p = F(Vec3f, o, 0x34) + v * F(Mtx33, o, 0x40);
    fn_802AB5A4(a, b, p.x);
    fn_802AB5A4(a, b, p.y);
    fn_802AB5A4(a, b, p.z);
}
