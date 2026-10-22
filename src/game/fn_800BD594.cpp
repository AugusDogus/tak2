// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_CMPVALS=1
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_FEWVALS=3
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_CMPVALS=1 PPC_FEWVALS=3
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_RANDDATA=1 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern const float lbl_8035C33C[], lbl_8035C340[], lbl_8035C344[], lbl_8035C348[], lbl_8035C34C[], lbl_8035C350[], lbl_8035C354[],
    lbl_8035C358[], lbl_8035C35C[], lbl_8035C360[], lbl_8035C364[], lbl_8035C368[], lbl_8035C36C[], lbl_8035C370[],
    lbl_8035C374[], lbl_8035C378[], lbl_8035C37C[], lbl_8035C380[], lbl_8035C384[], lbl_8035C388[];
extern const float lbl_803D527C[];
extern float lbl_80406F88;   // degrees -> radians
extern char lbl_8035C1E0[], lbl_8035C314[], lbl_8035C328[];
char* fn_80293088(const char*, Vec3f*, int, Vec3f*, int, int, int, int, int);
int fn_80294BF0(char*);
void fn_801C0E70(char*);
int fn_801C0BD0(char*, char*, char*, float, float);
int fn_8023B8C8(char*, int, int, int, int);
void fn_8020B34C(char*);
void fn_800B6808(char*, int);
void fn_800B65C8(char*, int);
int fn_800D6D68(char*, float);
void fn_800D7AF4(char*, float, float, float, float);
void fn_801E4CF0(char*, float);
void fn_8010F408(char*, const Vec3f&, float);   // r4 = the target vector v (r30 in the original)
void fn_8010F474(char*, Vec3f*, float);
void fn_800D6CE4(char*);
void fn_800D7150(char*);
float fn_800D6CFC(char*);
void fn_800D6D10(char*, float, float, float);
void fn_800D6D30(char*, float, float, float);
void fn_800D6D54(char*, float, float);
void fn_801E8AE8(char*, float);
void fn_800B5FAC(char*);
float fabsf(float);
}

// Thrown-object state machine (p+0x934: 0 launch, 1 fly, 3 hold, 5 burst); sets p+0x960 when it is done.
extern "C" void fn_800BD594(char* p) {
    if (F(int, p, 0x960) != 0) return;
    F(float, p, 0xa30) = F(float, p, 0x91c);
    F(int, p, 0xa28) = 1;
    switch (F(int, p, 0x934)) {
    case 0: {
        float zero = lbl_8035C33C[0];
        F(int, p, 0x944) = 0;
        F(int, p, 0xa20) = 0;
        F(int, p, 0xa24) = 0;
        F(float, p, 0xa2c) = zero;
        F(float, p, 0xa34) = zero;
        if (F(int, p, 0x8dc) == 0) {
            F(char*, p, 0x8dc) = fn_80293088(lbl_8035C1E0, &F(Vec3f, p, 0x34), 0, 0, 0, 0, 0, 0, -1);
            fn_801C0E70(p + 0x8e8);
            fn_801C0BD0(lbl_8035C314, p, p + 0x8e8, zero, zero);
            fn_801C0E70(p + 0x8ec);
            fn_801C0BD0(lbl_8035C328, p, p + 0x8ec, zero, zero);
        }
        fn_8023B8C8(p, 0xa00, 0, 0, 0);
        F(int, p, 0x250) = 1;
        F(int, p, 0x24c) = 1;
        fn_8020B34C(p);
        fn_800B6808(p, 3);
        F(int, p, 0x960) = 1;
        F(float, p, 0x964) = lbl_803D527C[0];
        break;
    }
    case 3:
        if (fn_800D6D68(p, lbl_8035C340[0]) != 0) {
            fn_800D7AF4(p, lbl_8035C344[0], lbl_8035C348[0], lbl_8035C344[0], lbl_8035C34C[0]);
            fn_801E4CF0(p, lbl_8035C350[0]);
            fn_800B6808(p, 1);
            F(int, p, 0x24c) = 0;
        } else if (F(int, p, 0x944) != 0) {
            F(int, p, 0x944) = 0;
            Vec3f v = Vec3f(lbl_8035C33C[0], lbl_8035C33C[0], lbl_8035C33C[0]);
            v.x = lbl_8035C354[0];
            v.y = 1.0f;
            Vec3f w = v * F(Mtx33, p, 0x40);
            v = w;
            w = v + F(Vec3f, p, 0x90c);
            v = w;
            char* g = F(char*, p, 0x908);
            fn_8010F408(g, v, v.y + lbl_8035C358[0]);
            fn_8010F474(g, &v, lbl_8035C35C[0]);
            if (F(int, g, 0x32c) == 0xb) F(int, g, 0x32c) = 0xc;
        }
        break;
    case 1: {
        if (F(int, p, 0x7e4) == 0) fn_800D6CE4(p);
        float t = F(float, p, 0x918);
        float a = F(float, p, 0x848);
        if (t > a + lbl_8035C360[0]) {
            fn_800B6808(p, 5);
        } else if (t > a) {
            fn_800D7150(p);
            if (F(int, p, 0x894) <= 2) {
                fn_800B6808(p, 5);
                break;
            }
            float lim = lbl_80406F88 * lbl_8035C364[0];
            float ang = fabsf(F(float, p, 0x920));
            F(float, p, 0xa34) = lbl_8035C34C[0];
            if (!(ang >= lim)) fn_800D6D10(p, lbl_8035C368[0], lbl_8035C350[0], fn_800D6CFC(p));
            else fn_800D6D30(p, lbl_8035C358[0], lbl_8035C340[0], fn_800D6CFC(p));
        } else if (t > F(float, p, 0x840)) {
            float lim = lbl_80406F88 * lbl_8035C364[0];
            float ang = fabsf(F(float, p, 0x920));
            if (!(ang >= lim)) fn_800D6D10(p, lbl_8035C36C[0], lbl_8035C350[0], fn_800D6CFC(p));
            else fn_800D6D30(p, lbl_8035C358[0], lbl_8035C35C[0], fn_800D6CFC(p));
            fn_800D6D54(p, lbl_8035C35C[0], lbl_8035C370[0]);
        } else if (t > F(float, p, 0x850)) {
            float lim = lbl_80406F88 * lbl_8035C364[0];
            float ang = fabsf(F(float, p, 0x920));
            if (!(ang >= lim)) fn_800D6D10(p, lbl_8035C374[0], lbl_8035C378[0], fn_800D6CFC(p));
            else fn_800D6D30(p, lbl_8035C368[0], lbl_8035C35C[0], fn_800D6CFC(p));
            fn_800D6D54(p, lbl_8035C35C[0], lbl_8035C374[0]);
        } else {
            float lim = lbl_80406F88 * lbl_8035C37C[0];
            float ang = fabsf(F(float, p, 0x920));
            if (ang > lim) {
                fn_800D6D10(p, lbl_8035C374[0], lbl_8035C340[0], fn_800D6CFC(p));
                F(float, p, 0xa34) = lbl_8035C380[0];
            } else {
                fn_800B65C8(p, 3);
            }
        }
        if (F(float, p, 0x68) > lbl_8035C350[0]) F(float, p, 0x534) = lbl_8035C384[0];
        break;
    }
    case 5: {
        fn_800D7AF4(p, lbl_8035C344[0], lbl_8035C358[0], lbl_8035C344[0], lbl_8035C388[0]);
        F(int, p, 0xa20) = 0;
        F(int, p, 0xa24) = 0;
        F(float, p, 0x534) = lbl_8035C384[0];
        fn_801E8AE8(p, lbl_8035C33C[0]);
        fn_801C0E70(p + 0x8e8);
        fn_801C0E70(p + 0x8ec);
        if (F(int, p, 0x8dc) != 0) {
            fn_80294BF0(F(char*, p, 0x8dc));
            F(int, p, 0x8dc) = 0;
        }
        F(Vec3f, p, 0xa90) = F(Vec3f, p, 0x34);
        fn_800B5FAC(p);
        fn_8023B8C8(p, 0xc00, 0, 0, 0);
        fn_800B65C8(p, 2);
        F(int, p, 0x960) = 1;
        F(float, p, 0x964) = lbl_803D527C[0];
        break;
    }
    default:
        break;
    }
}
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x7e4=1,a1+0x848=0x41200000,a1+0x840=0x40a00000,a1+0x918=0x42c80000,a1+0x894=5,a1+0x920=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x7e4=1,a1+0x848=0x41200000,a1+0x840=0x40a00000,a1+0x918=0x42c80000,a1+0x894=5,a1+0x920=0x40490fdb PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x7e4=1,a1+0x848=0x41200000,a1+0x840=0x40a00000,a1+0x918=0x41300000,a1+0x894=5,a1+0x920=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x7e4=1,a1+0x848=0x41200000,a1+0x840=0x40a00000,a1+0x918=0x41300000,a1+0x894=5,a1+0x920=0x40490fdb PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x7e4=1,a1+0x848=0x41200000,a1+0x840=0x40a00000,a1+0x918=0x40e00000,a1+0x894=5,a1+0x920=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x7e4=1,a1+0x848=0x41200000,a1+0x840=0x40a00000,a1+0x918=0x40e00000,a1+0x894=5,a1+0x920=0x40490fdb PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x7e4=1,a1+0x848=0x41200000,a1+0x840=0x40a00000,a1+0x918=0x40000000,a1+0x894=5,a1+0x920=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x7e4=1,a1+0x848=0x41200000,a1+0x840=0x40a00000,a1+0x918=0x40000000,a1+0x894=5,a1+0x920=0x40490fdb PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x7e4=1,a1+0x848=0x41200000,a1+0x840=0x40a00000,a1+0x918=0x41300000,a1+0x894=1
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x7e4=1,a1+0x848=0x41200000,a1+0x840=0x40a00000,a1+0x7e4=0,a1+0x918=0x40000000
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=3,a1+0x944=1,a1+0x908=0x92600000,0x9260032c=0xb PPC_RET=fn_800D6D68=0
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=3,a1+0x944=1,a1+0x908=0x92600000,0x9260032c=0x3 PPC_RET=fn_800D6D68=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=3,a1+0x944=0 PPC_RET=fn_800D6D68=0
