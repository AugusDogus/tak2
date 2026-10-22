#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80129590(char* p) { F(int, p, 0x150) = 0; }
