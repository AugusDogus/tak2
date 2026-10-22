#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_801BB9E0(void*);
extern char lbl_80344EA0[];
}
extern "C" void fn_80181448(char* self, int flags) {
    F(void*, self, 0x10) = lbl_80344EA0;
    if (flags & 1) fn_801BB9E0(self);
}
