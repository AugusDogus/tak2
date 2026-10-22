#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* lbl_80404F64;
extern char* lbl_80404EDC;
int fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);

int fn_8004E554(int);
}

// Script: reset the dinky character selection to 0 / 4.
extern "C" void fn_800206E0(void) {
    F(int, F(char*, lbl_80404EDC, 0xdc), 0x20) = 0;
    int m = fn_8004E554(0);
    char* g = lbl_80404EDC;
    F(int, g, 0xf4) = m;
    F(int, F(char*, g, 0xdc), 0x24) = 4;
    F(int, lbl_80404EDC, 0xf8) = fn_8004E554(4);
}
