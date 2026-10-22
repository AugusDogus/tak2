#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int lbl_80406FD8;
extern "C" void fn_802C3CA0(char* o) {
    char* g = o + 0x5c;
    int mask = lbl_80406FD8;
    int sel = F(int, g, 0x1c);
    F(int, g, 0x30) = 0;
    sel = sel & mask;
    if (sel == 0x10) { float a = F(float, g, 0x24); float b = F(float, g, 0x28); F(float, g, 0x28) = a; F(float, g, 0x24) = b; }
    else if (sel == 0x20) { float a = F(float, g, 0x20); float b = F(float, g, 0x28); F(float, g, 0x28) = a; F(float, g, 0x20) = b; }
    float s = F(float, o, 0x84);
    float tx = F(float, o, 0x6c) * s;
    float ty = F(float, o, 0x70) * s;
    float tz = F(float, o, 0x74) * s;
    float wx = F(float, o, 0x60) + tx;
    float wz = F(float, o, 0x68) + tz;
    float wy = F(float, o, 0x64) + ty;
    F(float, o, 0x90) = wx;
    F(float, o, 0x98) = wz;
    F(float, o, 0x94) = wy;
}
