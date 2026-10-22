#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* lbl_80404EDC;              // globals (+0x54a0 = music/sound manager)
extern char* lbl_8040572C;
char* fn_802AB73C(void*, void*, int*);
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_8003B564(void*, int);
}
static inline char* Mgr() { return F(char*, lbl_80404EDC, 0x54a0); }

// Script: fn_8003B564(manager, 1) if manager flag 0x800 is set.
extern "C" void fn_80016F08(void) {
    char* m = Mgr();
    if (F(unsigned, m, 0x4c) & 0x800) fn_8003B564(m, 1);
}
