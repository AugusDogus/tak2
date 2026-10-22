#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8034CCC0[];
void fn_801C09A4(char*, int, float, float);
void fn_80062AE8(char*);
}
// List page: cycle the tab forward (0..2, wrapping), click (owns its literals).
extern "C" void fn_80063320(char* p)
{
    fn_801C09A4(lbl_8034CCC0, 0, 1.0f, 0.0f);
    int t = F(int, p, 0x1c4) + 1;
    F(int, p, 0x1c4) = t;
    if (t > 2) F(int, p, 0x1c4) = 0;
    fn_80062AE8(p);
}
