#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802A52C8(char* p, int v) { F(int, p, 0x4) = v; }
