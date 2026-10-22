#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_8037A374[]; extern char lbl_8037A37C[]; }
extern "C" char* fn_801C6C9C(char* p) { return F(int, p, 0x40) ? lbl_8037A374 : lbl_8037A37C; }
