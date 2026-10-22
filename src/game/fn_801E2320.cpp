#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_801E2320(char* p, float v) { F(float, p, 0x38) = v; }
