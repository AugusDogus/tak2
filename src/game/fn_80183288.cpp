#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80183288(char* p) { F(int, p, 0x248) = 0; }
