#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_8028BF40(char* p) { F(int, p, 0x14) = 0; }
