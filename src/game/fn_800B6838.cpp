#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_800B6838(char* p, int v) { F(int, p, 0x944) = v; }
