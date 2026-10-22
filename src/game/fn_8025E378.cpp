#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_8025ED5C(void*);
void fn_801BB9E0(void*);
extern char lbl_80382A40[];
}
extern "C" void fn_8025E378(char* self, int flags) {
    F(void*, self, 0xc) = lbl_80382A40;
    fn_8025ED5C(self);
    if (flags & 1) fn_801BB9E0(self);
}
