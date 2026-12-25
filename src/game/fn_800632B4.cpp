#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8034CCE0[];
int fn_801C09A4(char*, float, int, float);
void fn_80062AE8(char*);
}
// List page: cycle the tab back (0..2, wrapping), click (owns its literals).
extern "C" void fn_800632B4(char* p)
{
    fn_801C09A4(lbl_8034CCE0, 1.0f, 0, 0.0f);
    int t = F(int, p, 0x1c4) - 1;
    F(int, p, 0x1c4) = t;
    if (t < 0) F(int, p, 0x1c4) = 2;
    fn_80062AE8(p);
}
