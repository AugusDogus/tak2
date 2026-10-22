#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_800546E8(char* p, int v) { F(int, p, 0x24) = v; }
