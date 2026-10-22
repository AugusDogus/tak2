#include "port/types.h"
// ppcdiff-run: PPC_POKE=a1+0x10=0x91400000,a1+0x14=0x91410000,0x91400018=3,0x91410018=2,0x9140001c=0x91420000,0x91400058=0x91430000
// ppcdiff: vfill=3
// ppcdiff-plain: off raw-bit inputs give random point counts (step limit) and ~1e16 floats whose byte-wise stores differ by an ulp (fused/unfused); the steered run uses small counts
#include "game/vtab.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct SPB { char pad[0x14]; VS1(a) virtual Vec3f V1(float); virtual Vec3f V2(float); };
extern "C" {
extern const F32 lbl_8037D124[];
extern const F32 lbl_8037D128[];
extern const F32 lbl_8037D138[];
extern const F32 lbl_8037D13C[];
extern const F32 lbl_8037D140[];
extern const F32 lbl_8037D144[];
extern char lbl_80405F88[16];
float fn_8026CE3C(void* p, int i);
float fn_8026BB1C(void* p);
float fn_801CDFCC(void* rng, float lo, float hi);
void fn_801FF6BC(char* o, Vec3f* pts, int cnt, int z);
void fn_8026E8F4(void* o);
}
extern "C" void fn_801FEB30(char* o)
{
    int g = F(int, F(char*, o, 0x10), 0x18) < F(int, F(char*, o, 0x14), 0x18);
    int gs = g ^ 1;
    char* big = F(char*, o, 0x10 + g * 4);
    int n = F(int, big, 0x18);
    int cnt = n * 3 - 2;
    Vec3f* pts = new Vec3f[cnt];
    float k0 = lbl_8037D124[0];
    float tl = F(float, o, 0x18);
    float lo = k0, hi = k0;
    float k1 = lbl_8037D138[0];
    int jj = 0;
    int off = 0;
    for (int i = 0; i < n; i++) {
        float fr = fn_8026CE3C(big, i);
        fr = fr / fn_8026BB1C(big);
        SPB* sm = F(SPB*, o, 0x10 + gs * 4);
        Vec3f p1 = sm->V1(fr * fn_8026BB1C(sm));
        SPB* sm2 = F(SPB*, o, 0x10 + gs * 4);
        Vec3f p2 = sm2->V2(fr * fn_8026BB1C(sm2));
        float a = tl - lo;
        if (!(k0 <= a))
            a = k0;
        float b = tl + hi;
        if (!(lbl_8037D128[0] >= b))
            b = lbl_8037D128[0];
        float t = fn_801CDFCC(lbl_80405F88, a, b);
        if (n - i <= 4) {
            float k = (float)(n - i) * k1;
            float c = F(float, o, 0x18);
            float lw = c - k;
            float r = t;
            t = lw;
            if (!(r <= lw))
                t = r;
            float hg = c + k;
            float cur = t;
            t = hg;
            if (!(cur >= hg))
                t = cur;
        }
        tl = t;
        hi = (t >= lbl_8037D13C[0]) ? lbl_8037D138[0] : lbl_8037D140[0];
        lo = (t <= lbl_8037D13C[0]) ? lbl_8037D138[0] : lbl_8037D140[0];
        char* bg = F(char*, o, 0x10 + g * 4);
        float u = lbl_8037D128[0] - t;
        Vec3f* base = F(Vec3f*, bg, 0x1c);
        float px = base[i].x * u;
        float pz = base[i].z * u;
        float py = base[i].y * u;
        Vec3f* P = pts + jj;
        P->x = px + p1.x * t;
        P->y = py + p1.y * t;
        P->z = pz + p1.z * t;
        if (jj - 1 > 0) {
            Vec3f* tg = F(Vec3f*, bg, 0x58);
            Vec3f* bs = F(Vec3f*, bg, 0x1c);
            Vec3f d(tg[i * 2 - 1].x - bs[i].x, tg[i * 2 - 1].y - bs[i].y, tg[i * 2 - 1].z - bs[i].z);
            float sx = d.x * d.x;
            float sy = d.y * d.y;
            float sz = d.z * d.z;
            float ax = d.x * u, ay = d.y * u, az = d.z * u;
            float len = fn_8018CF54((sx + sy) + sz);
            float f = t * -len;
            float bx = p2.x * f, by = p2.y * f, bz = p2.z * f;
            float cx = ax + bx, cy = ay + by, cz = az + bz;
            Vec3f* Q = pts + (jj - 1);
            Q->x = P->x + cx;
            Q->y = P->y + cy;
            Q->z = P->z + cz;
        }
        if (jj + 1 < cnt) {
            char* bg2 = F(char*, o, 0x10 + g * 4);
            Vec3f* tg = F(Vec3f*, bg2, 0x58);
            Vec3f* bs = F(Vec3f*, bg2, 0x1c);
            Vec3f d(tg[i * 2].x - bs[i].x, tg[i * 2].y - bs[i].y, tg[i * 2].z - bs[i].z);
            float sx = d.x * d.x;
            float sy = d.y * d.y;
            float sz = d.z * d.z;
            float ax = d.x * u, ay = d.y * u, az = d.z * u;
            float len = fn_8018CF54((sx + sy) + sz);
            float f = t * len;
            float bx = p2.x * f, by = p2.y * f, bz = p2.z * f;
            float cx = ax + bx, cy = ay + by, cz = az + bz;
            Vec3f* Q = pts + (jj + 1);
            Q->x = P->x + cx;
            Q->y = P->y + cy;
            Q->z = P->z + cz;
        }
        jj += 3;
    }
    pts[cnt - 1] = pts[0];
    Vec3f* q4 = pts + (cnt - 4);
    Vec3f* q3 = pts + (cnt - 3);
    Vec3f d(pts[0].x - q4->x, pts[0].y - q4->y, pts[0].z - q4->z);
    float dx2 = d.x * d.x, dy2 = d.y * d.y, dz2 = d.z * d.z;
    float L = fn_8018CF54((dx2 + dy2) + dz2);
    Vec3f e(pts[1].x - pts[0].x, pts[1].y - pts[0].y, pts[1].z - pts[0].z);
    float ex2 = e.x * e.x, ey2 = e.y * e.y, ez2 = e.z * e.z;
    float f30 = L * lbl_8037D144[0];
    float el = fn_8018CF54((ex2 + ey2) + ez2);
    float one = lbl_8037D128[0];
    float inv = one / el;
    Vec3f en(e.x * inv, e.y * inv, e.z * inv);
    Vec3f en2(en.x * f30, en.y * f30, en.z * f30);
    pts[cnt - 2] = Vec3f(pts[0].x - en2.x, pts[0].y - en2.y, pts[0].z - en2.z);
    Vec3f d2(q3->x - q4->x, q3->y - q4->y, q3->z - q4->z);
    float x2 = d2.x * d2.x, y2 = d2.y * d2.y, z2 = d2.z * d2.z;
    float l2 = fn_8018CF54((x2 + y2) + z2);
    float inv2 = one / l2;
    Vec3f dn(d2.x * inv2, d2.y * inv2, d2.z * inv2);
    Vec3f ds(dn.x * f30, dn.y * f30, dn.z * f30);
    *q3 = Vec3f(q4->x + ds.x, q4->y + ds.y, q4->z + ds.z);
    fn_801FF6BC(o, pts, cnt, 0);
    fn_8026E8F4(F(void*, o, 0xc));
    delete pts;
}
