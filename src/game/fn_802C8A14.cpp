#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802C8A14(char* p, int v) { F(int, p, 0x409c) = v; }
