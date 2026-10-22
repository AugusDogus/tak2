#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_803665F0[]; void fn_801CE59C(void*); }
extern "C" char* fn_800EDB58(char* p) {
    fn_801CE59C(p);
    F(void*, p, 0x10) = lbl_803665F0;
    F(int, p, 0x14) = 0;
    F(int, p, 0x18) = 0;
    return p;
}
