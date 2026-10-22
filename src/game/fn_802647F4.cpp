#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_80264B0C(void*);
void fn_801BB9E0(void*);
extern char lbl_803825E0[];
}
extern "C" void fn_802647F4(char* self, int flags) {
    F(void*, self, 0x3c) = lbl_803825E0;
    fn_80264B0C(self);
    if (flags & 1) fn_801BB9E0(self);
}
