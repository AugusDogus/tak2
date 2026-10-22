// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const float lbl_80384058[];
extern const float lbl_8038405C[];
extern char** lbl_803D70A0;
char* fn_8029AC10(int);
char* fn_8029AC60(char*, int);
void fn_802A2784(void*);
int fn_802A1F68(void*, float);
int fn_802A2520(void*, float);
}
extern "C" int fn_802A1D20(char* o, float dt)
{
    if (F(unsigned, o, 8) & 8) {
        float t = F(float, o, 0x28);
        if (t > lbl_80384058[0]) {
            t = t - dt;
            F(float, o, 0x28) = t;
            if (!(t >= lbl_80384058[0]))
                return 0;
        }
        float mn = lbl_8038405C[0];
        for (char* p = fn_8029AC10(0); p; p = fn_8029AC60(p, 0)) {
            Vec3f d = F(Vec3f, p, 0x2c4) - *F(Vec3f*, o, 0x18);
            Vec3f sq(d.x * d.x, d.y * d.y, d.z * d.z);
            float s = sq.x + sq.y + sq.z;
            if (!(s >= mn))
                mn = s;
        }
        if (!(mn <= F(float, o, 0x2c))) {
            fn_802A2784(o);
            return 1;
        }
        if (F(int, o, 0x3c) == 0) {
            char* best = 0;
            int id = F(int, o, 0x10);
            for (char* n = *lbl_803D70A0; n; n = F(char*, n, 4)) {
                if (F(int, n, 0x10) != id)
                    continue;
                if (F(int, n, 0x3c) == 0)
                    continue;
                if (F(unsigned, n, 8) & 8) {
                    if (F(unsigned, n, 8) & 0x10) {
                        if (!best || F(int, n, 0x14) < F(int, best, 0x14))
                            best = n;
                    }
                } else {
                    best = n;
                    break;
                }
            }
            if (!best)
                return 1;
            F(int, o, 0x3c) = F(int, best, 0x3c);
            F(int, o, 0x40) = F(int, best, 0x40);
            F(int, o, 0x44) = F(int, best, 0x44);
            F(int, best, 0x44) = 0;
            F(int, best, 0x3c) = 0;
            F(int, best, 0x40) = 0;
        }
        unsigned fl = F(unsigned, o, 8);
        unsigned m = fl & 7;
        F(unsigned, o, 8) = fl & ~0x10u;
        if (m == 0)
            return fn_802A1F68(o, dt);
        if (m == 1)
            return fn_802A2520(o, dt);
    }
    return 1;
}
