#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct TypeId { U32 value, mask; };
struct Actor {
    char pad[0x30];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void Remove(int);       // vtable +0x38
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void Reset(int);        // vtable +0x60
};
struct Quad { S32 a, b, c, d; };
extern "C" {
extern TypeId lbl_803C5D1C[], lbl_803C5D2C[], lbl_803C5D4C[], lbl_803C5D5C[];
extern const F32 lbl_8034BA7C[];     // 0.0
extern const F32 lbl_8034BA80[];     // 0.5
extern F32 lbl_80406F68;             // pi
extern char lbl_803E0370[];
extern char lbl_803D5340[];            // message dispatcher
extern const char lbl_8034BA74[];      // "main"
void fn_80294BF0(void*);
void fn_802F8504(void);
void fn_802F3C6C(void*);
void* fn_8029AC10(int);
void fn_8003AA34(void*, Quad*, int);
void fn_8023BD50(void*, int, int);
float fn_8018C24C(float, float);       // atan2f
void fn_80111894(void*, float, Vec3f*);
void fn_80205788(void*, void*);
void fn_8020D0D8(void*, Vec3f*);
void fn_8026F9B8(void*, int);
void fn_8026F9CC(void*, int);
void fn_8023B864(void*, int, int);
void* fn_8023B9D0(void*, int);
void* fn_8023B9F8(void*, const char*);
void fn_802AD8FC(void*);
void fn_802AD1B4(void*);
void fn_8026F95C(void*, int, int);
void fn_801CA81C(void*, int, void*, void*, void*);
void fn_802523D0(void*);
void fn_8020B34C(void*);
void fn_801E3D78(void*, int);
void fn_8023C384(void*, int);
void fn_80239CBC(void*);
}
static inline int IsA(void* o, const TypeId* t) { return (F(unsigned, o, 0x0) & t->mask) == t->value; }
static inline float Atan2(float y, float x) {
    float z = lbl_8034BA7C[0];
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * lbl_8034BA80[0];
        return -lbl_80406F68 * lbl_8034BA80[0];
    }
    return fn_8018C24C(y, x);
}
static inline void SetMode(char* o, int v) {
    if (!F(int, o, 0x24c)) {
        F(int, o, 0x250) = v;
        fn_8020B34C(o);
    }
}
struct Mtx44 {
    F32 m[4][4];
    Vec3f Fwd() const { return Vec3f(m[2][0], m[2][1], m[2][2]); }
    Vec3f Pos() const { return Vec3f(m[3][0], m[3][1], m[3][2]); }
};
static inline float Yaw(const Vec3f& v) { return Atan2(v.x, v.z); }
#define OBJ F(char*, p, 0x28)
#define MTX ((Mtx44*)(F(char*, OBJ, 0x80) + 0x10))

// Leave the current mode: per mode, release what it holds. Mode 2 (holding an actor) restores
// the actor (or drops it when flag 0x10 is set): place it at the stored or current transform,
// restart its animation and effects, and clear per-type state.
extern "C" void fn_80033C8C(char* p) {
    switch (F(int, p, 0x18)) {
    case 5:
        if (F(void*, p, 0x3c)) fn_80294BF0(F(void*, p, 0x3c));
        break;
    case 8:
        fn_802F8504();
        F(int, p, 0x40) = 0;
        F(int, p, 0x44) = 0;
        break;
    case 9:
        fn_802F3C6C(lbl_803E0370);
        break;
    case 13: {
        Quad q = F(Quad, p, 0x11c);
        fn_8003AA34(fn_8029AC10(0), &q, F(int, p, 0x12c));
        break;
    }
    case 2: {
        char* o = OBJ;
        if (!o) break;
        if (IsA(o, lbl_803C5D5C)) {
            F(int, F(char*, o, 0x410), 0x8) = 0;
            if (F(unsigned, p, 0x130) & 0x400000) fn_8023BD50(o, F(unsigned char, o, 0x6324), 0);
            if (F(unsigned, p, 0x130) & 0x800000) fn_8023BD50(o, F(unsigned char, o, 0x6325), 0);
            if (F(unsigned, p, 0x130) & 0x1000000) fn_8023BD50(o, F(unsigned char, o, 0x632a), 0);
        }
        unsigned fl = F(unsigned, p, 0x130);
        if (fl & 0x10) {
            Actor* a = F(Actor*, p, 0x28);
            if (a) a->Remove(3);
            F(Actor*, p, 0x28) = 0;
            break;
        }
        if (fl & 0xc0000000) {
            if (IsA(OBJ, lbl_803C5D5C)) {
                if (fl & 0x10000) {
                    fn_80111894(OBJ, F(float, p, 0xb0), &F(Vec3f, p, 0x90));
                } else {
                    Vec3f fwd = MTX->Fwd();
                    float yaw = Yaw(fwd);
                    Vec3f pos = MTX->Pos();
                    fn_80111894(OBJ, yaw, &pos);
                }
            } else if (fl & 0x10000) {
                F(Vec3f, OBJ, 0x34) = F(Vec3f, p, 0x90);
                fn_80205788(OBJ, p + 0xac);
            } else {
                Vec3f pos = MTX->Pos();
                F(Vec3f, OBJ, 0x34) = pos;
                char* m = (char*)MTX;
                F32* r = &F(float, OBJ, 0x40);
                r[0] = F(float, m, 0x0); r[1] = F(float, m, 0x4); r[2] = F(float, m, 0x8);
                r[3] = F(float, m, 0x10); r[4] = F(float, m, 0x14); r[5] = F(float, m, 0x18);
                r[6] = F(float, m, 0x20); r[7] = F(float, m, 0x24); r[8] = F(float, m, 0x28);
                fn_8020D0D8(OBJ + 0x40, &pos);
                fn_80205788(OBJ, &pos);
            }
        }
        F(Actor*, p, 0x28)->Reset(0);
        fn_8026F9B8(F(void*, OBJ, 0x80), 0);
        fn_8026F9CC(F(void*, OBJ, 0x80), 1);
        fn_8023B864(OBJ, -1, 0);
        if (F(int, F(char*, OBJ, 0x80), 0xc)) {
            fn_802AD8FC(fn_8023B9D0(OBJ, 0));
            if (IsA(OBJ, lbl_803C5D5C)) {
                void* s = fn_8023B9F8(OBJ, lbl_8034BA74);
                if (s) fn_802AD8FC(s);
            }
        }
        if ((F(unsigned, p, 0x130) & 0x4000) && F(int, F(char*, OBJ, 0x80), 0xc))
            fn_802AD1B4(fn_8023B9D0(OBJ, 0));
        fn_8026F95C(F(void*, OBJ, 0x80), 0, -1);
        fn_801CA81C(lbl_803D5340, 0x30095, 0, 0, OBJ);
        if (F(unsigned, p, 0x130) & 0x40) fn_802523D0(OBJ);
        char* q = OBJ;
        if (IsA(q, lbl_803C5D1C)) {
            F(int, q, 0x24c) = 0;
            SetMode(OBJ, (F(unsigned, p, 0x130) >> 7) & 1);
            if (IsA(OBJ, lbl_803C5D2C)) fn_801E3D78(OBJ, (F(unsigned, p, 0x130) >> 5) & 1);
            char* t = OBJ;
            if (IsA(t, lbl_803C5D4C)) {
                F(int, t, 0x500) = 0;
                F(unsigned, F(char*, t, 0x80), 0x104) &= ~0x10000000;
            }
        }
        fn_8023C384(OBJ, F(int, p, 0x118));
        if (F(void*, OBJ, 0xa0)) fn_80239CBC(F(void*, OBJ, 0xa0));
        break;
    }
    }
}
