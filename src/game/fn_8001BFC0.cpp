#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* lbl_80404F64;              // game globals
extern char* lbl_80404EDC;              // globals 2
extern int lbl_803D5298[];
int fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_802AB73C(void*, void*, int*);
int fn_8005383C(void*, const char*);    // level index by name
int fn_80119C38(void*, int);
}

static inline char* Player0() {
    char* g = lbl_80404F64;
    return 0u < F(unsigned, g, 0x3e4) ? F(char*, g, 0x3dc) : 0;
}

// Script: fn_80119C38(player 0 +0x330, 2) when input is enabled, else 0.
extern "C" void fn_8001BFC0(char* a, void* b) {
    int r = fn_80119C38(F(void*, Player0(), 0x330), 2);
    if (!lbl_803D5298[0]) r = 0;
    fn_802AB564(a, b, r);
}
