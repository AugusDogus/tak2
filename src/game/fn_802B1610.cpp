#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_801BB9E0(void*);
extern char lbl_80384500[];
}
extern "C" void fn_802B1610(char* self, int flags) {
    F(void*, self, 0x0) = lbl_80384500;
    if (flags & 1) fn_801BB9E0(self);
}
