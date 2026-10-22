#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802D6094(char* p, int v) { F(int, p, 0x1110) = v; }
