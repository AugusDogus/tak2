#include "port/types.h"
#include "math/vec.h"
struct N { char pad[0x10]; GP(N) p10; };
struct Q { U32 fl; Vec3f pad[1]; char pad2[0x30 - 0x10]; Vec3f p; };
struct Xo { char pad[0x2c4]; Vec3f c; };
struct G { char pad[0x3c]; GP(char) p3c; char pad2[0x48 - 0x40]; GP(GP(N)) lst[1]; };
extern "C" {
extern char lbl_803D6A08[];
extern F32 lbl_80383EDC[];
}
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_8029BF38(N* n, char* q, int idx) {
    int off = idx * 4;
    char* g = lbl_803D6A08;
    char* x = F(char*, g, 0x3c);
    if (F(int, x + 0x2e0, off) == 1) {
        GP(N)* l = F(GP(N)*, g + 0x48, off);
        n->p10 = *l;
        F(GP(N)*, g + 0x48, off)[0] = n;
    } else {
        Vec3f p = F(Vec3f, q, 0x40);
        Vec3f d = F(Vec3f, x, 0x2c4) - p;
        float len = d.Length();
        if (F(unsigned, q, 0) & 0x8010) len = len + lbl_80383EDC[0];
        int cnt = F(int, F(char*, g, 0x3c) + 0x2e0, off);
        int k = (int)(len / F(float, F(char*, g, 0x3c) + 0x308, off));
        if (k >= cnt) k = cnt - 1;
        GP(N)* l = F(GP(N)*, g + 0x48, off);
        n->p10 = l[k];
        F(GP(N)*, g + 0x48, off)[k] = n;
    }
}
