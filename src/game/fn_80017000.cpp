#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* lbl_80404EDC;              // globals (+0x54a0 = music/sound manager)
extern char* lbl_8040572C;
char* fn_802AB73C(void*, void*, int*);
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_8003BAF4(void*);
}
static inline char* Mgr() { return F(char*, lbl_80404EDC, 0x54a0); }

// Script: clear manager flag 0x10 and call fn_8003BAF4(manager).
extern "C" void fn_80017000(void) {
    char* g = lbl_80404EDC;
    F(unsigned, F(char*, g, 0x54a0), 0x4c) &= ~0x10;
    fn_8003BAF4(F(char*, g, 0x54a0));
}
