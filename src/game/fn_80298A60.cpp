#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern F32 lbl_80406F8C;               // radians -> degrees
extern int lbl_80406028, lbl_8040602C;
extern char lbl_803D57AC[], lbl_803D6148[], lbl_803D5B54[];
int fn_802720D4(char*, char*, char*, int, int, int);
void fn_802B6C9C(char*);
void fn_8030C4FC(void (*)(void));
void fn_80298A5C(void);
void fn_802B139C(char*, char*);
void fn_801C98DC(Vec3f*, Vec3f*, Vec3f*);
void fn_8020C6D4(Vec3f*, char*, char*, char*);
void fn_8020E6CC(char*, char*);
void fn_802B7088(char*, int, int);
float fn_8018CF54(float);                // sqrtf
float fn_8018BDD4(float);                // acosf
float fn_8018D500(float);                // tanf
void fn_802C0368(int, int);
void fn_80275DE0(char*);
void fn_80275DD0(char*);
void fn_8029C0F8(char*, int);
void fn_802C03B8(void);
}

// Angle between two vectors (clamped acos of the normalised dot product).
static inline float Angle(const Vec3f& u, const Vec3f& w) {
    float dot = (u * w).Ref().Sum();
    float lu = u.Length();
    float lw = w.Length();
    float c = dot / (lu * lw);
    if (c < -1.0f) c = -1.0f;
    if (c > 1.0f) c = 1.0f;
    return fn_8018BDD4(c);
}

// Set up a view from the portal/mirror description a (planes and corner points, a->4 = clip rect
// source) for the camera/display b: derive the field of view and aspect from the angles between
// the corner rays, push them into b's projection (+0xc..) with the dirty flags, and render.
extern "C" void fn_80298A60(char* a, char* b) {
    char* proj = b + 0xc;
    if (fn_802720D4(b + 0x98, F(char*, a, 4) + 0x50, F(char*, a, 4) + 0x60, 0, 0, 0) == 0) return;
    Vec3f* pa = (Vec3f*)(a + 0x48);
    Vec3f* pb = (Vec3f*)(b + 0x2c4);
    if (!((*pa * *pb).Ref().Sum() + F(float, a, 0x54) > 0.0f)) return;
    if (lbl_80406028 == 0) {
        fn_802B6C9C(lbl_803D57AC + 0xc);
        lbl_80406028 = 1;
        fn_8030C4FC(fn_80298A5C);
    }
    fn_802B139C(lbl_803D57AC, b);
    fn_801C98DC(pa, pb, pb);
    if (lbl_8040602C == 0) lbl_8040602C = 1;
    fn_8020C6D4(pb, a + 0xc, lbl_803D6148, lbl_803D5B54);
    F(char*, b, 8) = lbl_803D5B54;
    fn_8020E6CC(lbl_803D5B54, b + 0x284);
    fn_802B7088(proj, F(int, a, 0x98), F(int, a, 0x9c));
    Vec3f u1, w1, u2, w2;
    u1 = F(Vec3f, a, 0x30) - *pb;
    w1 = F(Vec3f, a, 0x3c) - *pb;
    float ang1 = Angle(u1, w1);
    u2 = F(Vec3f, a, 0x18) - *pb;
    w2 = F(Vec3f, a, 0x24) - *pb;
    float ang2 = Angle(u2, w2);
    float fov = ang2 * lbl_80406F8C;
    if (F(float, proj, 8) != fov) {
        F(float, proj, 8) = fov;
        F(int, proj, 0x68) = 1;
        F(int, proj, 0x88) = 1;
    }
    float aspect = fn_8018D500(ang1 * 0.5f) / fn_8018D500(ang2 * 0.5f);
    if (F(float, proj, 0xc) != aspect) {
        F(float, proj, 0xc) = aspect;
        F(int, proj, 0x68) = 1;
        F(int, proj, 0x88) = 1;
    }
    fn_802C0368(F(unsigned short, a, 8), 0);
    fn_80275DE0(F(char*, a, 4));
    fn_8029C0F8(b, 1);
    fn_80275DD0(F(char*, a, 4));
    fn_802C03B8();
    fn_802B139C(b, lbl_803D57AC);
}
