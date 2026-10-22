#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_8003DA9C(char* p) { F(int, p, 0x1a0) = F(int, p, 0x4); }
