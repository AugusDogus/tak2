#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" char* fn_8026A5C4(char* p, int v) { F(int, p, 0x0) = v;  return p; }
