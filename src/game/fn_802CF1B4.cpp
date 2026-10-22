#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802CF1B4(char* p, int v) { F(int, p, 0xaa60) = v; }
