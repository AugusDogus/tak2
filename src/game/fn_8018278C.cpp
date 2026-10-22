#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_8018278C(char* p) { F(unsigned, p, 0x134) &= 0x7fffffff; }
