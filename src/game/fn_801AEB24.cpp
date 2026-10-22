#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_801BB9E0(void*);
extern char lbl_80379160[];
}
extern "C" void fn_801AEB24(char* self, int flags) {
    F(void*, self, 0x0) = lbl_80379160;
    if (flags & 1) fn_801BB9E0(self);
}
