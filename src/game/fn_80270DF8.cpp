#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a3=0
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Sph { Vec3f c; F32 r; };
extern "C" {
extern const F32 lbl_80383180[];
extern GP(char) lbl_803D6A44[];
}
static inline float PD(char* fr, int po, const Vec3f& c)
{
    Vec3f n = F(Vec3f, fr, po);
    Vec3f p = c * n;
    return p.Ref().Sum() + F(float, fr, po + 0xc);
}
static inline int Reject()
{
    char* g = lbl_803D6A44[0];
    if (g)
        F(int, g, 0x370) = F(int, g, 0x370) + 1;
    return 0;
}
static const int kOff[6] = { 0x90, 0x80, 0xa0, 0xb0, 0xc0, 0xd0 };
static const int kIdx[6] = { 2, 1, 3, 4, 5, 6 };
extern "C" int fn_80270DF8(char* fr, Sph* s, unsigned char* cache)
{
    float r = s->r;
    float nr = -r;
    if (F(int, fr, 0x1d0) != 0) {
        float d = PD(fr, 0xe0, s->c);
        if (d > r)
            return Reject();
    }
    int inside = 1;
    int start = 0;
    if (F(unsigned char, fr, 0x1cc) != 0)
        start = 1;
    if (cache) {
        for (int i = start; i < 6; i++) {
            float d = PD(fr, kOff[i], s->c);
            if (d > r)
                return Reject();
            if (!(d <= nr)) {
                if (d > lbl_80383180[0])
                    inside = 0;
                *cache = kIdx[i];
                for (int j = i + 1; j < 6; j++) {
                    float e = PD(fr, kOff[j], s->c);
                    if (e > r)
                        return Reject();
                    if (e > lbl_80383180[0])
                        inside = 0;
                }
                return inside ? 1 : 2;
            }
        }
        *cache = 0;
        return 1;
    }
    for (int i = start; i < 6; i++) {
        float d = PD(fr, kOff[i], s->c);
        if (d > r)
            return Reject();
        if (d > lbl_80383180[0])
            inside = 0;
    }
    return inside ? 1 : 2;
}
