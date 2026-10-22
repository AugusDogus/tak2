#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802C829C(char* p) { F(int, p, 0x19c) = 1; }
