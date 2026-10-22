#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_803D5340[];           // message dispatcher
int fn_802AB650(void*, void*);
void fn_801CA53C(void*, void*, int);
}

// Script: register the caller's message receiver (base at +0x194) for class 0x20000 and store
// arg0 at +0x370.
extern "C" void fn_800107C0(char* a, void* b) {
    int v = fn_802AB650(a, b);
    char* self = F(char*, a, 0xc8);
    fn_801CA53C(lbl_803D5340, self ? self + 0x194 : 0, 0x20000);
    F(int, self, 0x370) = v;
}
