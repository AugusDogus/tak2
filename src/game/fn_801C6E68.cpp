#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_8037A3AC[]; extern char lbl_8037A3B8[]; }
extern "C" char* fn_801C6E68(char* p) { return F(int, p, 0x44) ? lbl_8037A3AC : lbl_8037A3B8; }
