#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_80381058[]; extern char lbl_8037B960[]; void fn_80256E24(void*); void fn_801BB9E0(void*); }
extern "C" void fn_80256DCC(char* self, int flags) {
    F(void*, self, 0x4) = lbl_80381058;
    fn_80256E24(self);
    F(void*, self, 0x4) = lbl_8037B960;
    if (flags & 1) fn_801BB9E0(self);
}
