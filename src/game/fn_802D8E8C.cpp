#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const float lbl_80385478[], lbl_8038547C[], lbl_80385480[], lbl_80385490[], lbl_80385494[], lbl_80385498[];
extern float lbl_80406F88[1];
float fn_8018D424(float);
float fn_8018D25C(float);
}
extern "C" void fn_802D8E8C(char* o, int n, char* out, float f1, float f2, float f3, float f4)
{
    float zero = lbl_80385478[0];
    float v[3];
    v[0] = zero;
    v[1] = zero;
    v[2] = zero;
    float base[2];
    float c = (f2 - f1) * lbl_80385480[0] + f1;
    v[0] = lbl_8038547C[0];
    base[0] = c;
    base[1] = f4;
    for (int i = 0; i < n; i++) {
        float ang = (float)i * lbl_80385490[0];
        float a = (F(float, o, 0x10) + ang) * lbl_80406F88[0];
        float s = fn_8018D424(a);
        float cc = fn_8018D25C(a);
        float ang2 = ang + lbl_80385498[0];
        float qx = v[0] * cc + v[1] * -s;
        float qy = v[0] * s + v[1] * cc;
        float p1x = F(float, o, 8) * qx + base[0];
        float p1y = F(float, o, 8) * qy + base[1];
        float p2x = F(float, o, 4) * qx + base[0];
        float p2y = F(float, o, 4) * qy + base[1];
        F(float, out, 0x68) = p2y;
        F(float, out, 4) = p1x;
        F(float, out, 8) = p1y;
        F(float, out, 0x64) = p2x;
        float a2 = (F(float, o, 0x10) + ang2) * lbl_80406F88[0];
        float s2 = fn_8018D424(a2);
        float c2 = fn_8018D25C(a2);
        float qx2 = v[0] * c2 + v[1] * -s2;
        float qy2 = v[0] * s2 + v[1] * c2;
        float r1x = F(float, o, 8) * qx2 + base[0];
        float r1y = F(float, o, 8) * qy2 + base[1];
        float r2x = F(float, o, 4) * qx2 + base[0];
        float r2y = F(float, o, 4) * qy2 + base[1];
        F(float, out, 0x48) = r2y;
        F(float, out, 0x24) = r1x;
        F(float, out, 0x28) = r1y;
        F(float, out, 0x44) = r2x;
        out += 0x9c;
    }
}
