// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_ARGS=a3=0
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const float lbl_8037F898[];
extern Vec3f lbl_803D56AC[];
}
extern "C" void fn_802318BC(char* o, float* c, char* node, float* box)
{
    int cnt;
    char* np;
    char* slot[8];
    if (node) {
        unsigned mask = F(unsigned short, node, 0);
        cnt = F(unsigned short, node, 2);
        np = node + 4;
        char* e = node + 4 + cnt * 4;
        for (int i = 0; i < 8; i++) {
            char* v = 0;
            if (mask & 1) {
                v = *(char**)e;
                e += 4;
            }
            slot[i] = v;
            mask >>= 1;
        }
    } else {
        cnt = 0;
        for (int i = 7; i >= 0; i--)
            slot[i] = 0;
    }
    if (cnt) {
        char* X = o + 0x18;
        char* ar = F(char*, X, 0);
        int got;
        if (F(int, X, 0xc) != F(int, ar, 0x18))
            got = 0;
        else {
            int top = F(int, ar, 0x14);
            unsigned nx = top - 8;
            if (nx < F(unsigned, ar, 0xc)) {
                F(int, ar, 0x14) = top;
                got = 0;
            } else {
                F(int, ar, 0x14) = nx;
                got = F(int, ar, 0) + nx;
            }
        }
        char* p;
        if (!got)
            p = 0;
        else {
            F(int, X, 8) = got;
            F(int, X, 4) = F(int, X, 4) + 1;
            p = (char*)got;
        }
        if (p) {
            F(int, p, 4) = cnt;
            F(char*, p, 0) = np;
        }
    }
    float half = lbl_8037F898[0];
    for (int k = 0; k < 8; k++) {
        if (slot[k]) {
            float h = c[3] * half;
            Vec3f d(lbl_803D56AC[k].x * h, lbl_803D56AC[k].y * h, lbl_803D56AC[k].z * h);
            Vec3f ctr(c[0] + d.x, c[1] + d.y, c[2] + d.z);
            Vec4f nc(ctr.x, ctr.y, ctr.z, h);
            int in = 0;
            if (!(box[3] < ctr.x - h))
                if (!(box[0] > ctr.x + h))
                    if (!(box[4] < ctr.y - h))
                        if (!(box[1] > ctr.y + h))
                            if (!(box[5] < ctr.z - h))
                                in = box[2] <= ctr.z + h;
            if (in)
                fn_802318BC(o, &nc.x, slot[k], box);
        }
    }
}
