#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_8037A358[]; extern char lbl_8037A360[]; }
extern "C" char* fn_801C6BDC(char* p) { return F(int, p, 0x40) ? lbl_8037A358 : lbl_8037A360; }
