extern "C" {
extern const float lbl_80384384[];
extern const float lbl_80384388[];
float* fn_802AE24C(char*);
void fn_8000FBA0(char*, float*);
}
extern "C" void fn_802AF788(char* o, char* p)
{
    float* m = fn_802AE24C(o);
    float* b = *(float**)(o + 0xd8);
    float r[16];
    for (int i = 0; i < 4; i++) {
        float* bi = b + i * 4;
        float* ri = r + i * 4;
        ri[0] = bi[0] * m[0] + bi[1] * m[4] + bi[2] * m[8];
        ri[1] = bi[0] * m[1] + bi[1] * m[5] + bi[2] * m[9];
        ri[2] = bi[0] * m[2] + bi[1] * m[6] + bi[2] * m[10];
        if (i == 3) {
            ri[0] += m[12];
            ri[1] += m[13];
            ri[2] += m[14];
        }
        ri[3] = lbl_80384384[0];
    }
    r[15] = lbl_80384388[0];
    fn_8000FBA0(p, r);
}
