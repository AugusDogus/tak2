#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" char* fn_801CD958(char* p) { F(int, p, 0x0) = 0;  return p; }
