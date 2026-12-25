#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char gParticleSystem[]; int fn_8028D1B0(int a, int b, int c, int d, int e); }
extern "C" int fn_8028D180(int a, int b, int c) {
    char* g = gParticleSystem;
    return fn_8028D1B0(a, b, c, F(int, g, 0x550), F(int, g, 0x564));
}
