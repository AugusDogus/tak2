#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
#include "game/fcmp.h"
struct Rail {
    char pad[0x14];
    VS3(a)
    virtual float Nearest(Vec3f* p);     // slot 3
};
struct Frame7 { F32 w[7]; };
extern "C" {
extern const float lbl_80406F88;         // pi / 180
extern char lbl_80351D48[];              // path class name
int fn_8026C034(void);
int fn_8026C1CC(int, const char*);
Rail* fn_8026C52C(int, Vec3f*, int);                 // nearest path of a class; in a2=3
Vec3f fn_8016ABE8(Rail* rail, float t);   // returns by value like its definition (was an out pointer; host ABI, 2026-10-07)   // out a1=3
Vec3f fn_8016AD48(Rail* rail, float t);   // returns by value like its definition (was an out pointer; host ABI, 2026-10-07)   // out a1=3
int fn_8016AE94(Rail* rail, Vec3f* v, float t);      // in a2=3
void fn_80170A74(char*, Frame7*);                    // out a2=7
void fn_80171310(Vec3f* out, char* p, int);          // out a1=3
float fn_8018D25C(float);                            // cos
}
static inline float Mulf(float a, float b)
{
    volatile float t = a * b;
    return t;
}
// Board ride in the air: look for a grind rail close below (within 2, not more than 0.5 above the board) that the
// board is not already past and is moving along (direction within 90 degrees of the rail's side-corrected normal
// frame); if found, arm the rail approach (s+0xa5c, s+0xa60 = rail, s+0x9ec = 0.1). Then advance the position.
extern "C" void fn_8017343C(char* s, float dt)
{
    char* own = F(GP(char), s, 0);
    PORT_TEMP(Vec3f, P)(F(F32, own, 0x34), F(F32, own, 0x38), F(F32, own, 0x3c));
    int reg = fn_8026C034();
    int cls = fn_8026C1CC(fn_8026C034(), lbl_80351D48);
    Rail* rail = fn_8026C52C(reg, &P, cls);
    if (rail != 0) {
        own = F(GP(char), s, 0);
        P.x = F(F32, own, 0x34);
        P.z = F(F32, own, 0x3c);
        P.y = F(F32, own, 0x38);
        float t = rail->Nearest(&P);
        P = fn_8016ABE8(rail, t);
        float qx = P.x, qy = P.y, qz = P.z;
        own = F(GP(char), s, 0);
        float dx = qx - F(F32, own, 0x34), dz = qz - F(F32, own, 0x3c), dy = qy - F(F32, own, 0x38);
        if (!OGe(dy, 0.5f) && !OGe(Mulf(dx, dx) + Mulf(dy, dy) + Mulf(dz, dz), 4.0f)) {
            fn_80171310(&P, s, 0);
            if (fn_8016AE94(rail, &P, t) != 1) {
                PORT_TEMP0(Frame7, fr);
                fn_80170A74(s, &fr);
                float vx = fr.w[4], vy = fr.w[5], vz = fr.w[6];
                PORT_TEMP0(Vec3f, tan);
                tan = fn_8016AD48(rail, t);
                float ax = tan.x, ay = tan.y, az = tan.z;
                F32 ups[3];
                ups[0] = 0.0f; ups[1] = 1.0f; ups[2] = 0.0f;
                const volatile F32* U = ups;
                float uy = U[1], uz = U[2], ux = U[0];
                float sx = ay * uz - Mulf(uy, az);
                float sz = ax * uy - Mulf(ux, ay);
                float sy = ux * az - Mulf(ax, uz);
                float nx = sy * az - Mulf(ay, sz);
                float nz = sx * ay - Mulf(ax, sy);
                float ny = ax * sz - Mulf(sx, az);
                float dot = Mulf(vx, nx) + Mulf(vy, ny) + Mulf(vz, nz);
                if (!OLe(dot, fn_8018D25C(Mulf(lbl_80406F88, 90.0f)))) {
                    F(S32, s, 0xa5c) = 1;
                    F(F32, s, 0x9ec) = 0.1f;
                    F(GP(Rail), s, 0xa60) = rail;
                }
            }
        }
    }
    own = F(GP(char), s, 0);
    float mx = Mulf(F(F32, own, 0x64), dt), mz = Mulf(F(F32, own, 0x6c), dt), my = Mulf(F(F32, own, 0x68), dt);
    float px = F(F32, own, 0x34) + mx, py = F(F32, own, 0x38) + my, pz = F(F32, own, 0x3c) + mz;
    F(F32, own, 0x34) = px;
    F(F32, own, 0x3c) = pz;
    F(F32, own, 0x38) = py;
}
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
