#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* lbl_80404F64;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);
char* fn_802AB73C(void*, void*, int*);
void* memset(void*, int, unsigned int);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned int);

}
static inline char* Player0() {
    char* g = lbl_80404F64;
    return F(unsigned, g, 0x3e4) ? F(char*, g, 0x3dc) : 0;
}

// Script: push the id (0x5b..0x5d) for the player's current carried kind 3..5, or -1.
extern "C" void fn_8002D1E4(char* a, void* b) {
    int r;
    switch (F(int, Player0(), 0x6374)) {
    case 3: r = 0x5b; break;
    case 4: r = 0x5c; break;
    case 5: r = 0x5d; break;
    default: r = -1; break;
    }
    fn_802AB564(a, b, r);
}
