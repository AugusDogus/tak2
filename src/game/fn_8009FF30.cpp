#include "port/types.h"
// ppcdiff_c: frange=2
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_804056A0;     // config reader
extern float lbl_8035A400[], lbl_8035A404[], lbl_8035A408[], lbl_8035A40C[], lbl_8035A410[], lbl_8035A414[];
extern char lbl_803521A0[];
extern char lbl_8035A2FC[];
extern char lbl_8035A30C[];
extern char lbl_8035A31C[];
extern char lbl_8035A32C[];
extern char lbl_8035A338[];
extern char lbl_8035A340[];
extern char lbl_8035A34C[];
extern char lbl_8035A358[];
extern char lbl_8035A368[];
extern char lbl_8035A374[];
extern char lbl_8035A384[];
extern char lbl_8035A394[];
extern char lbl_8035A3A0[];
extern char lbl_8035A3AC[];
extern char lbl_8035A3B8[];
extern char lbl_8035A3C4[];
extern char lbl_8035A3D0[];
extern char lbl_8035A3E0[];
extern char lbl_8035A3F0[];
char* fn_80190DEC(char*, const char*);   // strcpy
char* fn_80190CB4(char*, const char*);   // strcat
void fn_80191044(char*, const char*, int);   // strncpy
void fn_801C1D78(char*, char*);
void fn_801C211C(char*, char*, char*);
void fn_801C2AE0(char*, char*, const char*, F32*, int, int, int, int, float);   // out a4=1
void fn_801C2EC4(char*, char*, const char*, S32*, int, int, int);   // out a4=1
void fn_801C3164(char*, char*, const char*, Vec3f*, int, int, int, int);   // out a4=3
void fn_801C307C(char*, char*, const char*, char*, int, int, int, int);   // out a4=4
void fn_801C239C(char*, char*);
}
#define CFG lbl_804056A0

// Load the property set of preset `a` (optionally prefixed by `pre`) from the config into p; the second
// copy of each value (+4/+8 above) is the "previous" value.
extern "C" void fn_8009FF30(char* p, char* a, char* pre) {
    char buf[0x78];
    // buffers are strings: strcpy/strcat model by the stubs
    char* name = p + 0xc;
    fn_80190DEC(name, a);
    F(float, p, 0x4c) = lbl_8035A408[0];
    F(float, p, 0x44) = lbl_8035A408[0];
    F(float, p, 0x1c) = lbl_8035A400[0];
    F(float, p, 0x6c) = lbl_8035A40C[0];
    F(int, p, 0x7c) = 0;
    F(float, p, 0x24) = lbl_8035A404[0];
    F(int, p, 0x2c) = 0;
    F(float, p, 0x34) = lbl_8035A404[0];
    F(float, p, 0x3c) = lbl_8035A404[0];
    F(float, p, 0x54) = lbl_8035A404[0];
    F(float, p, 0x5c) = lbl_8035A404[0];
    F(float, p, 0x64) = lbl_8035A40C[0];
    F(int, p, 0x74) = 0;
    Vec3f* v1 = &F(Vec3f, p, 0x84);
    Vec3f* v2 = &F(Vec3f, p, 0x9c);
    Vec3f* v3 = &F(Vec3f, p, 0xb4);
    v1->x = lbl_8035A410[0]; v1->z = lbl_8035A410[0]; v1->y = lbl_8035A410[0];
    v2->x = lbl_8035A410[0]; v2->z = lbl_8035A410[0]; v2->y = lbl_8035A410[0];
    v3->x = lbl_8035A414[0]; v3->z = lbl_8035A414[0]; v3->y = lbl_8035A414[0];
    F(float, p, 0xcc) = lbl_8035A414[0];
    F(float, p, 0xd4) = lbl_8035A404[0];
    fn_80191044(p + 0xdc, lbl_803521A0, 0xf);
    if (pre != 0 && pre[0] != 0) {
        fn_80190DEC(buf, pre);
        fn_80190CB4(buf, name);
    } else {
        fn_80190DEC(buf, name);
    }
    fn_801C1D78(CFG, name);
    fn_801C211C(CFG, name, buf);
    fn_801C2AE0(CFG, name, lbl_8035A2FC, &F(float, p, 0x1c), 0, 0, -1, 0, lbl_8035A404[0]);
    fn_801C2AE0(CFG, name, lbl_8035A30C, &F(float, p, 0x24), 0, 0, -1, 0, lbl_8035A404[0]);
    fn_801C2EC4(CFG, name, lbl_8035A31C, &F(int, p, 0x2c), 0, -1, 0);
    fn_801C2AE0(CFG, name, lbl_8035A32C, &F(float, p, 0x34), 0, 0, -1, 0, lbl_8035A404[0]);
    fn_801C2AE0(CFG, name, lbl_8035A338, &F(float, p, 0x3c), 0, 0, -1, 0, lbl_8035A404[0]);
    fn_801C2AE0(CFG, name, lbl_8035A340, &F(float, p, 0x44), 0, 0, -1, 0, lbl_8035A404[0]);
    fn_801C2AE0(CFG, name, lbl_8035A34C, &F(float, p, 0x4c), 0, 0, -1, 0, lbl_8035A404[0]);
    fn_801C2AE0(CFG, name, lbl_8035A358, &F(float, p, 0x54), 0, 0, -1, 0, lbl_8035A404[0]);
    fn_801C2AE0(CFG, name, lbl_8035A368, &F(float, p, 0x5c), 0, 0, -1, 0, lbl_8035A404[0]);
    fn_801C2AE0(CFG, name, lbl_8035A374, &F(float, p, 0x64), 0, 0, -1, 0, lbl_8035A404[0]);
    fn_801C2AE0(CFG, name, lbl_8035A384, &F(float, p, 0x6c), 0, 0, -1, 0, lbl_8035A404[0]);
    fn_801C2EC4(CFG, name, lbl_8035A394, &F(int, p, 0x74), 0, -1, 0);
    fn_801C2EC4(CFG, name, lbl_8035A3A0, &F(int, p, 0x7c), 0, -1, 0);
    fn_801C3164(CFG, name, lbl_8035A3AC, &F(Vec3f, p, 0x84), 0, 0, -1, 0);
    fn_801C3164(CFG, name, lbl_8035A3B8, &F(Vec3f, p, 0x9c), 0, 0, -1, 0);
    fn_801C3164(CFG, name, lbl_8035A3C4, &F(Vec3f, p, 0xb4), 0, 0, -1, 0);
    fn_801C2AE0(CFG, name, lbl_8035A3D0, &F(float, p, 0xcc), 0, 0, -1, 0, lbl_8035A404[0]);
    fn_801C2AE0(CFG, name, lbl_8035A3E0, &F(float, p, 0xd4), 0, 0, -1, 0, lbl_8035A404[0]);
    fn_801C307C(CFG, name, lbl_8035A3F0, p + 0xdc, 0xf, 0, -1, 0);
    fn_801C239C(CFG, name);
    fn_801C1D78(CFG, name);
    F(float, p, 0x38) = F(float, p, 0x34);
    F(float, p, 0x40) = F(float, p, 0x3c);
    F(int, p, 0x78) = F(int, p, 0x74);
    F(float, p, 0x20) = F(float, p, 0x1c);
    F(float, p, 0x28) = F(float, p, 0x24);
    F(int, p, 0x30) = F(int, p, 0x2c);
    F(float, p, 0x48) = F(float, p, 0x44);
    F(float, p, 0x50) = F(float, p, 0x4c);
    F(float, p, 0x58) = F(float, p, 0x54);
    F(float, p, 0x60) = F(float, p, 0x5c);
    F(float, p, 0x68) = F(float, p, 0x64);
    F(float, p, 0x70) = F(float, p, 0x6c);
    F(int, p, 0x80) = F(int, p, 0x7c);
    F(Vec3f, p, 0x90) = *v1;
    F(Vec3f, p, 0xa8) = *v2;
    F(Vec3f, p, 0xc0) = *v3;
    F(float, p, 0xd0) = F(float, p, 0xcc);
    F(float, p, 0xd8) = F(float, p, 0xd4);
}
