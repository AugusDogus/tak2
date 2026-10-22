#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" char* fn_8018267C(void*);
extern "C" float fn_80182634(void* a) { return F(float, fn_8018267C(a), 0x68); }
