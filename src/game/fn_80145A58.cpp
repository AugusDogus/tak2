#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_8036E278[]; void fn_801C0E70(void*); void fn_801BB9E0(void*); }
extern "C" void fn_80145A58(char* self, int flags) {
    F(void*, self, 0x4) = lbl_8036E278;
    if (F(int, self, 0x170)) fn_801C0E70(self + 0x170);
    if (flags & 1) fn_801BB9E0(self);
}
