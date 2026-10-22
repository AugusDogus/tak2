#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* lbl_80404EDC;              // globals (+0x54a0 = music/sound manager)
extern char* lbl_8040572C;
char* fn_802AB73C(void*, void*, int*);
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_8021546C(void*, float, float);
}
static inline char* Mgr() { return F(char*, lbl_80404EDC, 0x54a0); }

// Script (a, b): fn_8021546C(lbl_8040572C, a, b).
extern "C" void fn_800170AC(char* a, void* b) {
    float x = fn_802AB6B8(a, b);
    float y = fn_802AB6B8(a, b);
    fn_8021546C(lbl_8040572C, x, y);
}
