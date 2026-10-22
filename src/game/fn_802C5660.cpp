#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" char* fn_802C5660(char* p) { F(int, p, 0x0) = 0; F(int, p, 0x8) = 0; return p; }
