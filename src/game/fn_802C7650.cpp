#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802C7650(char* p, int v) { F(int, p, 0x30) = v; }
