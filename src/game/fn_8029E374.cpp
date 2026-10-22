#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char lbl_803D6D1C[];              // shadow/light pass state (+0x10 object list)
extern Vec3f lbl_803D60DC[8];            // light frustum corners
extern S32 lbl_803D6C30;                 // debug draw flag
extern S32 lbl_803D6D44;
extern char lbl_80405838[];              // debug line colour
extern F32 lbl_80406F8C;               // radians -> degrees
int fn_8028B3F8(void);
int fn_802B1C34(int);
void fn_802B1D44(int);
void fn_802B1920(int, int);
void fn_802B1D28(int);
void fn_802992B4(int);
void fn_802993F8(int);
void fn_802B8C10(int, int, void*, int, int, int);   // in a3=1
void fn_802B22BC(int, int, int, int, int, int, int);
void fn_802B2524(int, int);
void fn_802B23A0(int);
void fn_802BA2C4(int);
void fn_802BA170(void);
void fn_802BFDA8(int, int, int, int);
void fn_802BFEB4(int, int, int);
void fn_802C00C0(int, int, int);
void fn_802C00A0(int);
float fn_8018D04C(float);                // tanf-like
void fn_8030E0C0(F32* m, float fov, float aspect, float ss, float st, float ts, float tt);   // out a1=12
void fn_802B97D8(F32*);
void fn_8020E6CC(char*, F32*);
void fn_80270A7C(char*, F32*);
void fn_802B5854(Vec3f*, Vec3f*, void*);
void fn_8029AB8C(int, char*, char*);
void fn_80299504(void);
void fn_8029939C(void);
void fn_802B256C(void);
void fn_802BA254(void);
void fn_802C00B0(int);
}

// Light-view pass: for every visible object of the list at lbl_803D6D1C+0x10 and each of its views
// set up the GX state, build the light perspective matrix from the object's radius, load it
// together with the view transform, optionally draw the frustum corners/edges, and render.
extern "C" void fn_8029E374(int arg) {
    char* G = lbl_803D6D1C;
    if (F(int, G, 0x24) == 0) return;
    if (F(int, G, 0x10) == 0) return;
    if (F(int, G, 0x30) == 0) return;
    if (fn_8028B3F8() == 0) return;
    F(int, G, 0x28) = 1;
    int saved = fn_802B1C34(9);
    fn_802B1D44(9);
    fn_802B1920(9, 0);
    fn_802B1D28(9);
    fn_802B1920(0x17, 0);
    fn_802B1D28(0x17);
    fn_802992B4(0);
    fn_802993F8(2);
    char* n = F(char*, G, 0x10);
    while (n) {
        char* cur = n;
        n = F(char*, n, 0);
        if (F(unsigned short, F(char*, cur, 4), 2) & 1) continue;
        for (int i = 0; i < F(int, cur, 0x18); ) {
            int off = i * 4;
            unsigned short id[8];
            fn_802B8C10(0, F(int, cur + 0x7c, off), id, 0, 0, 0);
            i++;
            fn_802B22BC(0, 1, id[0], 3, 0, 0, 1);
            fn_802B2524(0, 0);
            fn_802B2524(0, 1);
            fn_802B2524(0, 2);
            fn_802B2524(0, 3);
            fn_802B2524(0, 4);
            fn_802B2524(0, 5);
            fn_802B23A0(0);
            fn_802BA2C4(2);
            fn_802BA170();
            fn_802BFDA8(id[0], 0, 0, 0);
            fn_802BFEB4(id[0], 1, 0);
            fn_802C00C0(id[0], 0, 0);
            fn_802C00A0(-1);
            float r = F(float, F(char*, cur, 4), 0x5c);
            float t = fn_8018D04C((r + r) * 0.04f);
            float L[12];
            fn_8030E0C0(L, t * lbl_80406F8C, 1.0f, 0.5f, -0.5f, 0.5f, 0.5f);
            float P[16];
            P[0] = L[0]; P[4] = L[1]; P[8] = L[2]; P[12] = L[3];
            P[1] = L[4]; P[5] = L[5]; P[9] = L[6]; P[13] = L[7];
            P[2] = L[8]; P[6] = L[9]; P[10] = L[10]; P[14] = L[11];
            P[3] = 0.0f; P[7] = 0.0f; P[11] = 0.0f; P[15] = 1.0f;
            fn_802B97D8(P);
            fn_802B97D8((F32*)(F(char*, cur + 0x6c, off) + 0xc));
            float V[16];
            fn_8020E6CC(F(char*, cur + 0x6c, off) + 0xc, V);
            fn_80270A7C(F(char*, cur + 0x1c, off) + 4, V);
            if (lbl_803D6C30) {
                for (int j = 0; j < 8; j++) {
                    Vec3f v = F(Vec3f, F(char*, cur + 0x1c, off), 0x104 + j * 12);
                    lbl_803D60DC[j].x = v.x * V[0] + v.y * V[4] + v.z * V[8] + V[12];
                    lbl_803D60DC[j].y = v.x * V[1] + v.y * V[5] + v.z * V[9] + V[13];
                    lbl_803D60DC[j].z = v.x * V[2] + v.y * V[6] + v.z * V[10] + V[14];
                }
                fn_802B5854(&lbl_803D60DC[0], &lbl_803D60DC[1], lbl_80405838);
                fn_802B5854(&lbl_803D60DC[1], &lbl_803D60DC[2], lbl_80405838);
                fn_802B5854(&lbl_803D60DC[2], &lbl_803D60DC[3], lbl_80405838);
                fn_802B5854(&lbl_803D60DC[3], &lbl_803D60DC[0], lbl_80405838);
                fn_802B5854(&lbl_803D60DC[4], &lbl_803D60DC[5], lbl_80405838);
                fn_802B5854(&lbl_803D60DC[5], &lbl_803D60DC[6], lbl_80405838);
                fn_802B5854(&lbl_803D60DC[6], &lbl_803D60DC[7], lbl_80405838);
                fn_802B5854(&lbl_803D60DC[7], &lbl_803D60DC[4], lbl_80405838);
                fn_802B5854(&lbl_803D60DC[0], &lbl_803D60DC[4], lbl_80405838);
                fn_802B5854(&lbl_803D60DC[1], &lbl_803D60DC[5], lbl_80405838);
                fn_802B5854(&lbl_803D60DC[2], &lbl_803D60DC[6], lbl_80405838);
                fn_802B5854(&lbl_803D60DC[3], &lbl_803D60DC[7], lbl_80405838);
            }
            fn_8029AB8C(arg, F(char*, cur + 0x1c, off) + 4, F(char*, cur, 4));
            fn_802B23A0(0);
            fn_802BA2C4(2);
            fn_802BA254();
            fn_802B256C();
            fn_802C00B0(-1);
        }
    }
    fn_8029939C();
    fn_80299504();
    fn_802B1D44(9);
    fn_802B1920(9, saved);
    lbl_803D6D44 = 0;
}
