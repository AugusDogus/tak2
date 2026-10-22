#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_8037FEA8[]; extern char lbl_80344EA0[]; void fn_801BBA44(void*); void fn_801BB9E0(void*); }
extern "C" void fn_80238280(char* self, int flags) {
    F(void*, self, 0x10) = lbl_8037FEA8;
    if (F(int, self, 0x0) == 0 && F(void*, self, 0x20)) fn_801BBA44(F(void*, self, 0x20));
    F(void*, self, 0x10) = lbl_80344EA0;
    if (flags & 1) fn_801BB9E0(self);
}
