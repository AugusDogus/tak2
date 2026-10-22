#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802C76A4(char* p, int v) { F(int, p, 0x30) = v; }
