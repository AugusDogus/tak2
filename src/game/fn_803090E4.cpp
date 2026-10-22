#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_801BB9E0(void*);
extern char lbl_8038B748[];
}
extern "C" void fn_803090E4(char* self, int flags) {
    F(void*, self, 0x0) = lbl_8038B748;
    if (flags & 1) fn_801BB9E0(self);
}
