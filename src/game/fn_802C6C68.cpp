#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802C6C68(char* p, int v) { F(int, p, 0x28) = v; }
