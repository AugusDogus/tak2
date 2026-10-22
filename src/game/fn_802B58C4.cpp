extern "C" {
extern float lbl_80406F68[];
extern float lbl_80406F70[];
extern float lbl_80384808[];
extern float lbl_8038480C[];
extern float lbl_80384810[];
extern char lbl_803DA624[];
float fn_8018D424(float);
float fn_8018D25C(float);
void fn_8000FBA0(float* dst, float* src);
void fn_8020EF38(float* m, char* pts, float* out, int n);
void fn_802B5854(float* a, float* b, void* c);
}
extern "C" void fn_802B58C4(float* o, float s, void* arg)
{
    float C[36];
    float B[16];
    float D[16];
    float A[16];
    B[0] = s; B[1] = lbl_8038480C[0]; B[2] = lbl_8038480C[0]; B[3] = lbl_8038480C[0];
    B[4] = lbl_8038480C[0]; B[5] = s; B[6] = lbl_8038480C[0]; B[7] = lbl_8038480C[0];
    B[8] = lbl_8038480C[0]; B[9] = lbl_8038480C[0]; B[10] = s; B[11] = lbl_8038480C[0];
    B[12] = lbl_8038480C[0]; B[13] = lbl_8038480C[0]; B[14] = lbl_8038480C[0]; B[15] = lbl_80384810[0];
    for (int i = 0; i <= 6;) {
        float z = lbl_8038480C[0];
        float one = lbl_80384810[0];
        if (i >= 0 && i <= 5) {
            float a = lbl_80406F68[0] * (float)i;
            a = a * lbl_80384808[0];
            float sn = fn_8018D424(a);
            float cs = fn_8018D25C(a);
            A[0] = cs;
            A[2] = -sn;
            A[8] = sn;
            A[10] = cs;
            A[1] = z; A[3] = z; A[4] = z; A[5] = one; A[6] = z; A[7] = z; A[9] = z;
        } else if (i == 6) {
            float a = lbl_80406F70[0];
            float sn = fn_8018D424(a);
            float cs = fn_8018D25C(a);
            A[0] = one;
            A[10] = cs;
            A[9] = -sn;
            A[1] = z; A[2] = z; A[3] = z; A[4] = z;
            A[5] = cs; A[6] = sn; A[7] = z; A[8] = z;
        }
        if (i >= 0 && i <= 6) {
            A[11] = z; A[12] = z; A[13] = z; A[14] = z; A[15] = one;
        }
        for (int r = 0; r < 3; r++)
            for (int c = 0; c < 3; c++) {
                float t = A[r * 4 + 1] * B[4 + c];
                t = A[r * 4] * B[c] + t;
                D[r * 4 + c] = A[r * 4 + 2] * B[8 + c] + t;
            }
        D[3] = z; D[7] = z; D[11] = z;
        for (int c = 0; c < 3; c++) {
            float t = A[13] * B[4 + c];
            t = A[12] * B[c] + t;
            t = A[14] * B[8 + c] + t;
            D[12 + c] = t + B[12 + c];
        }
        D[15] = one;
        i = i + 1;
        fn_8000FBA0(A, D);
        A[12] = o[0]; A[13] = o[1]; A[14] = o[2];
        fn_8020EF38(A, lbl_803DA624, C, 12);
        float* p = C;
        float* q = C + 3;
        do {
            fn_802B5854(p, q, arg);
            p += 3;
            q += 3;
        } while (p <= C + 30);
        fn_802B5854(C + 33, C, arg);
    }
}
