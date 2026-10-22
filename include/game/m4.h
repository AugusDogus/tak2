#ifndef GAME_M4_H
#define GAME_M4_H
// 4x4 affine matrix with the engine's row layout (rows of 4 floats, translation in row 3) and
// the affine product used by the skeleton code (fn_80241E34): X = B * N for the 3x3 blocks, plus
// N's translation in the last row; the w column is `zero`, X[3][3] is `one`.
struct M4 { float m[4][4]; };

static inline void MulAffine(M4& X, const M4& B, const M4& N, float zero, float one) {
    X.m[0][0] = B.m[0][0] * N.m[0][0] + B.m[0][1] * N.m[1][0] + B.m[0][2] * N.m[2][0];
    X.m[0][1] = B.m[0][0] * N.m[0][1] + B.m[0][1] * N.m[1][1] + B.m[0][2] * N.m[2][1];
    X.m[0][2] = B.m[0][0] * N.m[0][2] + B.m[0][1] * N.m[1][2] + B.m[0][2] * N.m[2][2];
    X.m[1][0] = B.m[1][0] * N.m[0][0] + B.m[1][1] * N.m[1][0] + B.m[1][2] * N.m[2][0];
    X.m[1][1] = B.m[1][0] * N.m[0][1] + B.m[1][1] * N.m[1][1] + B.m[1][2] * N.m[2][1];
    X.m[1][2] = B.m[1][0] * N.m[0][2] + B.m[1][1] * N.m[1][2] + B.m[1][2] * N.m[2][2];
    X.m[2][0] = B.m[2][0] * N.m[0][0] + B.m[2][1] * N.m[1][0] + B.m[2][2] * N.m[2][0];
    X.m[2][1] = B.m[2][0] * N.m[0][1] + B.m[2][1] * N.m[1][1] + B.m[2][2] * N.m[2][1];
    X.m[2][2] = B.m[2][0] * N.m[0][2] + B.m[2][1] * N.m[1][2] + B.m[2][2] * N.m[2][2];
    X.m[3][0] = B.m[3][0] * N.m[0][0] + B.m[3][1] * N.m[1][0] + B.m[3][2] * N.m[2][0] + N.m[3][0];
    X.m[3][1] = B.m[3][0] * N.m[0][1] + B.m[3][1] * N.m[1][1] + B.m[3][2] * N.m[2][1] + N.m[3][1];
    X.m[3][2] = B.m[3][0] * N.m[0][2] + B.m[3][1] * N.m[1][2] + B.m[3][2] * N.m[2][2] + N.m[3][2];
    X.m[0][3] = zero;
    X.m[1][3] = zero;
    X.m[2][3] = zero;
    X.m[3][3] = one;
}
#endif
