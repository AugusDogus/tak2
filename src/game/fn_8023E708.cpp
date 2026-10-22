#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_8023E708(char* p) { F(int, p, 0x0) = 0; }
