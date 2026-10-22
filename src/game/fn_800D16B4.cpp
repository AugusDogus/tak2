// ppcdiff-plain: off the kind switch is random; every steered run pins it// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_ARGS=f1=0.75 PPC_POKE=a1+0x824=0,a1+0x874=0,0x803C5E8C=0x10,0x803C5E90=0xff,a1+0xa38=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_ARGS=f1=0.75 PPC_POKE=a1+0x824=0,a1+0x874=1,0x803C5E8C=0x10,0x803C5E90=0xff,a1+0xa38=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_ARGS=f1=0.75 PPC_POKE=a1+0x824=0,a1+0x874=0,0x803C5E8C=0x10,0x803C5E90=0xff,a1+0xa38=0x91800000,0x91800000=0x10,0x91800824=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_ARGS=f1=0.75 PPC_POKE=a1+0x824=0,a1+0x874=1,0x803C5E8C=0x10,0x803C5E90=0xff,a1+0xa38=0x91800000,0x91800000=0x10,0x91800824=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_ARGS=f1=0.75 PPC_POKE=a1+0x824=0,a1+0x874=0,0x803C5E8C=0x10,0x803C5E90=0xff,a1+0xa38=0x91800000,0x91800000=0x10,0x91800824=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_ARGS=f1=0.75 PPC_POKE=a1+0x824=0,a1+0x874=1,0x803C5E8C=0x10,0x803C5E90=0xff,a1+0xa38=0x91800000,0x91800000=0x10,0x91800824=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_ARGS=f1=0.75 PPC_POKE=a1+0x824=1,a1+0x874=0,0x803C5E8C=0x10,0x803C5E90=0xff,a1+0xa38=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_ARGS=f1=0.75 PPC_POKE=a1+0x824=1,a1+0x874=0,0x803C5E8C=0x10,0x803C5E90=0xff,a1+0xa38=0x91800000,0x91800000=0x10,0x91800824=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_ARGS=f1=0.75 PPC_POKE=a1+0x824=1,a1+0x874=0,0x803C5E8C=0x10,0x803C5E90=0xff,a1+0xa38=0x91800000,0x91800000=0x10,0x91800824=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_ARGS=f1=0.75 PPC_POKE=a1+0x824=2,a1+0x874=0,0x803C5E8C=0x10,0x803C5E90=0xff,a1+0xa38=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_ARGS=f1=0.75 PPC_POKE=a1+0x824=2,a1+0x874=0,0x803C5E8C=0x10,0x803C5E90=0xff,a1+0xa38=0x91800000,0x91800000=0x10,0x91800824=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_ARGS=f1=0.75 PPC_POKE=a1+0x824=2,a1+0x874=0,0x803C5E8C=0x10,0x803C5E90=0xff,a1+0xa38=0x91800000,0x91800000=0x10,0x91800824=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_RANDDATA=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern char lbl_8034B96C[], lbl_8035CFCC[], lbl_8035CFE4[], lbl_8035CFF4[], lbl_8035D00C[], lbl_8035D024[], lbl_8035C058[], lbl_8035D03C[];
extern char lbl_8035D054[], lbl_8035D068[], lbl_8035D080[], lbl_80350010[], lbl_8035D098[], lbl_8035001C[], lbl_8035D0B4[], lbl_8035D0D0[];
extern char lbl_80350034[], lbl_8035D0EC[], lbl_80350028[], lbl_8035D108[], lbl_8035D124[], lbl_8035D13C[], lbl_80354E14[], lbl_8035D150[];
extern char lbl_8035CD68[], lbl_8035D164[], lbl_80354E18[], lbl_8035D178[], lbl_8035BB20[], lbl_8035BB28[];
extern F32 lbl_803D525C[];
extern S32 lbl_803C5E8C[];
extern char lbl_80405F88[];
void fn_8020D210(F32*, F32*, int, int, int);   // out a1=9 // in a2=3
int fn_8023B99C(char*, const char*);
void fn_8023BE98(F32*, char*, int);              // out a1=3
void fn_800D2EEC(char*, const char*, F32*, F32*);   // in a3=3 a4=3
void fn_800A09C4(char*, const char*);
float fn_801CDFCC(char*, float, float);
}

struct F3 { F32 a[3]; };
struct F9 { F32 a[9]; };
// off * M for a row-major 3x3 (rows of 3 floats).
static inline void Rot(F32* o, const F32* m, float x, float y, float z) {
    o[0] = x * m[0] + y * m[3] + z * m[6];
    o[1] = x * m[1] + y * m[4] + z * m[7];
    o[2] = x * m[2] + y * m[5] + z * m[8];
}
// Spawn one effect at a bone: pos = bone position, off = (x,y,z) rotated by m (+ the actor position when add).
static inline void Put(char* self, const char* bone, const char* eff, const F32* m, float x, float y, float z, bool add) {
    PORT_TEMP0(F3, tw); PORT_TEMP0(F3, pw); PORT_TEMP0(F3, ow); F32* tmp = tw.a; F32* pos = pw.a; F32* off = ow.a;
    fn_8023BE98(tmp, self, fn_8023B99C(self, bone));
    pos[0] = tmp[0]; pos[1] = tmp[1]; pos[2] = tmp[2];
    Rot(tmp, m, x, y, z);
    if (add) { tmp[0] = tmp[0] + F(float, self, 0x64); tmp[1] = tmp[1] + F(float, self, 0x68); tmp[2] = tmp[2] + F(float, self, 0x6c); }
    off[0] = tmp[0]; off[1] = tmp[1]; off[2] = tmp[2];
    fn_800D2EEC(self, eff, pos, off);
}
static inline void Flash(char* self, float add, const char* name) {
    F(float, F(char*, self, 0xa78), 8) = lbl_803D525C[8] + add;
    fn_800A09C4(F(char*, F(char*, self, 0xa78), 0), name);
}
#define EMIT(bone, eff, flash, x, y, z) do { Put(self, bone, eff, R, x, y, z, true); Flash(self, 1.5f, flash); } while (0)

// Tikimen dissolve effects: per body part spawns effect at the bone with an offset in the actor's frame, per kind (self[0x824]).
extern "C" void fn_800D16B4(char* self, float k) {
    PORT_TEMP0(F9, Mw);
    F32* M = Mw.a;
    char* par = F(char*, self, 0xa38);
    if (par != 0) {
        float v[3];
        v[0] = F(float, self, 0x34) - F(float, par, 0x34);
        v[2] = F(float, self, 0x3c) - F(float, par, 0x3c);
        v[1] = F(float, self, 0x38) - F(float, par, 0x38);
        PORT_TEMP0(F3, ww);
        F32* w = ww.a;
        w[0] = v[0]; w[1] = v[1]; w[2] = v[2];
        fn_8020D210(M, w, 2, 1, 1);
    } else {
        M[0] = 1.0f; M[1] = 0.0f; M[2] = 0.0f; M[3] = 0.0f; M[4] = 1.0f; M[5] = 0.0f; M[6] = 0.0f; M[7] = 0.0f; M[8] = 1.0f;
    }
    const F32* R = (const F32*)(self + 0x40);
    switch (F(int, self, 0x824)) {
    case 2:
        EMIT(lbl_8034B96C, lbl_8035CFCC, lbl_8035CFE4, 1.5f, 2.0f, -1.0f);
        EMIT(lbl_8034B96C, lbl_8035CFF4, lbl_8035CFE4, -1.5f, 2.0f, -1.5f);
        EMIT(lbl_8034B96C, lbl_8035D00C, lbl_8035CFE4, -2.5f, 1.0f, -1.0f);
        EMIT(lbl_8034B96C, lbl_8035D024, lbl_8035CFE4, 2.5f, 1.0f, -1.0f);
        break;
    case 1:
        EMIT(lbl_8035C058, lbl_8035D03C, lbl_8035D054, -1.0f, 6.0f, -5.0f);
        EMIT(lbl_8035C058, lbl_8035D068, lbl_8035D054, 3.0f, 4.0f, -5.0f);
        EMIT(lbl_8035C058, lbl_8035D080, lbl_8035D054, 3.0f, 6.0f, -5.5f);
        EMIT(lbl_80350010, lbl_8035D098, lbl_8035D054, 3.25f, 4.5f, -3.25f);
        EMIT(lbl_80350010, lbl_8035D0B4, lbl_8035D054, -3.25f, 4.5f, -3.25f);
        EMIT(lbl_8035001C, lbl_8035D0D0, lbl_8035D054, -2.25f, 5.5f, -3.25f);
        EMIT(lbl_8035001C, lbl_8035D0EC, lbl_8035D054, 2.25f, 5.5f, -3.25f);
        EMIT(lbl_80350034, lbl_8035D108, lbl_8035D054, -2.25f, 4.5f, -5.25f);
        EMIT(lbl_80350028, lbl_8035D124, lbl_8035D054, 2.25f, 4.5f, -5.25f);
        break;
    case 0: {
        char* p = F(char*, self, 0xa38);
        if (p != 0 && (F(int, p, 0) & lbl_803C5E8C[1]) == lbl_803C5E8C[0] && F(int, p, 0x824) == 1) k = 1.5f;
        float k2 = k + k;
        float k4 = k * 4.0f;
        Put(self, lbl_8034B96C, lbl_8035D13C, M, 0.0f, k4, k, false);
        F(float, F(char*, self, 0xa78), 8) = lbl_803D525C[8] + 1.5f;
        Put(self, lbl_80354E14, lbl_8035D150, M, 0.0f, k * 5.0f, k2, false);
        F(float, F(char*, self, 0xa78), 8) = lbl_803D525C[8] + 2.0f;
        { PORT_TEMP0(F3, tw); PORT_TEMP0(F3, pw); PORT_TEMP0(F3, ow); F32* tmp = tw.a; F32* pos = pw.a; F32* off = ow.a;
          fn_8023BE98(tmp, self, fn_8023B99C(self, lbl_8035CD68));
          pos[0] = tmp[0]; pos[1] = tmp[1]; pos[2] = tmp[2];
          float y = k * 3.0f;
          float r = fn_801CDFCC(lbl_80405F88, -1.0f, 1.0f);
          Rot(tmp, M, r * k, y, k);
          off[0] = tmp[0]; off[1] = tmp[1]; off[2] = tmp[2];
          fn_800D2EEC(self, lbl_8035D164, pos, off); }
        F(float, F(char*, self, 0xa78), 8) = lbl_803D525C[8] + 2.0f;
        { PORT_TEMP0(F3, tw); PORT_TEMP0(F3, pw); PORT_TEMP0(F3, ow); F32* tmp = tw.a; F32* pos = pw.a; F32* off = ow.a;
          fn_8023BE98(tmp, self, fn_8023B99C(self, lbl_80354E18));
          pos[0] = tmp[0]; pos[1] = tmp[1]; pos[2] = tmp[2];
          float r = fn_801CDFCC(lbl_80405F88, -1.0f, 1.0f);
          Rot(tmp, M, r * k, k2, 0.0f);
          off[0] = tmp[0]; off[1] = tmp[1]; off[2] = tmp[2];
          fn_800D2EEC(self, lbl_8035D178, pos, off); }
        F(float, F(char*, self, 0xa78), 8) = lbl_803D525C[8] + 1.5f;
        if (F(int, self, 0x874) != 0) {
            PORT_TEMP0(F3, tw); PORT_TEMP0(F3, pw); PORT_TEMP0(F3, ow); F32* tmp = tw.a; F32* pos = pw.a; F32* off = ow.a;
            fn_8023BE98(tmp, self, fn_8023B99C(self, lbl_8035BB20));
            pos[0] = tmp[0]; pos[1] = tmp[1]; pos[2] = tmp[2];
            float r = fn_801CDFCC(lbl_80405F88, -1.0f, 1.0f);
            Rot(tmp, M, r * k, k4, k * 0.5f);
            off[0] = tmp[0]; off[1] = tmp[1]; off[2] = tmp[2];
            fn_800D2EEC(self, lbl_8035BB28, pos, off);
        }
        break; }
    }
}
