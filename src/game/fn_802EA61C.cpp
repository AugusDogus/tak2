#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_801BAC74(void*);
extern "C" void fn_801BB9E0(void*);
extern "C" void fn_802EA61C(char* self, int flags) {
    if (F(void*, self, 0x0)) fn_801BAC74(F(void*, self, 0x0));
    if (flags & 1) fn_801BB9E0(self);
}
