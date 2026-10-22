#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_8035E07C[];
extern GP(char) lbl_804050DC;
F32* fn_800E94E4(char*, int, char*);
}
// The grabbed object (+0xbc): vtable slots 6..8 map points, 11 casts for a contact record.
struct Tg {
    VS6(a)
    virtual Vec3f s6(Vec3f*);
    virtual Vec3f s7(Vec3f*);
    virtual Vec3f s8(Vec3f*);
    VS2(b)
    virtual char* s11(Vec3f*, Vec3f*, int);
};

// Update the pull/swing state of the tongue's grab (+0xc4 target): rebind the anchor points on the
// target (+0x7c, +0x88, +0xcc), measure the tether (rotation about the owner, spring/damper terms
// +0x154/+0x158 with gains +0x1b4/+0x1c0) and set the state byte (+0x44): 8 no target, 4
// attached (copy the contact record), 0xc detached.
extern "C" void fn_800EBB84(char* p) {
    int state;
    if (F(char*, p, 0xc4) == 0) {
        state = 8;
    } else {
        char* t = F(char*, p, 0xc4);
        Vec3f* A = &F(Vec3f, p, 0xd8);
        if (!(F(unsigned char, p, 0x44) & 8) && F(char*, p, 0xbc) == t) {
            F(Vec3f, p, 0x7c) = ((Tg*)F(char*, p, 0xbc))->s7(&F(Vec3f, p, 0x88));
        } else {
            int r0 = F(int, p, 0xc8);
            F(char*, p, 0xbc) = t;
            F(int, p, 0xc0) = r0;
            F(Vec3f, p, 0x7c) = *A;
            F(Vec3f, p, 0x88) = ((Tg*)F(char*, p, 0xbc))->s6(&F(Vec3f, p, 0x7c));
        }
        F(Vec3f, p, 0xcc) = ((Tg*)F(char*, p, 0xbc))->s8(A);
        char* o = F(char*, p, 0x48);
        Vec3f w = F(Vec3f, o, 0x70) * F(Mtx33, o, 0x40);
        Vec3f d1 = *A - F(Vec3f, o, 0x34);
        Vec3f c(w.y * d1.z - w.z * d1.y, d1.x * w.z - w.x * d1.z, w.x * d1.y - d1.x * w.y);
        Vec3f c2 = c;
        Vec3f u = F(Vec3f, o, 0x64) + c2;
        Vec3f e = u - F(Vec3f, p, 0xcc);
        Vec3f n = F(Vec3f, p, 0x120);
        Vec3f& K3 = F(Vec3f, p, 0xe4);
        Vec3f nn = n * K3;
        float s = nn.Sum();
        float s2 = s * s;
        float l1 = fn_8018CF54(F(float, p, 0x10) * s2 + F(float, p, 0xc));
        F(float, p, 0x1b4) = F(float, p, 0x14) / l1;
        float l2 = fn_8018CF54(F(float, p, 0x1c) * s2 + F(float, p, 0x18));
        F(float, p, 0x1c0) = F(float, p, 0x20) / l2;
        Vec3f g = *A - F(Vec3f, p, 0x108);
        Vec3f sn = n * F(float, p, 0);
        Vec3f h = g - sn;
        Vec3f t1 = K3 * h;
        float t1sum = t1.Sum();
        Vec3f t2 = K3 * e;
        float t2sum = t2.Sum();
        float v158 = t1sum * F(float, p, 0x1b4) - t2sum * F(float, p, 0x1c0);
        F(float, p, 0x158) = v158;
        Vec3f dd = F(Vec3f, p, 0x7c) - *A;
        Vec3f t3 = K3 * dd;
        float v154 = t3.Sum() * F(float, p, 0x1b4) + v158;
        F(float, p, 0x154) = v154;
        float zero = lbl_8035E07C[0];
        if (v154 <= zero) goto stc;
        if (v158 <= zero) goto stc;
        {
            Vec3f neg(-K3.x, -K3.y, -K3.z);
            char* g2 = lbl_804050DC;
            int a30 = F(int, p, 0x30);
            char* hit = ((Tg*)F(char*, p, 0xbc))->s11(A, &neg, F(int, p, 0x138));
            F32* rec = fn_800E94E4(g2, a30, hit);
            if (rec != 0) {
                F(float, p, 0x140) = rec[0];
                F(float, p, 0x144) = rec[1];
                F(float, p, 0x148) = rec[2];
                F(float, p, 0x14c) = rec[3];
                F(float, p, 0x150) = rec[4];
            }
            state = 4;
            goto done;
        }
    stc:
        state = 0xc;
    }
done:
    F(unsigned char, p, 0x44) = state;
    if (F(unsigned char, p, 0x44) & 8) {
        float zero = lbl_8035E07C[0];
        F(int, p, 0x15c) = 1;
        F(float, p, 0x160) = zero;
        F(float, p, 0x164) = F(float, p, 0x28);
        F(float, p, 0x154) = zero;
        F(float, p, 0x158) = zero;
    } else {
        F(int, p, 0x15c) = 0;
    }
    float z = lbl_8035E07C[0];
    Vec3f* b0 = &F(Vec3f, p, 0xb0);
    b0->x = z; b0->z = z; b0->y = z;
}
