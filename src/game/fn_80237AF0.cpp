#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80237AF0(char* p, char v) { F(char, p, 0x1f) = v; }
