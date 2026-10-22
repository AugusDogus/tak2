// ppcdiff-plain: off k is a corner index 0..3; a random k indexes the pointer array on the stack out of range, so orig and ours write different wild addresses
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a3=0x92600000,a4=0 PPC_POKE=0x92500144=0x92800000,0x9250015c=0x92700000,0x92600000=0x0500ffff,0x9260000c=0x00010203,0x92600010=0xffff0102,0x92600014=0x03ff0001,0x92600018=0x0203ff00
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a3=0x92600000,a4=0 PPC_POKE=0x92500144=0x92800000,0x9250015c=0x92700000,0x92600000=0x0201ffff,0x9260000c=0x00010203,0x92600010=0xffff0102,0x92600014=0x03ff0001,0x92600018=0x0203ff00
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a3=0x92600000,a4=0 PPC_POKE=0x92500144=0x92800000,0x9250015c=0x92700000,0x92600000=0xffffffff,0x9260000c=0x00010203,0x92600010=0xffff0102,0x92600014=0x03ff0001,0x92600018=0x0203ff00
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a3=0x92600000,a4=0 PPC_POKE=0x92500144=0x92800000,0x9250015c=0x92700000,0x92600000=0x03000102,0x9260000c=0x00010203,0x92600010=0xffff0102,0x92600014=0x03ff0001,0x92600018=0x0203ff00
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a3=0x92600000,a4=1 PPC_POKE=0x92500144=0x92800000,0x9250015c=0x92700000,0x92600000=0x0500ffff,0x9260000c=0x00010203,0x92600010=0xffff0102,0x92600014=0x03ff0001,0x92600018=0x0203ff00
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a3=0x92600000,a4=1 PPC_POKE=0x92500144=0x92800000,0x9250015c=0x92700000,0x92600000=0x0201ffff,0x9260000c=0x00010203,0x92600010=0xffff0102,0x92600014=0x03ff0001,0x92600018=0x0203ff00
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a3=0x92600000,a4=1 PPC_POKE=0x92500144=0x92800000,0x9250015c=0x92700000,0x92600000=0xffffffff,0x9260000c=0x00010203,0x92600010=0xffff0102,0x92600014=0x03ff0001,0x92600018=0x0203ff00
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a3=0x92600000,a4=1 PPC_POKE=0x92500144=0x92800000,0x9250015c=0x92700000,0x92600000=0x03000102,0x9260000c=0x00010203,0x92600010=0xffff0102,0x92600014=0x03ff0001,0x92600018=0x0203ff00
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a3=0x92600000,a4=2 PPC_POKE=0x92500144=0x92800000,0x9250015c=0x92700000,0x92600000=0x0500ffff,0x9260000c=0x00010203,0x92600010=0xffff0102,0x92600014=0x03ff0001,0x92600018=0x0203ff00
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a3=0x92600000,a4=2 PPC_POKE=0x92500144=0x92800000,0x9250015c=0x92700000,0x92600000=0x0201ffff,0x9260000c=0x00010203,0x92600010=0xffff0102,0x92600014=0x03ff0001,0x92600018=0x0203ff00
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a3=0x92600000,a4=2 PPC_POKE=0x92500144=0x92800000,0x9250015c=0x92700000,0x92600000=0xffffffff,0x9260000c=0x00010203,0x92600010=0xffff0102,0x92600014=0x03ff0001,0x92600018=0x0203ff00
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a3=0x92600000,a4=2 PPC_POKE=0x92500144=0x92800000,0x9250015c=0x92700000,0x92600000=0x03000102,0x9260000c=0x00010203,0x92600010=0xffff0102,0x92600014=0x03ff0001,0x92600018=0x0203ff00
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a3=0x92600000,a4=3 PPC_POKE=0x92500144=0x92800000,0x9250015c=0x92700000,0x92600000=0x0500ffff,0x9260000c=0x00010203,0x92600010=0xffff0102,0x92600014=0x03ff0001,0x92600018=0x0203ff00
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a3=0x92600000,a4=3 PPC_POKE=0x92500144=0x92800000,0x9250015c=0x92700000,0x92600000=0x0201ffff,0x9260000c=0x00010203,0x92600010=0xffff0102,0x92600014=0x03ff0001,0x92600018=0x0203ff00
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a3=0x92600000,a4=3 PPC_POKE=0x92500144=0x92800000,0x9250015c=0x92700000,0x92600000=0xffffffff,0x9260000c=0x00010203,0x92600010=0xffff0102,0x92600014=0x03ff0001,0x92600018=0x0203ff00
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a3=0x92600000,a4=3 PPC_POKE=0x92500144=0x92800000,0x9250015c=0x92700000,0x92600000=0x03000102,0x9260000c=0x00010203,0x92600010=0xffff0102,0x92600014=0x03ff0001,0x92600018=0x0203ff00
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/cross.h"
extern "C" int lbl_8038ADE0[8];

// Accumulate corner normals for one corner `k` of a mesh cell: build the four edge vectors from the corner to its neighbours
// (looked up through the adjacency chain at +0x144), normalise them, then add the weighted face normals to the per-vertex
// accumulators at +0x60/+0x90 of the cell records at +0x15c (0xc0 bytes each).
extern "C" void fn_803024AC(char* self, int idx, unsigned char* p, int k) {
    int a = k & 1;
    int n = (k & 2) ? 3 : 2;
    char* T = F(char*, self, 0x15c);
    unsigned char* cur = p;
    bool none = false;
    if (cur[1] == k) {
        if (cur[0] == 0xff) none = true;
        else {
            char* tab = F(char*, self, 0x144);
            for (;;) {
                cur = (unsigned char*)(tab + cur[0] * 31);
                if (cur[1] != k) break;
                if (cur[0] == 0xff) break;
            }
        }
    }
    {
        Vec3f* src; Vec3f* acc;
        if (!none && cur[0] != 0xff) {
            int e = cur[0];
            int c1 = cur[1];
            char* rec = T + e * 0xc0;
            if ((c1 & 2) == (k & 2)) {
                src = (Vec3f*)(rec + n * 12); acc = (Vec3f*)(rec + n * 12 + 0x60);
            } else if ((c1 & 1) == (k & 1)) {
                src = (Vec3f*)(rec + a * 12); acc = (Vec3f*)(rec + a * 12 + 0x60);
            } else {
                unsigned char* nd = (unsigned char*)(F(char*, self, 0x144) + e * 31);
                if (nd[0] == 0xff) {
                    src = (Vec3f*)(self + 0x190); acc = (Vec3f*)(self + 0x1cc);
                } else {
                    char* r2 = T + nd[0] * 0xc0;
                    src = (Vec3f*)(r2 + nd[1] * 12 + 0x30); acc = (Vec3f*)(r2 + nd[1] * 12 + 0x90);
                }
            }
        } else {
            src = (Vec3f*)(self + 0x160 + k * 12); acc = (Vec3f*)(self + 0x19c + k * 12);
        }
        Vec3f* src3; Vec3f* acc3;
        if (p[0] == 0xff) {
            src3 = (Vec3f*)(self + 0x190); acc3 = (Vec3f*)(self + 0x1cc);
        } else {
            char* r3 = T + p[0] * 0xc0;
            src3 = (Vec3f*)(r3 + p[1] * 12 + 0x30); acc3 = (Vec3f*)(r3 + p[1] * 12 + 0x90);
        }
        char* base = T + idx * 0xc0;
        for (int w = 0; w < 4; w++) {}
        Vec3f* X = (Vec3f*)(base + k * 12 + 0x30);
        Vec3f* Q = (Vec3f*)(base + k * 12 + 0x90);
        Vec3f E[4];
        unsigned char i1 = k ^ 1, i2 = k ^ 2, i3 = k ^ 3;
        E[i1] = *(Vec3f*)(base + n * 12) - *X;
        E[i2] = *(Vec3f*)(base + a * 12) - *X;
        E[i3] = *src3 - *X;
        E[k] = *src - *X;
        for (int m = 0; m < 4; m++) E[m] *= 1.0f / E[m].Length();
        Vec3f* P[4];
        P[i1] = (Vec3f*)(base + n * 12 + 0x60);
        P[i2] = (Vec3f*)(base + a * 12 + 0x60);
        P[i3] = acc3;
        P[k] = acc;
        for (int j = 0; j <= 3; j++) {
            int bi = p[11 + 4 * k + j];
            if (bi != 0xff) {
                for (int it = 0; it < 2; it++) {
                    char* fr = F(char*, self, 0x15c) + p[11 + 4 * k + j] * 0xc0;
                    int t = lbl_8038ADE0[j * 2 + it];
                    Vec3f d = *(Vec3f*)(fr + (j ^ 1) * 12) - *X;
                    Vec3f nn = Cross(E[t], d);
                    Vec3f s = nn * 0.125f;
                    *P[t] += s;
                    *Q += s;
                }
            } else {
                int t0 = lbl_8038ADE0[j * 2], t1 = lbl_8038ADE0[j * 2 + 1];
                Vec3f nn = Cross(E[t0], E[t1]);
                Vec3f s = nn * 0.25f;
                *Q += s;
                Vec3f s2 = nn * 0.125f;
                *P[t0] += s2;
                *P[t1] += s2;
            }
        }
    }
}
