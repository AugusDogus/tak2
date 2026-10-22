#define F(T, p, off) (*(T*)((char*)(p) + (off)))
union Bits {
    float f;
    int i;
    unsigned char b[4];
};
static inline float SwapF(float v)
{
    Bits a;
    Bits r;
    a.f = v;
    r.b[0] = a.b[3];
    r.b[1] = a.b[2];
    r.b[2] = a.b[1];
    r.b[3] = a.b[0];
    return r.f;
}
static inline int SwapI(int v)
{
    Bits a;
    Bits r;
    a.i = v;
    r.b[0] = a.b[3];
    r.b[1] = a.b[2];
    r.b[2] = a.b[1];
    r.b[3] = a.b[0];
    return r.i;
}
extern "C" void fn_80231084(char* o)
{
    if (SwapI(F(int, o, 0)) != 2)
        return;
    unsigned short h = F(unsigned short, o, 0x58);
    F(unsigned short, o, 0x58) = (unsigned short)((h << 8) | (h >> 8));
    static const unsigned char offs1[] = { 0x4c, 0x50, 0x54, 0x28, 0x2c, 0x30, 0x34, 0x38, 0x3c, 0x40, 0x44, 0x48 };
    for (int i = 0; i < 12; i++)
        F(float, o, offs1[i]) = SwapF(F(float, o, offs1[i]));
    F(int, o, 0) = SwapI(F(int, o, 0));
    static const unsigned char offs2[] = { 4, 8, 0xc, 0x10, 0x14, 0x18 };
    for (int i = 0; i < 6; i++)
        F(float, o, offs2[i]) = SwapF(F(float, o, offs2[i]));
    F(char*, o, 0x24) = o + 0x4c;
    F(char*, o, 0x20) = o + 0x28;
    F(float, o, 0x1c) = SwapF(F(float, o, 0x1c));
}
