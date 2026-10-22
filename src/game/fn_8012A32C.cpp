#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_8012A32C(char* p) { F(int, p, 0x520) = 1; }
