#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char gParticleSystem[]; int fn_8028D1B0(int a, int b, int c, int d, int e); }
extern "C" int fn_8028D0F0(int a, int b, int c) {
    char* g = gParticleSystem;
    return fn_8028D1B0(a, b, c, F(int, g, 0x548), F(int, g, 0x55c));
}
