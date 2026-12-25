#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void Heap_Delete(void*);
extern char lbl_8036BE68[];
}
extern "C" void fn_8014C24C(char* self, int flags) {
    F(void*, self, 0x4) = lbl_8036BE68;
    if (flags & 1) Heap_Delete(self);
}
