#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_8037A384[]; extern char lbl_8037A38C[]; }
extern "C" char* fn_801C6CFC(char* p) { return F(int, p, 0x40) ? lbl_8037A384 : lbl_8037A38C; }
