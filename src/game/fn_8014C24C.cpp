#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_801BB9E0(void*);
extern char lbl_8036BE68[];
}
extern "C" void fn_8014C24C(char* self, int flags) {
    F(void*, self, 0x4) = lbl_8036BE68;
    if (flags & 1) fn_801BB9E0(self);
}
