#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_801BB9E0(void*);
extern char lbl_8038B0F8[];
}
extern "C" void fn_802FB7F4(char* self, int flags) {
    F(void*, self, 0x28) = lbl_8038B0F8;
    if (flags & 1) fn_801BB9E0(self);
}
