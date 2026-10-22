#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_8026B770(char* p, float v) { F(float, p, 0x4) = v; }
