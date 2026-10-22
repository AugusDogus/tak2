#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* lbl_80404EDC;              // globals (+0x54a0 = music/sound manager)
extern char* lbl_8040572C;
char* fn_802AB73C(void*, void*, int*);
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);

}
static inline char* Mgr() { return F(char*, lbl_80404EDC, 0x54a0); }

// Script (on): set or clear manager flag 0x10.
extern "C" void fn_80016F90(char* a, void* b) {
    int on = fn_802AB650(a, b) ? 1 : 0;
    char* m = Mgr();
    if (on) F(unsigned, m, 0x4c) |= 0x10;
    else F(unsigned, m, 0x4c) &= ~0x10;
}
