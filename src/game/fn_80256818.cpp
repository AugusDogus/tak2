#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_803810A8[]; void fn_80256A74(void*); void fn_801CE5E8(void*, int); }
extern "C" void fn_80256818(char* p, int flags) {
    F(void*, p, 0x10) = lbl_803810A8;
    fn_80256A74(p);
    fn_801CE5E8(p, flags);
}
