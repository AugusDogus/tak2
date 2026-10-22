#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80268328(void*);
extern "C" void fn_8026791C(char* p, int v) { F(int, p, 0x74) = v; fn_80268328(p); }
