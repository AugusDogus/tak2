#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
int fn_802AB650(void*, void*);
void fn_8007E458(int, void*);
}

// Script (v): fn_8007E458(v, caller) while the caller's +0x7c4 count is below +0x7c0.
extern "C" void fn_800148E4(char* a, void* b) {
    char* self = F(char*, a, 0xc8);
    int v = fn_802AB650(a, b);
    if (F(int, self, 0x7c4) < F(int, self, 0x7c0)) fn_8007E458(v, self);
}
