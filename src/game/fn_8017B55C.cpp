#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_8017B55C(char* p) { F(float, p, 0x1b8) = F(float, p, 0x144); }
