#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_802C69CC(void*);
void fn_801BB9E0(void*);
extern char lbl_80389918[];
}
extern "C" void fn_802C68FC(char* self, int flags) {
    F(void*, self, 0x2c) = lbl_80389918;
    fn_802C69CC(self);
    if (flags & 1) fn_801BB9E0(self);
}
