#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_801BB9E0(void*);
extern char lbl_80379288[];
}
extern "C" void fn_801AEA50(char* self, int flags) {
    F(void*, self, 0xa8) = lbl_80379288;
    if (flags & 1) fn_801BB9E0(self);
}
