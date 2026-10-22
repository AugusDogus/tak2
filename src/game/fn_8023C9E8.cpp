#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_8023C9E8(char* p) { F(int, p, 0xd0) = 1; F(float, p, 0xc8) = F(float, p, 0xcc); }
