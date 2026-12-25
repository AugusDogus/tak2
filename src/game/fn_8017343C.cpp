// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016666668 PPC_RET=fn_8026C52C=0,fn_8016AE94=0 PPC_POKE=a1+0=0x92610000,0x92610034=0x3f000000,0x92610038=0x00000000,0x9261003c=0xbf000000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016666668 PPC_RET=fn_8026C52C=0,fn_8016AE94=0 PPC_POKE=a1+0=0x92610000,0x92610034=0x3f000000,0x92610038=0x3f800000,0x9261003c=0xbf000000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016666668 PPC_RET=fn_8026C52C=0,fn_8016AE94=1 PPC_POKE=a1+0=0x92610000,0x92610034=0x3f000000,0x92610038=0x00000000,0x9261003c=0xbf000000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016666668 PPC_RET=fn_8026C52C=0,fn_8016AE94=1 PPC_POKE=a1+0=0x92610000,0x92610034=0x3f000000,0x92610038=0x3f800000,0x9261003c=0xbf000000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016666668 PPC_RET=fn_8026C52C=0x92600000,fn_8016AE94=0 PPC_POKE=a1+0=0x92610000,0x92610034=0x3f000000,0x92610038=0x00000000,0x9261003c=0xbf000000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016666668 PPC_RET=fn_8026C52C=0x92600000,fn_8016AE94=0 PPC_POKE=a1+0=0x92610000,0x92610034=0x3f000000,0x92610038=0x3f800000,0x9261003c=0xbf000000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016666668 PPC_RET=fn_8026C52C=0x92600000,fn_8016AE94=1 PPC_POKE=a1+0=0x92610000,0x92610034=0x3f000000,0x92610038=0x00000000,0x9261003c=0xbf000000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016666668 PPC_RET=fn_8026C52C=0x92600000,fn_8016AE94=1 PPC_POKE=a1+0=0x92610000,0x92610034=0x3f000000,0x92610038=0x3f800000,0x9261003c=0xbf000000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016666668 PPC_RET=fn_8026C52C=0x92600000,fn_8016AE94=0 PPC_AFTER=fn_8016ABE8:a1+0=0x3f19999a;fn_8016ABE8:a1+4=0x3e4ccccd;fn_8016ABE8:a1+8=0xbecccccd PPC_POKE=a1+0=0x92610000,0x92610034=0x3f000000,0x92610038=0x00000000,0x9261003c=0xbf000000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016666668 PPC_RET=fn_8026C52C=0x92600000,fn_8016AE94=0 PPC_AFTER=fn_8016ABE8:a1+0=0x40a00000;fn_8016ABE8:a1+4=0x3e4ccccd;fn_8016ABE8:a1+8=0xbecccccd PPC_POKE=a1+0=0x92610000,0x92610034=0x3f000000,0x92610038=0x00000000,0x9261003c=0xbf000000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016666668 PPC_RET=fn_8026C52C=0x92600000,fn_8016AE94=0 PPC_AFTER=fn_8016ABE8:a1+0=0x3f19999a;fn_8016ABE8:a1+4=0x3fc00000;fn_8016ABE8:a1+8=0xbecccccd PPC_POKE=a1+0=0x92610000,0x92610034=0x3f000000,0x92610038=0x00000000,0x9261003c=0xbf000000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016666668 PPC_RET=fn_8026C52C=0x92600000,fn_8016AE94=0 PPC_AFTER=fn_8016ABE8:a1+0=0x40a00000;fn_8016ABE8:a1+4=0x3fc00000;fn_8016ABE8:a1+8=0xbecccccd PPC_POKE=a1+0=0x92610000,0x92610034=0x3f000000,0x92610038=0x00000000,0x9261003c=0xbf000000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016666668 PPC_RET=fn_8026C52C=0x92600000,fn_8016AE94=1 PPC_AFTER=fn_8016ABE8:a1+0=0x3f19999a;fn_8016ABE8:a1+4=0x3e4ccccd;fn_8016ABE8:a1+8=0xbecccccd PPC_POKE=a1+0=0x92610000,0x92610034=0x3f000000,0x92610038=0x00000000,0x9261003c=0xbf000000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016666668 PPC_RET=fn_8026C52C=0x92600000,fn_8016AE94=1 PPC_AFTER=fn_8016ABE8:a1+0=0x40a00000;fn_8016ABE8:a1+4=0x3e4ccccd;fn_8016ABE8:a1+8=0xbecccccd PPC_POKE=a1+0=0x92610000,0x92610034=0x3f000000,0x92610038=0x00000000,0x9261003c=0xbf000000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016666668 PPC_RET=fn_8026C52C=0x92600000,fn_8016AE94=1 PPC_AFTER=fn_8016ABE8:a1+0=0x3f19999a;fn_8016ABE8:a1+4=0x3fc00000;fn_8016ABE8:a1+8=0xbecccccd PPC_POKE=a1+0=0x92610000,0x92610034=0x3f000000,0x92610038=0x00000000,0x9261003c=0xbf000000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016666668 PPC_RET=fn_8026C52C=0x92600000,fn_8016AE94=1 PPC_AFTER=fn_8016ABE8:a1+0=0x40a00000;fn_8016ABE8:a1+4=0x3fc00000;fn_8016ABE8:a1+8=0xbecccccd PPC_POKE=a1+0=0x92610000,0x92610034=0x3f000000,0x92610038=0x00000000,0x9261003c=0xbf000000
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Rail {
    char pad[0x14];
    VS3(a)
    virtual float Nearest(Vec3f p);     // slot 3
};
struct Mtx44 {
    F32 m[4][4];
    Vec3f Up() const { return Vec3f(m[1][0], m[1][1], m[1][2]); }
};
struct Player {
    char pad[0x34];
    Vec3f pos;          // +0x34
    char pad40[0x64 - 0x40];
    Vec3f vel;          // +0x64
};
struct Ride {
    GP(Player) player;
    char pad4[0x9ec - 4];
    F32 railTime;       // +0x9ec
    char pad9f0[0xa5c - 0x9f0];
    S32 state;          // +0xa5c
    GP(Rail) rail;      // +0xa60
};
struct Paths;
extern "C" {
extern F32 lbl_80406F88;                // pi / 180
extern char lbl_80351D48[];             // path class name
Paths* fn_8026C034(void);
int fn_8026C1CC(Paths*, const char*);
Rail* fn_8026C52C(Paths*, Vec3f, int);  // nearest path of a class
Vec3f fn_8016ABE8(Rail* rail, float t);
Vec3f fn_8016AD48(Rail* rail, float t);
int fn_8016AE94(Rail* rail, float t, Vec3f* v);
void fn_80170A74(Ride*, Mtx44*);
Vec3f fn_80171310(Ride* s, int plain);
float fn_8018D25C(float);               // cosf
}
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b)
{
    Vec3f r;
    Self(r).Set(a.y * b.z - b.y * a.z, -(a.x * b.z - b.x * a.z), a.x * b.y - b.x * a.y);
    return r;
}
static inline float ToRad(float d) { return lbl_80406F88 * d; }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }

// Board ride in the air: look for a grind rail close below (within 2, not more than 0.5 above the board) that the
// board is not already past and is moving along (direction within 90 degrees of the rail's side-corrected normal
// frame); if found, arm the rail approach (s+0xa5c, s+0xa60 = rail, s+0x9ec = 0.1). Then advance the position.
extern "C" void fn_8017343C(Ride* s, float dt)
{
    Vec3f at, d;
    Rail* rail = fn_8026C52C(fn_8026C034(), s->player->pos, fn_8026C1CC(fn_8026C034(), lbl_80351D48));
    if (rail) {
        float t = rail->Nearest(s->player->pos);
        at = fn_8016ABE8(rail, t);
        d = at - s->player->pos;
        if (!(d.y >= 0.5f) && !(LenSq(d) >= 4.0f)) {
            Vec3f vel = fn_80171310(s, 0);
            if (fn_8016AE94(rail, t, &vel) != 1) {
                Vec3f head, tan, up, side;
                Mtx44 m;
                fn_80170A74(s, &m);
                head = m.Up();
                tan = fn_8016AD48(rail, t);
                up.Set(0.0f, 1.0f, 0.0f);
                side = Cross(tan, up);
                up = Cross(side, tan);
                if (!(Dot(head, up) <= fn_8018D25C(ToRad(90.0f)))) {
                    s->state = 1;
                    s->railTime = 0.1f;
                    s->rail = rail;
                }
            }
        }
    }
    s->player->pos += s->player->vel * dt;
}
