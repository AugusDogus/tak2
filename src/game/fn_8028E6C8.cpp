#include "port/types.h"
#include "math/vec.h"
struct Sphere { Vec3f p; F32 r; };
struct N {
    char pad[4];
    U32 fl;
    char pad2[8];
    Vec3f pos;
    char pad3[0x84 - 0x1c];
    F32 add;
    char pad4[0x94 - 0x88];
    Vec2f size;
    char pad5[0xa7 - 0x9c];
    U8 c;
    char pad6[0xc4 - 0xa8];
    GP(N) next;
};
struct L { GP(N) head; S32 a, b, c; };
extern "C" int fn_8029596C(Vec3f*, Vec3f*, Vec3f*);
struct Occ { char pad[0x34]; Vec3f pos; Vec3f box[3]; };
struct Mgr { char pad[0x20]; L lists[20]; };
extern "C" {
extern Mgr gParticleSystem;
extern GP(Occ) lbl_803D6F44[5];
extern Sphere lbl_803D616C;
char* fn_8029ACA4(void);
int fn_80271F4C(char*, Sphere*, int);
}
static inline float Max(float a, float b) { if (a > b) return a; return b; }
static inline float MaxOf(const Vec2f& v) { return Max(v.x, v.y); }
static inline float Y(const Vec2f& v) { return v.y; }
extern "C" void fn_8028E6C8(int idx, int bit)
{
    for (N* n = gParticleSystem.lists[idx].head; n; n = n->next) {
        n->fl &= ~0x400;
        if (n->fl & 0xf000) {
            if (!(n->fl & (0x1000 << bit))) {
                n->fl |= 0x400;
                continue;
            }
            int i = 0;
            do {
                Occ* e = lbl_803D6F44[i];
                if (e && fn_8029596C(e->box, &e->pos, &n->pos)) {
                    n->fl |= 0x400;
                    break;
                }
                i++;
            } while (i < 5);
            if (n->fl & 0x400) continue;
        }
        lbl_803D616C.p = n->pos;
        lbl_803D616C.r = MaxOf(n->size);
        lbl_803D616C.r += n->add;
        if (fn_80271F4C(fn_8029ACA4() + 0x8c, &lbl_803D616C, 0))
            n->fl |= 0x800;
        else
            n->fl |= 0x400;
        if (n->size.x == 0.0f || Y(n->size) == 0.0f || n->c == 0)
            n->fl |= 0x400;
    }
}
