#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_8037A364[]; extern char lbl_8037A36C[]; }
extern "C" char* fn_801C6C3C(char* p) { return F(int, p, 0x40) ? lbl_8037A364 : lbl_8037A36C; }
