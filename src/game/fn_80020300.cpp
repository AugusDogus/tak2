#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* lbl_80404F64;
extern char* lbl_80404EDC;
int fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);

}

// Script (v): dinky game flag +0x84 = (v != 1).
extern "C" void fn_80020300(char* a, void* b) {
    if (fn_802AB650(a, b) == 1) F(int, F(char*, lbl_80404EDC, 0xdc), 0x84) = 0;
    else F(int, F(char*, lbl_80404EDC, 0xdc), 0x84) = 1;
}
