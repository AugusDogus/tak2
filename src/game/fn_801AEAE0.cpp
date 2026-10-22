#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_801BB9E0(void*);
extern char lbl_803791E8[];
}
extern "C" void fn_801AEAE0(char* self, int flags) {
    F(void*, self, 0x384) = lbl_803791E8;
    if (flags & 1) fn_801BB9E0(self);
}
