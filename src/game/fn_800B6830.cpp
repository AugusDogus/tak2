#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_800B6830(char* p, int v) { F(int, p, 0x94c) = v; }
