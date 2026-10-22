#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_801BB9E0(void*);
extern char lbl_8037B8C0[];
}
extern "C" void fn_801CEC4C(char* self, int flags) {
    F(void*, self, 0x8) = lbl_8037B8C0;
    if (flags & 1) fn_801BB9E0(self);
}
