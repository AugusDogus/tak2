#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" short lbl_80405870;
extern "C" void fn_802B3E98(short v) { lbl_80405870 = v; }
