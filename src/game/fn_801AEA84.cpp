#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_801BB9E0(void*);
extern char lbl_80379218[];
}
extern "C" void fn_801AEA84(char* self, int flags) {
    F(void*, self, 0xe8) = lbl_80379218;
    if (flags & 1) fn_801BB9E0(self);
}
