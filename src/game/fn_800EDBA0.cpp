#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_803665F0[]; void fn_800EDC44(void*); void GridBase__Destroy(void*, int); }
extern "C" void fn_800EDBA0(char* p, int flags) {
    F(void*, p, 0x10) = lbl_803665F0;
    fn_800EDC44(p);
    GridBase__Destroy(p, flags);
}
