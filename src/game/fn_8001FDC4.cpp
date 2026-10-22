#include "port/types.h"
// ppcdiff-sweep: poke=0x923000f4 PPC_RET=fn_802AB650=0 PPC_POKE=0x80404EDC=0x92300000,0x80404F64=0x92400000,0x924003e4=2,0x924003dc=0x92500000
// ppcdiff-run: PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404F64;
extern GP(char) lbl_80404EDC;
int fn_802AB650(void*, void*);
}
struct Mtx44 { F32 m[4][4]; };
extern "C" void fn_8000FBA0(Mtx44* dst, Mtx44* src);   // in a2=16f
struct Globals { char pad[0x3dc]; GP(char) players[2]; U32 count; char* Get(unsigned i) { return i < count ? players[i] : 0; } };

static inline void MulAffine(Mtx44& r, const Mtx44& a, const Mtx44& b) {
    { float a0 = a.m[0][0], a1 = a.m[0][1], a2 = a.m[0][2];
      r.m[0][0] = a0 * b.m[0][0] + a1 * b.m[1][0] + a2 * b.m[2][0];
      r.m[0][1] = a0 * b.m[0][1] + a1 * b.m[1][1] + a2 * b.m[2][1];
      r.m[0][2] = a0 * b.m[0][2] + a1 * b.m[1][2] + a2 * b.m[2][2];
      r.m[0][3] = 0.0f; }
    { float a0 = a.m[1][0], a1 = a.m[1][1], a2 = a.m[1][2];
      r.m[1][0] = a0 * b.m[0][0] + a1 * b.m[1][0] + a2 * b.m[2][0];
      r.m[1][1] = a0 * b.m[0][1] + a1 * b.m[1][1] + a2 * b.m[2][1];
      r.m[1][2] = a0 * b.m[0][2] + a1 * b.m[1][2] + a2 * b.m[2][2];
      r.m[1][3] = 0.0f; }
    { float a0 = a.m[2][0], a1 = a.m[2][1], a2 = a.m[2][2];
      r.m[2][0] = a0 * b.m[0][0] + a1 * b.m[1][0] + a2 * b.m[2][0];
      r.m[2][1] = a0 * b.m[0][1] + a1 * b.m[1][1] + a2 * b.m[2][1];
      r.m[2][2] = a0 * b.m[0][2] + a1 * b.m[1][2] + a2 * b.m[2][2];
      r.m[2][3] = 0.0f; }
    { float a0 = a.m[3][0], a1 = a.m[3][1], a2 = a.m[3][2];
      r.m[3][0] = a0 * b.m[0][0] + a1 * b.m[1][0] + a2 * b.m[2][0] + b.m[3][0];
      r.m[3][1] = a0 * b.m[0][1] + a1 * b.m[1][1] + a2 * b.m[2][1] + b.m[3][1];
      r.m[3][2] = a0 * b.m[0][2] + a1 * b.m[1][2] + a2 * b.m[2][2] + b.m[3][2];
      r.m[3][3] = 1.0f; }
}

static inline void Scale(Mtx44& S, float s) {
    S.m[0][0] = s; S.m[0][1] = 0.0f; S.m[0][2] = 0.0f; S.m[0][3] = 0.0f;
    S.m[1][0] = 0.0f; S.m[1][1] = s; S.m[1][2] = 0.0f; S.m[1][3] = 0.0f;
    S.m[2][0] = 0.0f; S.m[2][1] = 0.0f; S.m[2][2] = s; S.m[2][3] = 0.0f;
    S.m[3][0] = 0.0f; S.m[3][1] = 0.0f; S.m[3][2] = 0.0f; S.m[3][3] = 1.0f;
}

// Scale the player's model matrix (+0x80 -> +0x10) by s.
static inline void ScaleModel(char* p, float s) {
    Mtx44 S;
    Scale(S, s);
    Mtx44& M = F(Mtx44, F(char*, p, 0x80), 0x10);
    Mtx44 R;
    MulAffine(R, S, M);
    fn_8000FBA0(&M, &R);
}

// Script (player): rescale the player's model for its current animal form (+0xf4[i]).
extern "C" void fn_8001FDC4(char* a, void* b) {
    unsigned i = fn_802AB650(a, b);
    char* p = ((Globals*)lbl_80404F64)->Get(i);
    switch (((S32*)(lbl_80404EDC + 0xf4))[i]) {
    case 3: ScaleModel(p, 0.8f); break;
    case 2: ScaleModel(p, 1.2f); break;
    case 4: ScaleModel(p, 1.1f); break;
    case 5: ScaleModel(p, 1.1f); break;
    case 6: ScaleModel(p, 1.1f); break;
    case 7: ScaleModel(p, 0.7f); break;
    case 8: ScaleModel(p, 0.8f); break;
    }
}
