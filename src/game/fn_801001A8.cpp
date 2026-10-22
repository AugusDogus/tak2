#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_801001A8(char* p, int v) { F(int, p, 0x10) = v; }
