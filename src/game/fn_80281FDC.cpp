#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int lbl_80406078;
extern "C" void fn_80281FDC(void* self, int v) { lbl_80406078 = v; }
