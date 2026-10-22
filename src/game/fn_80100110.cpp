#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_8036E978[]; extern char lbl_80345390[]; void fn_801001A4(void*); void fn_801BB9E0(void*); }
extern "C" void fn_80100110(char* self, int flags) {
    F(void*, self, 0xc) = lbl_8036E978;
    fn_801001A4(self);
    F(void*, self, 0xc) = lbl_80345390;
    if (flags & 1) fn_801BB9E0(self);
}
