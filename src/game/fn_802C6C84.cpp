#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802C6C84(char* p, char v) { F(char, p, 0x12) = v; }
