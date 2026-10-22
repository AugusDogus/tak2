// ppcdiff-run: PPC_POKE=a1+0x758=0x66 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x758=3
// ppcdiff-run: PPC_POKE=a1+0x758=0x5f
// ppcdiff-run: PPC_POKE=a1+0x758=0x57 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x758=0x65 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x758=3 PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x758=0x55 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x758=0x56
// ppcdiff-run: PPC_POKE=a1+0x758=0x67 PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x758=0x67 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x758=4 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x758=0x65 PPC_FEWVALS=3 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x758=0x5f PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x758=4 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x758=0 PPC_FEWVALS=3 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x758=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x758=2 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x758=0x5e PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x758=1 PPC_FEWVALS=3 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x758=4
// ppcdiff-run: PPC_POKE=a1+0x758=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x758=1 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x758=0x57
// ppcdiff-run: PPC_POKE=a1+0x758=0x56 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x758=0x65 PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x758=0x56 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x758=0x5f PPC_FEWVALS=3 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x758=0x56 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x758=0x65 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x758=3 PPC_FEWVALS=3 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1 PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_803559C4[];
extern F32 lbl_803559C8[];
extern F32 lbl_803559CC[];
extern F32 lbl_803559D0[];
extern F32 lbl_803559D4[];
extern F32 lbl_803559D8[];
extern F32 lbl_803559DC[];
extern F32 lbl_803559E0[];
extern F32 lbl_803559E4[];
extern F32 lbl_803559E8[];
extern F32 lbl_803559EC[];
extern F32 lbl_803559F0[];
extern F32 lbl_803559F4[];
extern F32 lbl_803559F8[];
extern F32 lbl_803559FC[];
extern char lbl_80352620[];
extern char lbl_8034BB90[];
char* fn_801BB8D8(int);
char* fn_80099AD4(char*, int, Vec3f*, int);  // returns &lbl_80352620
char* fn_80099780(char*, char*, char*, char*, Vec3f*, int);  // returns &lbl_80352620
void fn_8009BF00(char*, Vec3f*, int, int, float);
float fn_8020CB98(float, float);
void fn_80206B40(char*, Vec3f*, int, float, float);
void fn_8020B5C8(char*, int);
void fn_802052A4(char*, float);
void fn_80205190(char*, float);
void fn_802053BC(char*, float);
void fn_801E4CF0(char*, float);
void fn_8009A874(char*, int);
}
#define K(n) lbl_803559##n[0]

// Death/impact effects of an object, chosen by its kind (+0x758): single burst (0x55), spawned
// effect objects at the object (0x57, 0x67, 0x65), and the random scatter loops (0x5e, 0x5f).
extern "C" void fn_8008F3E8(char* p) {
    switch (F(S32, p, 0x758)) {
    case 0x55: {
        Vec3f v(K(C4), K(C8), K(C4));
        fn_8009BF00(p + 0x34, &v, F(S32, p, 0x408), -1, K(CC));
        break;
    }
    case 0x57: {
        Vec3f v(K(C4), K(D0), K(C4));
        Vec3f q = F(Vec3f, p, 0x34);
        char* o = fn_80099AD4(fn_801BB8D8(0x648), 5, &q, F(S32, p, 0x408));
        F(Vec3f, o, 0x64) = v;
        break;
    }
    case 0x67: {
        Vec3f v(K(C4), K(D0), K(C4));
        Vec3f q = F(Vec3f, p, 0x34);
        char* o = fn_80099AD4(fn_801BB8D8(0x648), 0xd, &q, F(S32, p, 0x408));
        F(Vec3f, o, 0x64) = v;
        break;
    }
    case 0x5e: {
        Vec3f q = F(Vec3f, p, 0x34);
        q.y = F(F32, p, 0x38) + K(D8);
        Vec3f v(K(C4), K(D4), K(C4));
        for (int i = 0; i <= 3;) {
            float qx = q.x;
            q.x = qx + fn_8020CB98(K(DC), K(E0));
            float qz = q.z;
            q.z = qz + fn_8020CB98(K(DC), K(E0));
            fn_8020CB98(K(E4), K(D4));
            char* n = fn_80099780(lbl_80352620, lbl_80352620, lbl_8034BB90, lbl_8034BB90, &q, F(S32, p, 0x408));
            if (!n) return;
            i++;
            Vec3f w;
            w.x = fn_8020CB98(K(E8), K(EC));
            w.y = fn_8020CB98(K(E8), K(EC));
            w.z = fn_8020CB98(K(E8), K(EC));
            fn_80206B40(n, &w, 0, K(F0), K(C4));
            fn_8020B5C8(n, 1);
            fn_802052A4(n, K(E0));
        }
        break;
    }
    case 0x5f: {
        Vec3f q = F(Vec3f, p, 0x34);
        Vec3f v(K(C4), K(D4), K(C4));
        for (int i = 0; i <= 4; i++) {
            Vec3f q2 = q;
            char* o = fn_80099AD4(fn_801BB8D8(0x648), 0xa, &q2, F(S32, p, 0x408));
            if (!o) return;
            F(Vec3f, o, 0x64) = v;
            fn_8020B5C8(o, 1);
            fn_80205190(o, K(E0));
            fn_802052A4(o, K(E0));
            fn_802053BC(o, K(E0));
            fn_801E4CF0(o, K(D8));
            switch (i) {
            case 0: {
                float x = F(F32, p, 0x34);
                q.x = x + fn_8020CB98(K(D8), K(E8));
                v.y = v.y + fn_8020CB98(K(C4), K(F4));
                break;
            }
            case 1: {
                float x = F(F32, p, 0x34);
                q.x = x + fn_8020CB98(K(F8), K(D8));
                v.y = v.y + fn_8020CB98(K(C4), K(F4));
                break;
            }
            case 2: {
                q.x = F(F32, p, 0x34);
                float z = F(F32, p, 0x3c);
                q.z = z + fn_8020CB98(K(F8), K(D8));
                v.y = v.y + fn_8020CB98(K(C4), K(F4));
                break;
            }
            case 3: {
                float z = F(F32, p, 0x3c);
                q.z = z + fn_8020CB98(K(D8), K(E8));
                v.y = v.y + fn_8020CB98(K(C4), K(F4));
                break;
            }
            default:
                break;
            }
        }
        break;
    }
    case 0x65: {
        Vec3f v(K(C4), K(D4), K(C4));
        v.x = fn_8020CB98(K(E4), K(D4));
        v.z = fn_8020CB98(K(E4), K(D4));
        Vec3f q = F(Vec3f, p, 0x34);
        q.y = q.y + K(FC);
        Vec3f q2 = q;
        char* o = fn_80099AD4(fn_801BB8D8(0x648), 0xb, &q2, F(S32, p, 0x408));
        if (!o) return;
        F(Vec3f, o, 0x64) = v;
        fn_8009A874(o, 0);
        fn_802052A4(o, K(E0));
        fn_801E4CF0(o, K(D8));
        break;
    }
    default:
        break;
    }
}
