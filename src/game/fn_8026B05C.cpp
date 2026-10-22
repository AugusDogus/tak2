#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_801BB9E0(void*);
extern char lbl_803820C8[];
}
extern "C" void fn_8026B05C(char* self, int flags) {
    F(void*, self, 0x800) = lbl_803820C8;
    if (flags & 1) fn_801BB9E0(self);
}
