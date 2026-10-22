#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_801782CC(char* p) { F(int, p, 0x24) = 0; }
