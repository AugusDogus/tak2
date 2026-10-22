#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80005608(char* p, float v) { F(float, p, 0x40) = v; }
