#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int lbl_803A93A8[];
extern "C" void fn_802B3F5C(char* p) { lbl_803A93A8[0] = F(int, p, 0x0); }
