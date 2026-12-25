#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void Voice__StopChannel(void*);
void Heap_Delete(void*);
extern char lbl_80382648[];
}
extern "C" void fn_80268434(char* self, int flags) {
    F(void*, self, 0x54) = lbl_80382648;
    Voice__StopChannel(self);
    if (flags & 1) Heap_Delete(self);
}
