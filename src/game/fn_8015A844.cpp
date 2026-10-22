#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_8015A844(char* p) { F(int, p, 0x208) = 0; F(int, p, 0x20c) = 0; }
