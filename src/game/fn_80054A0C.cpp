#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_801BB9E0(void*);
extern char lbl_80373510[];
}
extern "C" void fn_80054A0C(char* self, int flags) {
    F(void*, self, 0x500c) = lbl_80373510;
    if (flags & 1) fn_801BB9E0(self);
}
