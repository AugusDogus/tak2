#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_8003DA90(char* p) { F(int, p, 0x1a4) = F(int, p, 0x1a0); }
