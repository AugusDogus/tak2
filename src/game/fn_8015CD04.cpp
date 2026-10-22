#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_8015CD04(char* p) { F(float, p, 0x1bc) = F(float, F(char*, p, 0xf0), 0x618); }
