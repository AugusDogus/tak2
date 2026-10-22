#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern F32 lbl_80364E28[];
extern F32 lbl_80364E2C[];
extern F32 lbl_80364E30[];
extern F32 lbl_80364E34[];
extern F32 lbl_80364E38[];
extern F32 lbl_80364E3C[];
extern F32 lbl_80364E40[];
extern F32 lbl_80364E44[];
extern F32 lbl_803D527C[];
extern F32 lbl_80406F88;
extern F32 lbl_80406F68;
extern Vec3f lbl_803C63DC;
extern char lbl_803C63F4[];
extern char lbl_803D5340[];
extern char lbl_803D6148[];
extern char lbl_80364E20[];
extern GP(char) lbl_80404EDC;
void* memset(void*, int, unsigned int);
void fn_80163C28(char*);
void fn_8010F194(char*, char*);
void fn_800557AC(char*);
void fn_8005559C(char*, int, int, float);
float fn_8018C24C(float, float);
float fn_8018D424(float);
float fn_8018D25C(float);
void fn_801187FC(char*, int, int, int, int, int);
void fn_80205600(char*, float);
void fn_80205680(char*, float);
void fn_80205704(char*, float);
void fn_8020679C(char*, char*);
void fn_8023B8C8(char*, int, int, int, int);
void fn_801CA6EC(char*, int, int, char*, char*);
int fn_80214620(char*, int);
char* fn_8021467C(char*, int);
Vec3f* fn_80217598(char*);
void fn_80217548(char*, Vec3f*);
void fn_802174F8(char*, Vec3f*);
void fn_80217568(char*, char*);
int fn_80293088(char*, char*, int, int, int, int, int, int, int);
Vec3f* fn_80217590(char*);
Vec3f* fn_80217588(char*);
}

static inline float Ang(float x, float z) {
    float zero = lbl_80364E28[0];
    if (z == zero) {
        if (x == zero) return zero;
        if (x > zero) return lbl_80406F68 * lbl_80364E34[0];
        return -lbl_80406F68 * lbl_80364E34[0];
    }
    return fn_8018C24C(x, z);
}

// Reset and (re)initialise the frog's tongue hook (+0x154 object, +0x8 state block): clear the
// counters, orient hook and body by the target's heading, copy the pose, send the spawn
// message, and set up the swing segment (+0x194..+0x1e8) and scratch buffers.
extern "C" void fn_80162004(char* p) {
    float zero = lbl_80364E28[0];
    F(int, p, 0x150) = 0;
    int t = F(int, p, 0x154);
    F(float, p, 0x1e4) = zero;
    F(float, p, 0x17c) = zero;
    if (t == 0) {
        fn_80163C28(p);
        return;
    }
    char* q = p + 8;
    fn_8010F194(F(char*, p, 0), q);
    F(int, q, 0x3c) = 0;
    F(int, q, 0x40) = 0;
    fn_800557AC(lbl_80404EDC + 0x516c);
    fn_8005559C(lbl_80404EDC + 0x516c, 0x15, 0, lbl_80364E2C[0]);
    F(int, p, 0x184) = 0;
    F(int, p, 0x188) = 0;
    F(float, p, 0x180) = lbl_803D527C[0] + lbl_80364E30[0];
    char* tg = F(char*, F(char*, p, 0), 0x5bc4);
    float ang = Ang(-F(float, tg, 0x64), -F(float, tg, 0x6c));
    float sn = fn_8018D424(ang);
    char* ph = p + 0x1b4;
    float cs = fn_8018D25C(ang);
    float z2 = lbl_80364E28[0];
    F(float, p, 0x1b4) = sn;
    F(float, ph, 8) = cs;
    F(float, ph, 4) = z2;
    char* me = F(char*, p, 0);
    Vec3f* a1 = &F(Vec3f, me, 0x64);
    a1->x = z2; a1->z = z2; a1->y = z2;
    me = F(char*, p, 0);
    Vec3f* a2 = &F(Vec3f, me, 0x70);
    a2->x = z2; a2->z = z2; a2->y = z2;
    fn_801187FC(F(char*, p, 0), 0x5d00, 0, 0, 0, 1);
    F(int, F(char*, p, 0xf0), 0x27e4) = 4;
    F(float, F(char*, p, 0), 0x36c) = ang;
    char* me2 = F(char*, p, 0);
    float h = F(float, me2, 0x36c);
    Mtx33* R = &F(Mtx33, me2, 0x40);
    float s = fn_8018D424(h);
    float c = fn_8018D25C(h);
    R->m[0] = c;
    R->m[2] = -s;
    R->m[1] = z2;
    R->m[3] = z2;
    R->m[8] = c;
    R->m[4] = lbl_80364E38[0];
    R->m[6] = s;
    R->m[5] = z2;
    R->m[7] = z2;
    char* hook = F(char*, p, 0x154);
    F(Vec3f, hook, 0x34) = F(Vec3f, F(char*, p, 0), 0x34);
    fn_80205600(F(char*, p, 0x154), z2);
    fn_80205680(F(char*, p, 0x154), ang);
    fn_80205704(F(char*, p, 0x154), z2);
    Vec3f* hv = &F(Vec3f, F(char*, p, 0x154), 0x64);
    hv->x = z2; hv->z = z2; hv->y = z2;
    F(float, F(char*, p, 0x154), 0x534) = z2;
    fn_8020679C(F(char*, p, 0x154), lbl_803C63F4);
    fn_8023B8C8(F(char*, p, 0x154), 0x100, 0, 0, 0);
    char* h2 = F(char*, p, 0x154);
    char* r7 = 0;
    if (h2 != 0) r7 = h2 + 0x194;
    fn_801CA6EC(lbl_803D5340, 0x2000c, 0, F(char*, p, 0), r7);
    char* tg2 = F(char*, F(char*, p, 0), 0x5bc4);
    if (fn_80214620(tg2 + 0x70, 4) != 0) {
        int x = F(int, tg2, 0x84);
        F(float, tg2, 0x8c) = z2;
        if (x != 0) {
            F(float, tg2, 0x8c) = F(float, tg2, 0x88);
            F(Vec3f, tg2, 0x94) = F(Vec3f, tg2, 0x40);
            F32* d = (F32*)(tg2 + 0xa0);
            F32* sp = (F32*)(tg2 + 0x4c);
            for (int i = 0; i < 9; i++) d[i] = sp[i];
        }
    }
    char* tg3 = F(char*, F(char*, p, 0), 0x5bc4);
    char* a = fn_8021467C(tg3 + 0x70, 4);
    F(Vec3f, p, 0x1e8) = *fn_80217598(a);
    float sn2 = fn_8018D424(ang);
    float cs2 = fn_8018D25C(ang);
    Mtx33 L;
    L.m[0] = cs2;
    L.m[8] = cs2;
    L.m[2] = -sn2;
    L.m[1] = 0.0f;
    L.m[3] = 0.0f;
    L.m[5] = 0.0f;
    L.m[7] = 0.0f;
    L.m[6] = sn2;
    L.m[4] = 1.0f;
    float z3 = lbl_80364E28[0];
    Vec3f rv = lbl_803C63DC * L;
    Vec3f pos = F(Vec3f, F(char*, p, 0), 0x34) + rv;
    Vec3f offs = F(Vec3f, p, 0x1b4) * lbl_80364E3C[0];
    Vec3f A = pos - offs;
    fn_80217548(a, &A);
    fn_802174F8(a, &F(Vec3f, p, 0x1b4));
    fn_80217568(a, lbl_803D6148);
    F(int, p, 0x190) = fn_80293088(lbl_80364E20, p + 0x194, 0, 0, 0, 0, 0, 0, -1);
    Vec3f* c1 = fn_80217590(a);
    Vec3f* c2 = fn_80217588(a);
    Vec3f s2 = *c2 * lbl_80364E40[0];
    F(Vec3f, p, 0x194) = *c1 + s2;
    float deg = lbl_80406F88 * lbl_80364E44[0];
    F(float, p, 0x1d4) = ang;
    F(float, p, 0x1c4) = ang;
    F(float, p, 0x1c0) = z3;
    F(float, p, 0x1cc) = ang;
    F(float, p, 0x1c8) = z3;
    F(float, p, 0x1d0) = z3;
    F(float, p, 0x1d8) = z3;
    F(float, p, 0x1dc) = z3;
    F(float, p, 0x1e0) = deg;
    F(int, p, 0x4f4) = 0;
    F(int, p, 0x1a0) = 0;
    memset(p + 0x1f4, 0, 0x100);
    memset(p + 0x2f4, 0, 0x100);
    memset(p + 0x3f4, 0, 0x100);
    F(float, p, 0x504) = z3;
    F(float, p, 0x4f8) = z3;
    F(float, p, 0x4fc) = z3;
    F(float, p, 0x500) = z3;
}
