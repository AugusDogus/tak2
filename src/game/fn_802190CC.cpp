#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_801BB9E0(void*);
extern char lbl_80345390[];
}
extern "C" void fn_802190CC(char* self, int flags) {
    F(void*, self, 0xc) = lbl_80345390;
    if (flags & 1) fn_801BB9E0(self);
}
