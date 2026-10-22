#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_801BB9E0(void*);
extern char lbl_80373498[];
}
extern "C" void fn_8004E57C(char* self, int flags) {
    F(void*, self, 0xc4) = lbl_80373498;
    if (flags & 1) fn_801BB9E0(self);
}
