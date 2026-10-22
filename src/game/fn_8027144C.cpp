#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
#define F(T, p, off) PORT_F(T, p, off)
#define VEC_ONE 1.0f
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern F32 lbl_803D60DC[];      // the 8 corners of the tested box (3 floats each)
extern F32 lbl_80383184[];      // plane side threshold (0.0)
extern GP(char) lbl_803D6A44;   // culling statistics (+0x374 counts rejected boxes)
}

// Signed distance of corner i from the plane at pl (a, b, c, d).
static inline float Dist(int i, const char* pl) {
    Vec3f prod(lbl_803D60DC[i * 3] * F(float, pl, 0), lbl_803D60DC[i * 3 + 1] * F(float, pl, 4), lbl_803D60DC[i * 3 + 2] * F(float, pl, 8));
    return prod.Ref().Sum() + F(float, pl, 0xc);
}

// bit 1: some corner in front (dist > 0), bit 2: some corner behind; stops once both were seen.
static inline int Sides(const char* pl) {
    int r = 0;
    for (int i = 0; i < 8; i++) {
        if (OLe(Dist(i, pl), lbl_80383184[0])) r |= 2;
        else r |= 1;
        if (r == 3) break;
    }
    return r;
}

// True when all 8 corners are in front of the plane.
static inline int AllFront(const char* pl) {
    int i = 0;
    for (; i < 8; i++)
        if (OLe(Dist(i, pl), lbl_80383184[0])) break;
    return i == 8;
}

static inline int Reject() {
    char* st = lbl_803D6A44;
    if (st) F(int, st, 0x374) = F(int, st, 0x374) + 1;
    return 0;
}

// Frustum test of the box b (min xyz, max xyz) against the planes of f. With `out`, the first plane the box straddles is
// stored in out[0] (2, 1, 3, 4, 5, 6 for the planes at +0x90, 0x80, 0xa0, 0xb0, 0xc0, 0xd0; 0 when it is inside all of
// them) and only the later planes are still tested for rejection. Returns 0 when the box is outside, else 1.
extern "C" int fn_8027144C(char* f, char* b, char* out) {
    const char* P[6] = { f + 0x90, f + 0x80, f + 0xa0, f + 0xb0, f + 0xc0, f + 0xd0 };
    static const int code[6] = { 2, 1, 3, 4, 5, 6 };
    U32 w0 = F(U32, b, 0), w1 = F(U32, b, 4), w2 = F(U32, b, 8), w3 = F(U32, b, 0xc), w4 = F(U32, b, 0x10), w5 = F(U32, b, 0x14);
    U32* C = (U32*)lbl_803D60DC;
    C[0] = w0; C[1] = w1; C[2] = w2;
    C[3] = w0; C[4] = w1; C[5] = w5;
    C[6] = w0; C[7] = w4; C[8] = w2;
    C[9] = w0; C[10] = w4; C[11] = w5;
    C[12] = w3; C[13] = w1; C[14] = w2;
    C[15] = w3; C[16] = w1; C[17] = w5;
    C[18] = w3; C[19] = w4; C[20] = w2;
    C[21] = w3; C[22] = w4; C[23] = w5;
    if (F(int, f, 0x1d0) != 0)
        if (AllFront(f + 0xe0)) return Reject();
    int first = 0;
    if (F(unsigned char, f, 0x1cc) != 0) first = 1;   // the plane at +0x90 is skipped
    if (out != 0) {
        for (int k = first; k < 6; k++) {
            int r = Sides(P[k]);
            if (r == 1) return Reject();
            if (r == 3) {
                F(unsigned char, out, 0) = code[k];
                first = k + 1;
                goto rest;
            }
        }
        F(unsigned char, out, 0) = 0;
        return 1;
    } else {
        if (first == 0) {
            if (AllFront(P[0])) return Reject();
            first = 1;
        }
    }
rest:
    for (int k = first; k < 6; k++)
        if (AllFront(P[k])) return Reject();
    return 1;
}
