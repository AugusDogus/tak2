#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { float ts_PopFloat(void* a, int); }
extern "C" void Floater__SetTurningGeesMaximum(char* a, int pa4) { float v = ts_PopFloat(a, pa4); F(float, F(char*, a, 0xc8), 0x440) = v; }
