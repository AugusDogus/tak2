#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802C6C60(char* p, int v) { F(int, p, 0x24) = v; }
