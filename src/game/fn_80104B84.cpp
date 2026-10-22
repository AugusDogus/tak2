#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80104B84(char* p, int v) { F(int, p, 0x14) = v; }
