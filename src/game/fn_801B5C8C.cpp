#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_801B5C8C(char* p, int v) { F(int, p, 0x8) = v; }
