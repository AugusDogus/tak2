// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
struct M4 { float m[16]; };
extern "C" float lbl_8038435C[]; // 0
extern "C" float lbl_80384360[]; // 1
static inline float Dot(const F32* a, const F32* b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }
extern "C" void fn_802AE88C(char* o, M4* out)
{
    char* par = *(GP(char)*)(o + 0xc0);
    if (par) {
        const F32* p = *(GP(F32)*)(par + 0xd8);
        const F32* a = *(GP(F32)*)(o + 0xd8);
        M4 r;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++)
                r.m[i * 4 + j] = Dot(a + i * 4, p + j * 4);
            r.m[i * 4 + 3] = lbl_8038435C[0];
        }
        float d0 = a[12] - p[12];
        float d1 = a[13] - p[13];
        float d2 = a[14] - p[14];
        for (int j = 0; j < 3; j++)
            r.m[12 + j] = d0 * p[j * 4] + d1 * p[j * 4 + 1] + d2 * p[j * 4 + 2];
        r.m[15] = lbl_80384360[0];
        *out = r;
    } else {
        *out = **(GP(M4)*)(o + 0xd8);
    }
}
