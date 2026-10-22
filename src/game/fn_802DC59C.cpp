#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_801BB9E0(void*);
extern char lbl_80389A38[];
}
extern "C" void fn_802DC59C(char* self, int flags) {
    F(void*, self, 0x0) = lbl_80389A38;
    if (flags & 1) fn_801BB9E0(self);
}
