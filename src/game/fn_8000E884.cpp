#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct TypeId { U32 value, mask; };
extern "C" {
extern TypeId kClass_Avatar[], kClass_Simple[];
char* ts_PopInt(void*, void*);
void ts_PushFloat(void*, void*, float);
}
static inline bool IsType(char* o, TypeId* t) { return (F(unsigned, o, 0x0) & t->mask) == t->value; }

// Script: attachment point on object arg0 (a local offset chosen by object type/kind), stored in
// the caller's +0x584 record and returned in world space (x, y, z).
extern "C" void Bees__AdjustNavigateTarget(char* a, void* b) {
    char* o = ts_PopInt(a, b);
    char* self = F(char*, a, 0xc8);
    Vec3f v(0.0f, 0.0f, 0.0f);
    if (IsType(o, kClass_Avatar)) {
        v.Set(0.0f, 1.2f, 0.0f);
    } else if (IsType(o, kClass_Simple)) {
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
    ts_PushFloat(a, b, p.x);
    ts_PushFloat(a, b, p.y);
    ts_PushFloat(a, b, p.z);
}
