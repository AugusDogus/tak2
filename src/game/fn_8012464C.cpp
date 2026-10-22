#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_8012464C(char* p) { F(int, p, 0x8) = 0; }
