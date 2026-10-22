#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_801BB9E0(void*);
extern char lbl_803792E0[];
}
extern "C" void fn_801AEC54(char* self, int flags) {
    F(void*, self, 0x4) = lbl_803792E0;
    if (flags & 1) fn_801BB9E0(self);
}
