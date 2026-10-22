#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_802CC5F4(void*);
void fn_801BB9E0(void*);
extern char lbl_80387AB0[];
}
extern "C" void fn_802CC374(char* self, int flags) {
    F(void*, self, 0x10) = lbl_80387AB0;
    fn_802CC5F4(self);
    if (flags & 1) fn_801BB9E0(self);
}
