#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_801BB9E0(void*);
extern char lbl_80382728[];
}
extern "C" void fn_80262D78(char* self, int flags) {
    F(void*, self, 0x50) = lbl_80382728;
    if (flags & 1) fn_801BB9E0(self);
}
