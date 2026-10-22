#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_801BB9E0(void*);
extern char lbl_8036E050[];
}
extern "C" void fn_8011A6FC(char* self, int flags) {
    F(void*, self, 0x220) = lbl_8036E050;
    if (flags & 1) fn_801BB9E0(self);
}
