#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* lbl_80404F64;
extern char* lbl_80404EDC;
int fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);

}

// Script: 1 unless the dinky game flag +0x84 is set.
extern "C" void fn_800202BC(char* a, void* b) {
    if (F(int, F(char*, lbl_80404EDC, 0xdc), 0x84)) fn_802AB564(a, b, 0);
    else fn_802AB564(a, b, 1);
}
