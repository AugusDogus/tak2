#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_800546E0(char* p, int v) { F(int, p, 0x20) = v; }
