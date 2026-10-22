#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern F32 lbl_8034503C[];
extern GP(char) lbl_80404F64;
char* fn_8021467C(void*, int);
void fn_80217568(void*, void*);
void fn_80066874(void);
float fn_800679F0(float);
int fn_80214620(void*, int);
void fn_800FC350(void*);
void fn_8029F9D8(void*);
}

static inline void Copy9(F32* d, const F32* s) {
    d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3]; d[4] = s[4];
    d[5] = s[5]; d[6] = s[6]; d[7] = s[7]; d[8] = s[8];
}
struct V3 { F32 x, y, z; };
struct Slot { char d[0x260]; };
struct Game { char pad[0x2d18]; Slot slots[1]; };

extern "C" void fn_80004A90(char* p) {
    fn_80217568(fn_8021467C(F(char*, F(char*, p, 0x0), 0x5bc4) + 0x70, 4), p + 0x150);
    fn_80066874();
    fn_800679F0(F(float, p, 0x160));
    char* cam = F(char*, F(char*, p, 0x0), 0x5bc4);
    if (fn_80214620(cam + 0x70, 0xa)) {
        F(float, cam, 0x8c) = lbl_8034503C[0];
        if (F(int, cam, 0x84)) {
            F(float, cam, 0x8c) = F(float, cam, 0x88);
            F(V3, cam, 0x94) = F(V3, cam, 0x40);
            Copy9(&F(float, cam, 0xa0), &F(float, cam, 0x4c));
        }
    }
    fn_800FC350(&((Game*)lbl_80404F64)->slots[F(int, F(char*, p, 0x0), 0x60fc)]);
    GP(void)* prim = &F(void*, p, 0x164);
    for (int i = 0; i < 4; i++) {
        if (prim[i]) fn_8029F9D8(prim[i]);
        prim[i] = 0;
    }
}
