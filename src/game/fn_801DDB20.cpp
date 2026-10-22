#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { float fn_802AB6B8(void* a, int); }
extern "C" void fn_801DDB20(char* a, int pa4) { float v = fn_802AB6B8(a, pa4); F(float, F(char*, a, 0xc8), 0x590) = v; }
