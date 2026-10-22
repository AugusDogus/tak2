#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_8020C3E8(char* p, float v) { F(float, p, 0x28) = v; }
