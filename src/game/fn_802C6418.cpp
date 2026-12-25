#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void Heap_Delete(void*);
extern char lbl_80384F48[];
}
extern "C" void fn_802C6418(char* self, int flags) {
    F(void*, self, 0x8) = lbl_80384F48;
    if (flags & 1) Heap_Delete(self);
}
