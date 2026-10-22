#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" char* fn_8018321C(void*);
extern "C" float fn_801831D4(void* a) { return F(float, fn_8018321C(a), 0x80); }
