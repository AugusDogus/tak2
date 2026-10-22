#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_80265B44(void*);
void fn_801BB9E0(void*);
extern char lbl_803823D0[];
}
extern "C" void fn_80265AF8(char* self, int flags) {
    F(void*, self, 0x28) = lbl_803823D0;
    fn_80265B44(self);
    if (flags & 1) fn_801BB9E0(self);
}
