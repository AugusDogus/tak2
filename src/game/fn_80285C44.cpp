#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Anim { VS3(a) virtual void Tick(); };
extern "C" {
extern const float lbl_80383960[], lbl_80383964[];
char* fn_8028435C(void);
int fn_80286FFC(void*, void*, void*, float);
char* fn_802776E0(void*);
void* fn_8028BE9C(void*);
void fn_8028734C(void*);
void fn_8029AEA0(void*, int, int);
}
extern "C" void* fn_80285C44(char* o, char* a, void* b, float f31, Vec3f* c, float f30)
{
    char* slot = fn_8028435C();
    if (!slot)
        return 0;
    if (!fn_80286FFC(a, b, slot, f31)) {
        fn_8028734C(slot);
        return 0;
    }
    void* ent = fn_8028BE9C(slot);
    F(void*, slot, 0x4c) = ent;
    if (!ent) {
        fn_8028734C(slot);
        return 0;
    }
    F(char*, ent, 0x80) = o;
    F(float, F(char*, slot, 0x4c), 0x64) = F(float, o, 0x10);
    float one = lbl_80383960[0];
    float z = lbl_80383964[0];
    F32* m = (F32*)(F(char*, slot, 0x4c) + 0x18);
    m[0] = one;
    m[15] = one;
    m[1] = z; m[2] = z; m[3] = z; m[4] = z;
    m[5] = one;
    m[6] = z; m[7] = z; m[8] = z; m[9] = z;
    m[10] = one;
    m[11] = z; m[12] = z; m[13] = z; m[14] = z;
    char* e = F(char*, slot, 0x4c);
    float tx = F(float, slot, 0x10), ty = F(float, slot, 0x14), tz = F(float, slot, 0x18);
    F32* m2 = (F32*)(e + 0x18);
    m2[0] = one;
    m2[1] = z; m2[2] = z; m2[3] = z; m2[4] = z;
    m2[5] = one;
    m2[6] = z;
    m2[15] = one;
    m2[12] = tx;
    m2[13] = ty;
    m2[14] = tz;
    m2[7] = z; m2[8] = z; m2[9] = z;
    m2[10] = one;
    m2[11] = z;
    F(unsigned short, F(char*, slot, 0x4c), 0xa2) = (F(unsigned short, F(char*, F(char*, slot, 0x4c), 0x80), 2) & 0x100) ? F(unsigned short, F(char*, a, 0x80), 0x9a) : 0x11;
    char* ee = F(char*, slot, 0x4c);
    F(char*, ee, 0xa8) = fn_802776E0(operator new(0x54));
    char* e8 = F(char*, slot, 0x4c) + 8;
    if (F(unsigned char, e8, 1) & 0x20) {
        F(Anim*, e8, 0x78)->Tick();
    } else {
        char* t;
        if (!(F(unsigned short, e8, 2) & 4))
            t = F(char*, e8, 0x78);
        else {
            char* mm = F(char*, e8, 0x78);
            if (!(z >= F(float, mm, 8)))
                t = F(char*, mm, 0);
            else if (!(z >= F(float, mm, 0xc)))
                t = F(char*, mm, 4);
            else
                t = F(char*, mm, 8);
        }
        if (t) {
            Vec3f pv = F(Vec3f, t, 4);
            F32* M = (F32*)(e8 + 0x10);
            Vec3f p(pv.x * M[0] + pv.y * M[4] + pv.z * M[8] + M[12],
                    pv.x * M[1] + pv.y * M[5] + pv.z * M[9] + M[13],
                    pv.x * M[2] + pv.y * M[6] + pv.z * M[10] + M[14]);
            F(Vec3f, e8, 0x50) = p;
            float rr = F(float, e8, 0x5c);
            Vec3f lo(F(float, e8, 0x50) - rr, F(float, e8, 0x54) - rr, F(float, e8, 0x58) - rr);
            F(Vec3f, e8, 0x60) = lo;
            Vec3f hi(F(float, e8, 0x50) + rr, F(float, e8, 0x54) + rr, F(float, e8, 0x58) + rr);
            F(Vec3f, e8, 0x6c) = hi;
        }
    }
    fn_8029AEA0(F(char*, slot, 0x4c) + 8, 0, 0);
    F(char*, slot, 8) = a;
    F(unsigned short, slot, 0x38) = 1;
    F(float, slot, 0xc) = f30;
    F(Vec3f, slot, 0x28) = *c;
    return F(void*, slot, 0);
}
