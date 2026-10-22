#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802D8AF8(char* p, float v) { F(float, p, 0x1bc) = v; }
