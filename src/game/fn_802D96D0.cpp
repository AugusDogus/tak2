#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_802D9788(void*);
void fn_801BB9E0(void*);
extern char lbl_803855A8[];
}
extern "C" void fn_802D96D0(char* self, int flags) {
    F(void*, self, 0x8) = lbl_803855A8;
    fn_802D9788(self);
    if (flags & 1) fn_801BB9E0(self);
}
