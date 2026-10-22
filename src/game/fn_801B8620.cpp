#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" short lbl_80405F26;
extern "C" void fn_801B8620(short v) { lbl_80405F26 = v; }
