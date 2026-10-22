#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80263F68(char* p, int v) { F(int, p, 0x20) = v; }
