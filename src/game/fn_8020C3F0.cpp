#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_8020C3F0(char* p, float v) { F(float, p, 0x2c) = v; }
