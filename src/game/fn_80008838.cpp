#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern float lbl_80406F68, lbl_80406F6C;
char* ts_PopInt(void*, void*);
void ts_PushFloat(void*, void*, float);
int fn_8026BB24(void*);        // path is closed
float CPath_GetLength(void*);      // path length
float atan2f(float, float);
}
// Path object: vptr at +0x14.
struct Path {
    char pad[0x14];
    virtual void p0();
    virtual Vec3f Point(float t);        // +0x10
    virtual Vec3f Tangent(float t);      // +0x18
    virtual float Nearest(Vec3f* p);     // +0x20
};
// Path follower sub-object at actor+0x40c (vptr at +0xa0).
struct Follower {
    char pad[0xa0];
    virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3(); virtual void p4();
    virtual void p5(); virtual void p6(); virtual void p7(); virtual void p8(); virtual void p9(); virtual void p10();
    virtual void p11();
    virtual void SetParam(float t);      // +0x68
};

static inline float Atan2(float y, float x) {
    float z = 0.0f;
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(y, x);
}

// Script: snap actor to its path and return the heading to travel (arg0 = object to head
// towards, or none). Sets the type's reverse flag in +0x80->+0x104 when moving backwards.
extern "C" void Animal__StartRunFromScaryActor(char* a, void* b) {
    char* self = F(char*, a, 0xc8);
    char* tgt = ts_PopInt(a, b);
    Vec3f aim;
    if (tgt) {
        aim = F(Vec3f, tgt, 0x34);
    } else {
        const Mtx33& r = F(Mtx33, self, 0x40);
        aim = F(Vec3f, self, 0x34) - Vec3f(r.m[6], r.m[7], r.m[8]);
    }
    Follower* f = &F(Follower, self, 0x40c);
    Path* path = F(Path*, f, 0x4);
    if (!path) {
        ts_PushFloat(a, b, F(float, self, 0x2a4));
        return;
    }
    Vec3f& pos = F(Vec3f, self, 0x34);
    unsigned flag = 0;
    float t;
    {
        Vec3f q = pos;
        t = path->Nearest(&q);
    }
    F(Follower, self, 0x40c).SetParam(t);
    {
        Vec3f q = path->Point(t);
        pos = q;
    }
    Vec3f p = path->Tangent(t);
    switch (F(int, self, 0x1fc)) {
    case 0x15: flag = 8; break;
    case 0x14: case 0x29: flag = 0x20; break;
    case 0x28: flag = 0x10; break;
    }
    int has = tgt != 0;
#define FLAGS F(unsigned, F(char*, self, 0x80), 0x104)
    if (has && !fn_8026BB24(path) &&
        (t < 5.0f || !(t <= CPath_GetLength(path) - 5.0f))) {
        // near an end of an open path: head for the farther end
        if (!(t >= CPath_GetLength(path) - t)) FLAGS &= ~flag;
        else FLAGS |= flag;
    } else if (!fn_8026BB24(path) && !(t >= 0.5f)) {
        FLAGS &= ~flag;
    } else if (!fn_8026BB24(path) && t > CPath_GetLength(path) - 0.5f) {
        FLAGS |= flag;
    } else {
        Vec3f d = F(Vec3f, self, 0x34) - aim;
        if (!((p * d).Ref().Sum() < 0.0f)) FLAGS &= ~flag;
        else FLAGS |= flag;
    }
#undef FLAGS
    float h = Atan2(p.x, p.z);
    if (F(unsigned, F(char*, self, 0x80), 0x104) & flag) {
        h += lbl_80406F68;
        if (h > 1e+03f || !(h >= (-1e+03f))) h = 0.0f;
        float pi = lbl_80406F68;
        while (h < -pi) h += lbl_80406F6C;
        while (h > pi) h -= lbl_80406F6C;
    }
    ts_PushFloat(a, b, h);
}
