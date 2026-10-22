#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_8020C020(char* p, int v) { F(int, p, 0x26c) = v; }
