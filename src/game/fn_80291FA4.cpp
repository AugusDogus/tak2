#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=1
// ppcdiff-run: PPC_ARGS=a3=0
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const float lbl_80383BB0[], lbl_80383BB4[], lbl_80383BC0[];
Vec3f* fn_802926DC(void*);
void fn_80291E4C(Vec3f*, Vec3f*);
float fn_8018CF54(float);
void fn_8028D870(void*, int, Vec3f*, Vec3f*, F32*, void*, void*, int,
                 float, float, float, float, int, int, int, int);
}
static inline int Tiny(float x, float one)
{
    union { float f; int i; } u, k;
    u.f = x;
    k.f = one;
    unsigned e = ((unsigned)u.i >> 23) & 0xff;
    if (e != 0)
        return !((unsigned)(e + 0x7f) > (((unsigned)k.i >> 23) & 0xff));
    return 1;
}
static inline float Len2(const Vec3f& w)
{
    Vec3f sq(w.x * w.x, w.y * w.y, w.z * w.z);
    return sq.x + sq.y + sq.z;
}
extern "C" void fn_80291FA4(char* o, unsigned idx, Vec3f* pos, Vec3f* arg6)
{
    char* tbl = F(char*, o, 0xc);
    if ((int)idx >= (int)F(unsigned short, tbl, 0x152))
        return;
    int off = idx * 4;
    if (!(F(unsigned char, F(char*, o, 0xc) + off, 0x158) & 1))
        return;
    if (!pos) {
        if (F(float, o, 0x84) == lbl_80383BB0[0])
            pos = (Vec3f*)(o + 0x10);
        else
            pos = fn_802926DC(o);
    }
    Vec3f dir;
    Vec3f* q = 0;
    float speed;
    F32* r = 0;
    int c = 0;
    unsigned kind = F(unsigned char, F(char*, o, 0xc) + off, 0x158) & 0xc0;
    if (kind == 0x40 || kind == 0xc0) {
        dir = F(Vec3f, o, 0x1c);
        q = &dir;
        float len = fn_8018CF54(Len2(dir));
        if (!Tiny(len, lbl_80383BB4[0])) {
            float inv = lbl_80383BB4[0] / len;
            Vec3f n(dir.x * inv, dir.y * inv, dir.z * inv);
            dir = n;
        }
        Vec3f ov = F(Vec3f, o, 0x1c);
        r = &speed;
        float len2 = fn_8018CF54(Len2(ov));
        speed = len2;
        float s = (float)F(unsigned char, F(char*, o, 0xc) + off, 0x159) * lbl_80383BC0[0];
        if (kind == 0x40) {
            if (arg6)
                fn_80291E4C(q, arg6);
            else {
                Vec3f n(-dir.x, -dir.y, -dir.z);
                dir = n;
            }
            speed = speed * s;
        } else
            speed = len2 * s;
    } else if (kind == 0x80)
        c = 0x10000;
    fn_8028D870(F(void*, o, 8), F(unsigned short, F(char*, o, 0xc) + off, 0x156), pos, q, r, 0, 0, c,
                lbl_80383BB0[0], F(float, o, 0x54), F(float, o, 0x58), F(float, o, 0x5c), -1, 0, 0, 0);
}
