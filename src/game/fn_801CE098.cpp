#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_8037B938[]; extern char lbl_8037B960[]; void fn_801CE0F0(void*); void fn_801BB9E0(void*); }
extern "C" void fn_801CE098(char* self, int flags) {
    F(void*, self, 0x4) = lbl_8037B938;
    fn_801CE0F0(self);
    F(void*, self, 0x4) = lbl_8037B960;
    if (flags & 1) fn_801BB9E0(self);
}
