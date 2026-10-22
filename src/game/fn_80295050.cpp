#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern F32 lbl_80383CC4[];             // 0.0f
float fn_802955AC(char* o, int arg, F32* box, float v);   // slide a velocity component against the box; in a3=6
}

struct Box6 { Vec3f lo; Vec3f hi; };

static inline int Eq3(const Vec3f& a, const Vec3f& b) {
    if (a.x == b.x) {
        if (a.y == b.y) return a.z == b.z;
    }
    return 0;
}

// Per-frame bounds update of a moving object o: if its position (o->0x10) changed since the last
// frame build the new box (+-margin around it, y capped at +0xcc). For every face where the new box
// grew past the old one (+0xd0 lo / +0xdc hi) the contact handler gets a copy of the running box
// with the opposite lower/upper bound pushed to the old face and adjusts that velocity component
// (+0xe8); the running box face is then set back to the old one. With flag 0x800 the velocity is
// reset instead. The new box and position are stored.
extern "C" void fn_80295050(char* o, int arg) {
    Vec3f* pos = F(Vec3f*, o, 0x10);
    Vec3f* last = (Vec3f*)(o + 0x20);
    if (Eq3(*pos, *last)) return;
    Vec3f m3(F(float, o, 0xc8), F(float, o, 0xc8), F(float, o, 0xc8));
    unsigned fl = F(unsigned, o, 4) | 0x400;
    F(unsigned, o, 4) = fl;
    Box6 L;
    L.hi = *F(Vec3f*, o, 0x10) + m3;
    L.lo = *F(Vec3f*, o, 0x10) - m3;
    float r = F(float, o, 0xcc);
    if (r < L.hi.y) L.hi.y = r;
    if (r < L.lo.y) L.lo.y = r;
    Vec3f* v = (Vec3f*)(o + 0xe8);
    Vec3f* oldLo = (Vec3f*)(o + 0xd0);
    Vec3f* oldHi = (Vec3f*)(o + 0xdc);
    if (fl & 0x800) {
        fn_802955AC(o, arg, (F32*)&L, lbl_80383CC4[0]);
        F(unsigned, o, 4) = F(unsigned, o, 4) & ~0x800u;
        v->x = lbl_80383CC4[0];
        v->y = lbl_80383CC4[0];
        v->z = lbl_80383CC4[0];
    } else {
        Box6 W = L;
        Box6 t;
        if (L.hi.y > oldHi->y) {
            t = W;
            float c = oldHi->y;
            if (t.lo.y > c) c = t.lo.y;
            t.lo.y = c;
            v->y = fn_802955AC(o, arg, (F32*)&t, v->y);
            W.hi.y = oldHi->y;
        }
        if (L.lo.y < oldLo->y) {
            t = W;
            float c = oldLo->y;
            if (t.hi.y < c) c = t.hi.y;
            t.hi.y = c;
            v->y = fn_802955AC(o, arg, (F32*)&t, v->y);
            W.lo.y = oldLo->y;
        }
        if (L.hi.x > oldHi->x) {
            t = W;
            float c = oldHi->x;
            if (t.lo.x > c) c = t.lo.x;
            t.lo.x = c;
            v->x = fn_802955AC(o, arg, (F32*)&t, v->x);
            W.hi.x = oldHi->x;
        }
        if (L.lo.x < oldLo->x) {
            t = W;
            float c = oldLo->x;
            if (t.hi.x < c) c = t.hi.x;
            t.hi.x = c;
            v->x = fn_802955AC(o, arg, (F32*)&t, v->x);
            W.lo.x = oldLo->x;
        }
        if (L.hi.z > oldHi->z) {
            t = W;
            float c = oldHi->z;
            if (t.lo.z > c) c = t.lo.z;
            t.lo.z = c;
            v->z = fn_802955AC(o, arg, (F32*)&t, v->z);
            W.hi.z = oldHi->z;
        }
        if (L.lo.z < oldLo->z) {
            t = W;
            float c = oldLo->z;
            if (t.hi.z < c) c = t.hi.z;
            t.hi.z = c;
            v->z = fn_802955AC(o, arg, (F32*)&t, v->z);
            W.lo.z = oldLo->z;
        }
    }
    *oldLo = L.lo;
    *oldHi = L.hi;
    *last = *F(Vec3f*, o, 0x10);
}
