#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80106A60(char* p) { F(int, p, 0x60) = 0; }
