#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern const F32 lbl_8034BB10[];
int fn_8003A998(char*);
int fn_80038374(char*, int, int, int); // read next token of the given kind
char* AnimationTable__GetById(void*, int);         // name of entry i
int strlen(const char*);          // strlen
int strncasecmp(const char*, const char*, int);   // strncmp
void fn_802A6700(void*, int, int, int, int);
int fn_8003A0A0(char*);
int fn_8003A27C(char*);
int fn_8003A328(char*);
int fn_8003A534(char*, int);
void fn_80038370(char*);
int fn_80038530(char*);
void fn_80039688(char*, float);
void fn_800399C8(char*);
}
struct Mtx44 {
    F32 m[16];
};
struct Sphere {
    S32 pad;
    Vec3f c;
};
struct Bounder {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Update(char* owner);   // vtable +0x20
};
static inline void Copy(Mtx44* d, const Mtx44* s) {
    d->m[0] = s->m[0];
    d->m[1] = s->m[1];
    d->m[2] = s->m[2];
    d->m[3] = s->m[3];
    d->m[4] = s->m[4];
    d->m[5] = s->m[5];
    d->m[6] = s->m[6];
    d->m[7] = s->m[7];
    d->m[8] = s->m[8];
    d->m[9] = s->m[9];
    d->m[10] = s->m[10];
    d->m[11] = s->m[11];
    d->m[12] = s->m[12];
    d->m[13] = s->m[13];
    d->m[14] = s->m[14];
    d->m[15] = s->m[15];
}
static inline Vec3f Xform(const Vec3f& v, const F32* m) {
    return Vec3f(v.x * m[0] + v.y * m[4] + v.z * m[8] + m[12],
                 v.x * m[1] + v.y * m[5] + v.z * m[9] + m[13],
                 v.x * m[2] + v.y * m[6] + v.z * m[10] + m[14]);
}
static inline Vec3f Sub(const Vec3f& v, float r) { return Vec3f(v.x - r, v.y - r, v.z - r); }
static inline Vec3f Add(const Vec3f& v, float r) { return Vec3f(v.x + r, v.y + r, v.z + r); }

static inline void Bounds(char* o) {
    if (F(unsigned char, o, 0x1) & 0x20) {
        F(Bounder*, o, 0x78)->Update(o);
    } else {
        Sphere* s;
        float k = lbl_8034BB10[0];
        if (!(F(unsigned short, o, 0x2) & 4)) {
            s = F(Sphere*, o, 0x78);
        } else {
            char* l = F(char*, o, 0x78);
            if (!(k >= F(float, l, 0x8))) s = F(Sphere*, l, 0x0);
            else if (!(k >= F(float, l, 0xc))) s = F(Sphere*, l, 0x4);
            else s = F(Sphere*, l, 0x8);
        }
        if (s) {
            F(Vec3f, o, 0x50) = Xform(s->c, &F(float, o, 0x10));
            F(Vec3f, o, 0x60) = Sub(F(Vec3f, o, 0x50), F(float, o, 0x5c));
            F(Vec3f, o, 0x6c) = Add(F(Vec3f, o, 0x50), F(float, o, 0x5c));
        }
    }
}

// Command type 3 per-frame update: run the script commands that are due (animation by name,
// sub-commands), then copy the transform to the object and refresh its bounding sphere/box.
extern "C" int fn_800368D8(char* p, float t) {
    while (F(float, p, 0x114) <= t) {
        if (!fn_8003A998(p)) return 0;
        switch (F(int, p, 0x20c)) {
        case 3: {
            if (!fn_80038374(p, 0x11, -1, -1)) return 0;
            int found = 0;
            int i = 0;
            char* name = p + 0x1a8;
            for (; i < *F(U16*, F(char*, p, 0x2c), 0x168); i++) {
                char* n = AnimationTable__GetById(F(void*, F(char*, p, 0x2c), 0x168), i);
                if (!strncasecmp(name, n, strlen(name))) {
                    found = 1;
                    break;
                }
            }
            if (!found) return 0;
            if (!fn_80038374(p, 0x1e, -1, -1)) return 0;
            fn_802A6700(F(char*, p, 0x2c), i, 0, F(int, p, 0x1a0) ? 0x40 : 0, -1);
            break;
        }
        case 5:
            if (!fn_8003A0A0(p)) return 0;
            break;
        case 6:
            if (!fn_8003A27C(p)) return 0;
            break;
        case 8:
            if (!fn_8003A328(p)) return 0;
            break;
        case 10:
            fn_8003A534(p, 0);
            break;
        case 11:
            fn_8003A534(p, 1);
            break;
        default:
            fn_80038370(p);
            return 0;
        }
        if (!fn_80038530(p)) return 0;
    }
    fn_80039688(p, t);
    fn_800399C8(p);
    Copy(&F(Mtx44, F(char*, p, 0x2c), 0x10), &F(Mtx44, p, 0xd4));
    Bounds(F(char*, p, 0x2c));
    return 1;
}
