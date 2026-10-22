#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80130C3C(char* p) { F(char*, p, 0x63c) = p + 0x24c0; }
