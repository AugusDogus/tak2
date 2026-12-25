#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct TypeId { U32 value, mask; };
extern "C" {
extern TypeId lbl_803C5E7C[];
struct List;
extern GP(List) gActorMgr;              // object list (head at +0x2c)
extern float lbl_80406F68, lbl_80406F6C, lbl_80406F88;
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
float atan2f(float, float);
}
static inline Vec3f& Pos(char* o) { return F(Vec3f, o, 0x34); }
static inline Vec3f& Rot(char* o) { return F(Vec3f, o, 0x2a0); }
struct ListNode { GP(char) obj; char pad[0x10]; GP(ListNode) next; };
struct List {
    char pad[0x2c];
    GP(ListNode) first;
    ListNode* First() { return first; }
    ListNode* Next(ListNode* n) { if (n) return n->next; return first; }
};

static inline float Atan2(float y, float x) {
    float z = 0.0f;
    if (x == z) {
        if (y == z) return z;
        if (!(y <= z)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(y, x);
}
static inline float Norm(float a) {
    if (a > 1000.0f || !(a >= -1000.0f)) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}

static inline float Deg(float d) { return lbl_80406F88 * d; }

// Script: nearest object of type lbl_803C5E7C (with +0x72c set) within 30 units of the caller
// whose bearing is within 10 degrees of the caller's heading. Returns (found, x, y, z).
extern "C" void Squirrel__SpecialAcornSprayTarget(char* a, void* b) {
    char* self = F(char*, a, 0xc8);
    float best = 3.38999991291338e+38f;
    char* found = 0;
    ListNode* n = gActorMgr->First();
    while (n) {
        char* o = n->obj;
        n = gActorMgr->Next(n);
        if ((F(unsigned, o, 0x0) & lbl_803C5E7C[0].mask) != lbl_803C5E7C[0].value) continue;
        if (!F(int, o, 0x72c)) continue;
        Vec3f d = Pos(self) - Pos(o);
        float dist = (d * d).Ref().Sum();
        if (dist > 900.0f || dist > best) continue;
        float ang = Atan2(Pos(o).x - Pos(self).x, Pos(o).z - Pos(self).z);
        float diff = Norm(Rot(self).y - ang);
        if (!(fabsf(diff) >= Deg(10.0f))) {
            found = o;
            best = dist;
        }
    }
    if (found) {
        ts_PushInt(a, b, 1);
        Vec3f* p = &F(Vec3f, found, 0x34);
        ts_PushFloat(a, b, p->x);
        ts_PushFloat(a, b, p->y);
        ts_PushFloat(a, b, p->z);
    } else {
        ts_PushInt(a, b, 0);
        ts_PushFloat(a, b, 0.0f);
        ts_PushFloat(a, b, 0.0f);
        ts_PushFloat(a, b, 0.0f);
    }
}
