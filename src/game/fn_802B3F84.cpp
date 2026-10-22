#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int lbl_803A93B4[];
extern "C" void fn_802B3F84(char* p) { lbl_803A93B4[0] = F(int, p, 0x0); }
