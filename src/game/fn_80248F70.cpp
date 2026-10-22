#include "port/types.h"
#include "game/vtab.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Obj { char pad[0x34]; VS6(a) virtual void Go(); };
extern "C" {
extern const float lbl_803808DC[], lbl_803808E0[], lbl_803808E4[], lbl_803808E8[];
int fn_8023EB18(void*, int, void*, F32*);  // out a4=2
float fn_8018CF54(float);
}
static inline void Ident(F32* m, float one, float z)
{
    m[0] = one;
    m[15] = one;
    m[1] = z; m[2] = z; m[3] = z; m[4] = z;
    m[5] = one;
    m[6] = z; m[7] = z; m[8] = z; m[9] = z;
    m[10] = one;
    m[11] = z; m[12] = z; m[13] = z; m[14] = z;
}
extern "C" int fn_80248F70(char* o, char* e, int arg)
{
    char* P = F(char*, o, 0x3c);
    if (F(int, P, 8) == 0 && F(int, F(char*, o, 0xc), 0) != 0) {
        F(int, P, 8) = F(int, F(char*, o, 0xc), 0);
        F(int, F(char*, o, 0x3c), 4) = 1;
    }
    float K = lbl_803808DC[0];
    char* t;
    if (F(unsigned char, e, 1) & 0x20)
        t = 0;
    else if (!(F(unsigned short, e, 2) & 4))
        t = F(char*, e, 0x78);
    else {
        char* mm = F(char*, e, 0x78);
        if (!(K >= F(float, mm, 8)))
            t = F(char*, mm, 0);
        else if (!(K >= F(float, mm, 0xc)))
            t = F(char*, mm, 4);
        else
            t = F(char*, mm, 8);
    }
    float v[2];
    F(float, o, 0x14) = lbl_803808DC[0];
    if (!fn_8023EB18(o, 1, t, v))
        return 0;
    float len = fn_8018CF54(v[1] * v[1] + v[0] * v[0]);
    F(float, F(char*, o, 0x3c), 0x68) = len;
    F(float, F(char*, o, 0x3c), 0xd4) = F(float, F(char*, o, 0x3c), 0x68);
    int off = 0xd8;
    for (int i = 2; i < F(int, o, 8); i++) {
        if (!fn_8023EB18(o, i, t, v))
            return 0;
        float l2 = fn_8018CF54(v[1] * v[1] + v[0] * v[0]);
        F(float, F(char*, o, 0x3c) + off, 0x68) = l2;
        char* cur = F(char*, o, 0x3c) + off;
        char* prev = cur - 0x6c;
        F(float, prev, 0x68) = F(float, prev, 0x68) + F(float, cur, 0x68);
        char* prev2 = F(char*, o, 0x3c) + off - 0x6c;
        F(float, prev2, 0x68) = F(float, prev2, 0x68) * lbl_803808E0[0];
        off += 0x6c;
    }
    float s = fn_8018CF54(F(float, o, 0x14));
    float z = lbl_803808DC[0];
    float one = lbl_803808E8[0];
    F(int, o, 0x74) = 0;
    F(int, o, 0x78) = 0;
    F(unsigned char, o, 0x7c) = 0;
    F(float, o, 0x14) = s;
    F(float, o, 0x40) = lbl_803808E4[0];
    F(float, o, 0x44) = one;
    F(float, o, 0x8c) = z;
    F(float, o, 0x90) = z;
    F(float, o, 0x94) = z;
    F(float, o, 0x98) = z;
    F(float, o, 0x9c) = z;
    F(float, o, 0xa0) = z;
    F(int, o, 0xa4) = 0;
    Ident((F32*)(o + 0xa8), one, z);
    F(float, o, 0xe8) = one;
    F(float, o, 0xec) = one;
    F(float, o, 0xf0) = one;
    Ident((F32*)(o + 0xf8), one, z);
    Ident((F32*)(o + 0x138), one, z);
    F(float, o, 0x178) = one;
    F(int, o, 0x10) = arg;
    ((Obj*)o)->Go();
    return 1;
}
