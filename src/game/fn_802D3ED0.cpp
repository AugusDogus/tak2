#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802D3ED0(char* p, char v) { F(char, p, 0x11c) = v; }
