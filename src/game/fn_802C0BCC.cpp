#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" char* fn_802C0BCC(char* p) { F(int, p, 0x0) = 0;  return p; }
