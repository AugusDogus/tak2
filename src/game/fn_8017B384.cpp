#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_8017B384(char* p) { F(int, p, 0xf8) = 1; }
