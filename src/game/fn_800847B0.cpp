#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_801BB9E0(void*);
extern char lbl_8036E710[];
}
extern "C" void fn_800847B0(char* self, int flags) {
    F(void*, self, 0x48) = lbl_8036E710;
    if (flags & 1) fn_801BB9E0(self);
}
