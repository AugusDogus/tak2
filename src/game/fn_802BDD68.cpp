#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802BDD68(char* p, int v) { F(int, p, 0x0) = v; }
