#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" char* fn_800879A0(char* p) { F(int, p, 0x0) = 0;  return p; }
