#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { int ts_PopInt(void*, int); void fn_801E3D78(void*, int); }
extern "C" void Floater__SetStationary(char* a, int pa4) { int b = ts_PopInt(a, pa4) != 0; fn_801E3D78(F(void*, a, 0xc8), b); }
