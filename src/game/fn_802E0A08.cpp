#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_802E4EA4=1 PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void* memset(void*, int, unsigned);
extern const F32 lbl_8038A030[];
extern const F32 lbl_8038A034[];
extern char lbl_8038A028[];
void* fn_801BA0CC(int, int);
int fn_80273AA0(void*, int, int);
int fn_80274F60(int, void*, int, int);
unsigned short fn_802B7F44(int, int);
int fn_802E4EA4(void*, int);
}
extern "C" int fn_802E0A08(char* o, S32* a, void* b, int n, char* c)
{
    char* buf = (char*)fn_801BA0CC(0xf6, 8);
    F(char*, o, 0x11c) = buf;
    memset(buf, 0, 0xf6);
    F(int, o, 0x120) = 0;
    F(int, F(char*, o, 0x11c), 0) = *a;
    F(int, o, 0x368) = 0;
    if (!b)
        return 1;
    int t = fn_80273AA0(b, 0, 0);
    if (!t)
        return 0;
    int h = fn_80274F60(0x82, lbl_8038A028, t, 0);
    F(int, o, 0x48) = h;
    if (!h)
        return 0;
    F(char, F(char*, o, 0x11c), 4) = n;
    F(int, o, 0x120) = n;
    float one = lbl_8038A030[0];
    float k34 = lbl_8038A034[0];
    char* E = c;
    for (int i = 0, r25 = 0, r26 = 0; i < n; i++, E += 0x34, r25 += 0x28, r26 += 0x60) {
        F(unsigned short, F(char*, o, 0x11c) + 6, r25) = fn_802B7F44(F(int, o, 0x48), F(int, E, 0));
        F(char, F(char*, o, 0x11c) + r25, 8) = F(char, E, 7);
        F(char, F(char*, o, 0x11c) + r25, 9) = F(char, E, 0xb);
        F(char, F(char*, o, 0x11c) + r25, 0xa) = 1;
        F(char, F(char*, o, 0x11c) + r25, 0xb) = 1;
        F(char, F(char*, o, 0x11c) + r25, 0xc) = F(char, E, 0xf);
        F(char, F(char*, o, 0x11c) + r25, 0xd) = F(char, E, 0x13);
        if (i >= F(int, o, 0x44)) {
            F(char, F(char*, o, 0x11c) + r25, 0xa) = 0;
            F(char, F(char*, o, 0x11c) + r25, 0xb) = 0;
        }
        char* ent = o + r26;
        F(float, ent, 0x12c) = F(float, E, 0x14);
        F(float, ent, 0x130) = F(float, E, 0x18);
        int type = F(int, E, 0x1c);
        F(int, ent, 0x124) = type;
        int kind = fn_802E4EA4(o, type);
        F(int, ent, 0x128) = kind;
        if (kind == 1) {
            F(int, o, 0x364) = 1;
            F(int, o, 0x368) = 1;
            if (F(int, ent, 0x124) != 2) {
                Vec3f v = F(Vec3f, E, 0x20);
                F(Vec3f, ent, 0x178) = v;
                Vec3f w = F(Vec3f, ent, 0x178);
                float len = w.Length();
                Vec3f nv = w * (one / len);
                F(Vec3f, ent, 0x16c) = nv;
                F(Vec3f, ent, 0x178) = nv;
            }
        } else if (kind == 2) {
            F(float, ent, 0x16c) = F(float, E, 0x2c);
            F(float, ent, 0x170) = F(float, E, 0x30);
            float d = F(float, E, 0x30) - F(float, ent, 0x16c);
            F(float, ent, 0x174) = k34 / d;
        } else if (F(int, ent, 0x124) == 6) {
            F(float, ent, 0x16c) = F(float, E, 0x2c);
            F(float, ent, 0x170) = F(float, E, 0x30);
        } else if (F(int, ent, 0x124) == 7) {
            F(int, o, 0x364) = 1;
            F(int, o, 0x36c) = 1;
            Vec3f v = F(Vec3f, E, 0x20);
            F(Vec3f, ent, 0x178) = v;
            Vec3f w = F(Vec3f, ent, 0x178);
            float len = w.Length();
            Vec3f nv = w * (one / len);
            F(Vec3f, ent, 0x178) = nv;
            F(Vec3f, ent, 0x16c) = F(Vec3f, ent, 0x178);
        }
    }
    return 1;
}
