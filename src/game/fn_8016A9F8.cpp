#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" char* fn_8016A9F8(char* p) { F(int, p, 0x0) = 0; F(int, p, 0x4) = 0; return p; }
