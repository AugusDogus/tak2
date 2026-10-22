#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80102178(char* p, int v) { F(int, p, 0x1c) = v; }
