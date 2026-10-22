#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802D3004(char* p, float a, float b) { F(float, p, 0x24) = a; F(float, p, 0x28) = b; }
