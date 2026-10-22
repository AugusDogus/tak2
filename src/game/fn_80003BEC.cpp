#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" float lbl_80344CC8[];   // 1.0f

// Bilinear sample of a float height grid: w = row stride, res = cells per unit, data at +0x14.
extern "C" float fn_80003BEC(char* g, float u, float v) {
    int w = F(int, g, 0x0);
    float res = (float)F(int, g, 0x4);
    float* d = F(float*, g, 0x14);
    float fx = u * res;
    float fy = v * res;
    int x0 = (int)fx;
    int y0 = (int)fy;
    int x1 = x0 + 1;
    int r0 = y0 * w;
    int r1 = (y0 + 1) * w;
    fx -= (float)x0;
    fy -= (float)y0;
    float one = lbl_80344CC8[0];
    float d10 = d[x1 + r0];
    float d00 = d[x0 + r0];
    float d11 = d[x1 + r1];
    float d01 = d[x0 + r1];
    return d00 * ((one - fx) * (one - fy)) + d10 * (fx * (one - fy)) + d11 * (fx * fy) + d01 * ((one - fx) * fy);
}
