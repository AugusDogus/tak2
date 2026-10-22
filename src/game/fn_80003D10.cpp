#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" float lbl_80344CD8[];   // 1.0f

// Bilinear sample of a byte grid (w = row stride, res = cells per unit, data at +0x14),
// result truncated to a byte.
extern "C" unsigned char fn_80003D10(char* g, float u, float v) {
    float res = (float)F(int, g, 0x4);
    unsigned char* d = F(unsigned char*, g, 0x14);
    int w = F(int, g, 0x0);
    float fx = u * res;
    float fy = v * res;
    int x0 = (int)fx;
    int y0 = (int)fy;
    int x1 = x0 + 1;
    int r0 = y0 * w;
    int r1 = (y0 + 1) * w;
    fx -= (float)x0;
    fy -= (float)y0;
    float one = lbl_80344CD8[0];
    int d00 = d[x0 + r0];
    int d10 = d[x1 + r0];
    int d11 = d[x1 + r1];
    int d01 = d[x0 + r1];
    return (int)((float)d00 * ((one - fx) * (one - fy)) + (float)d10 * (fx * (one - fy))
               + (float)d11 * (fx * fy) + (float)d01 * ((one - fx) * fy));
}
