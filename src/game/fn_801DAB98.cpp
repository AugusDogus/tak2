#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_801DAB98(char* p) { F(int, F(char*, p, 0xc8), 0x248) = 1; }
