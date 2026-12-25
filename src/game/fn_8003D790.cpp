#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_80372D18[]; void fn_8003D8B4(void*); void CMenuItem_dtor(void*, int); }
extern "C" void fn_8003D790(char* p, int flags) {
    F(void*, p, 0x198) = lbl_80372D18;
    fn_8003D8B4(p);
    CMenuItem_dtor(p, flags);
}
