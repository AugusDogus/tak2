#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802CED5C(char* p, int v) { F(int, p, 0xaae4) = v; }
