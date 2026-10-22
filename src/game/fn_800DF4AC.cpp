#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_800DF4AC(char* p, float v) { F(float, p, 0x5dc) = v; }
