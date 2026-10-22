#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int lbl_80404EE0;
extern "C" void fn_80181DF8(void* self, int v) { lbl_80404EE0 = v; }
