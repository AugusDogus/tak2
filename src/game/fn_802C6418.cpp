#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_801BB9E0(void*);
extern char lbl_80384F48[];
}
extern "C" void fn_802C6418(char* self, int flags) {
    F(void*, self, 0x8) = lbl_80384F48;
    if (flags & 1) fn_801BB9E0(self);
}
