#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80160C28(char* p) { F(float, p, 0x1f0) = F(float, F(char*, p, 0xf0), 0x618); }
