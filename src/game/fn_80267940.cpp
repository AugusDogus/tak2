#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80267940(char* p) { F(int, p, 0x70) = 0; F(int, p, 0x74) = 0; }
