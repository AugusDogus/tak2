#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_801BB9E0(void*);
extern char lbl_80382318[];
}
extern "C" void fn_8026B778(char* self, int flags) {
    F(void*, self, 0x8) = lbl_80382318;
    if (flags & 1) fn_801BB9E0(self);
}
