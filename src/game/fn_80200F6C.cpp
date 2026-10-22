// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern float lbl_8037D320[]; }
#define VEC_ONE lbl_8037D320[0]
#include "game/vtab.h"
#include "math/vec.h"
extern "C" {
extern float lbl_803D5278[], lbl_803D527C[];
extern float lbl_803D613C[];
extern int lbl_803D6A94;
extern int lbl_80405BC4, lbl_80405BF0, lbl_80405BBC;
extern char* lbl_804056B0;
void fn_802A5A0C(char*, int, int);
int fn_80250C20(char*);
void fn_80259768(char*);
float fn_8018D424(float);
float fn_8018D25C(float);
void fn_80200E94(char*);
}
struct Tracker { virtual int Eval(char*); };

// Follower speed/turn state machine for a creature chain: p+0x40c holds the segment list {count +8, positions
// +0xc (0x34 each, vector at +0x28), records +0x3c (0x6c each: previous position +0x18, velocity +0x24, drive +0x48)},
// p+0x630 is the mode (0 idle, 1 active, 2 settling, 3 ready), p+0x620 the steering sign, p+0x618 the heading.
extern "C" void fn_80200F6C(char* p) {
    float dt = lbl_803D5278[0];
    if (F(int, F(char*, p, 0x80), 0xfc) != 0) fn_802A5A0C(F(char*, p, 0x80), 3, (int)(dt * 300.0f + 0.5f) & 0xffff);
    char* L = p + 0x40c;
    if (!fn_80250C20(p) || F(int, p, 0x5ec) == 1) {
        F(int, p, 0x630) = 0;
    } else if (F(int, p, 0x630) != 3 && F(int, p, 0x630) != 1) {
        if (F(int, p, 0x61c) != 0) {
            F(int, p, 0x628) = 1;
            F(int, p, 0x630) = 1;
        } else {
            int i = 1;
            for (; i < F(int, L, 8); i++) {
                Vec3f v;
                float k = F(float, L, 0x6c);
                if (IsZero(k, 1.0f)) {
                    v = F(Vec3f, F(char*, L, 0x3c) + i * 0x6c, 0x24);
                } else {
                    float inv = 1.0f / k;
                    Vec3f d = F(Vec3f, F(char*, L, 0xc) + i * 0x34, 0x28) - F(Vec3f, F(char*, L, 0x3c) + i * 0x6c, 0x18);
                    v = d * inv;
                }
                if (v.x * v.x + v.z * v.z > 0.01f) {
                    F(int, p, 0x630) = 0;
                    break;
                }
            }
            if (!(i < F(int, L, 8))) {
                if (F(int, p, 0x630) == 0) {
                    F(int, p, 0x630) = 2;
                    F(float, p, 0x634) = lbl_803D527C[0];
                } else if (!(lbl_803D527C[0] - F(float, p, 0x634) <= 1.0f)) {
                    F(int, p, 0x630) = 3;
                }
            }
        }
    }
    if (F(int, p, 0x61c) != 0 && F(int, p, 0x630) == 3) {
        if (((Tracker*)lbl_804056B0)->Eval(F(char*, p, 0x418) + 0x28) <= 2) F(int, p, 0x630) = 1;
    }
    if (F(int, p, 0x630) == 1) {
        F(float, p, 0x624) = F(float, p, 0x624) + dt;
        bool run = F(int, p, 0x628) != 0;
        if (!run && !(F(float, p, 0x624) <= 1.0f)) run = true;
        if (run) {
            int last = F(int, L, 8) - 1;
            Vec3f v;
            float k = F(float, L, 0x6c);
            if (IsZero(k, 1.0f)) {
                v = F(Vec3f, F(char*, L, 0x3c) + last * 0x6c, 0x24);
            } else {
                float inv = 1.0f / k;
                Vec3f d = F(Vec3f, F(char*, L, 0xc) + last * 0x34, 0x28) - F(Vec3f, F(char*, L, 0x3c) + last * 0x6c, 0x18);
                v = d * inv;
            }
            float dd = v.x * v.x + v.z * v.z;
            if (F(int, p, 0x628) != 0 || dd < 0.05f) {
                F(float, p, 0x620) = -F(float, p, 0x620);
                F(float, p, 0x624) = 0.0f;
                for (int j = 0; j < F(int, L, 8); j++) {
                    float z = 0.0f;
                    F(Vec3f, F(char*, L, 0x3c) + j * 0x6c, 0x48) = Vec3f(z, z, z);
                }
                if (F(char*, L, 0x38) != 0) fn_80259768(F(char*, L, 0x38));
                for (int j = 0; j < F(int, L, 8); j++) F(Vec3f, F(char*, L, 0x3c) + j * 0x6c, 0x24) = *(Vec3f*)lbl_803D613C;
                F(int, p, 0x628) = 0;
            }
        }
        float zero = 0.0f;
        float ang = F(float, p, 0x618);
        Vec3f v = Vec3f(zero, zero, F(float, p, 0x62c) * F(float, p, 0x620));
        float s = fn_8018D424(ang);
        float c = fn_8018D25C(ang);
        Vec3f w = Vec3f(v.x * c + v.z * s, v.y, v.x * -s + v.z * c);
        int cnt = F(int, L, 8);
        for (int j = cnt / 2; j < F(int, L, 8); j++) F(Vec3f, F(char*, L, 0x3c) + j * 0x6c, 0x48) = w;
    }
    unsigned fl = F(unsigned, p, 0x5e8);
    if (fl & 4) {
        int st = F(int, p, 0x5ec);
        int cur = F(int, F(char*, F(char*, p, 0x80), 0x94), 0xc);
        if (st == 3 && cur != lbl_803D6A94) {
            if (fl & 2) {
                F(int, p, 0x5ec) = 4;
                F(float, p, 0x604) = F(float, p, 0x600);
            } else {
                fn_80200E94(p);
            }
        } else if (st == 4 && cur == lbl_803D6A94) {
            F(int, p, 0x5ec) = 3;
        }
    }
    if (F(int, p, 0x248) != 0 || F(int, p, 0x630) != 3 || ((Tracker*)lbl_804056B0)->Eval(F(char*, p, 0x418) + 0x28) <= 2)
        F(int, p, 0x14) = lbl_80405BC4 | lbl_80405BF0;
    else
        F(int, p, 0x14) = lbl_80405BBC;
}
