#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80215158(char* p, float v) { F(float, p, 0x88) = v; }
