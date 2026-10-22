#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* lbl_80404F64;
extern char* lbl_80404EDC;
int fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);

}

// Script (on): two-player flag (+0xf0).
extern "C" void fn_800205C8(char* a, void* b) {
    F(int, lbl_80404EDC, 0xf0) = fn_802AB650(a, b) != 0;
}
