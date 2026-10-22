#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_802685BC(void*);
void fn_801BB9E0(void*);
extern char lbl_80382648[];
}
extern "C" void fn_80268434(char* self, int flags) {
    F(void*, self, 0x54) = lbl_80382648;
    fn_802685BC(self);
    if (flags & 1) fn_801BB9E0(self);
}
