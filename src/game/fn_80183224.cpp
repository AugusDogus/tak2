#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_801BB9E0(void*);
extern char lbl_8036A328[];
}
extern "C" void fn_80183224(char* self, int flags) {
    F(void*, self, 0xc) = lbl_8036A328;
    if (flags & 1) fn_801BB9E0(self);
}
