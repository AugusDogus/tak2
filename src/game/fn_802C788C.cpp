#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_802C8104(void*);
void fn_801BB9E0(void*);
extern char lbl_80389588[];
}
extern "C" void fn_802C788C(char* self, int flags) {
    F(void*, self, 0x4038) = lbl_80389588;
    fn_802C8104(self);
    if (flags & 1) fn_801BB9E0(self);
}
