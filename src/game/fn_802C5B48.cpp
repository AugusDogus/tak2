#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_801BBA44(void*);
extern "C" void fn_801BB9E0(void*);
extern "C" void fn_802C5B48(char* self, int flags) {
    if (F(void*, self, 0x88)) fn_801BBA44(F(void*, self, 0x88));
    if (flags & 1) fn_801BB9E0(self);
}
