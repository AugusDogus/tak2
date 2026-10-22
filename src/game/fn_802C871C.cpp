#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802C871C(char* p, int v) { F(int, p, 0x818) = v; }
