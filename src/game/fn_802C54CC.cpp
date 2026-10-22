#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_801BB9E0(void*);
extern char lbl_80382AC8[];
}
extern "C" void fn_802C54CC(char* self, int flags) {
    F(void*, self, 0x4) = lbl_80382AC8;
    if (flags & 1) fn_801BB9E0(self);
}
