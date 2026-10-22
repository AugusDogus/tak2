#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8034CCB4[], lbl_8034CCC0[];
void fn_802D3DB4(void*);
void fn_802D3E30(void*);
void fn_801C09A4(char*, int, float, float);
void fn_80061614(char*);
void fn_80062AE8(char*);
}
// List page: move the selection down one; at the bottom the "down" arrow hides; buzz at the
// limit, click otherwise (owns its literals).
extern "C" void fn_800631E0(char* p)
{
    fn_802D3DB4(p + 0x314c);
    fn_802D3DB4(p + 0x1ad0);
    int s = F(int, p, 0x1a4) + 1;
    F(int, p, 0x1a4) = s;
    if (s > F(int, p, 0x1b0)) {
        fn_801C09A4(lbl_8034CCB4, 0, 1.0f, 0.0f);
        F(int, p, 0x1a4) = F(int, p, 0x1b0);
    } else {
        if (s == F(int, p, 0x1b0)) {
            fn_802D3E30(p + 0x32e8);
            fn_802D3E30(p + 0x1cbc);
        } else {
            fn_802D3DB4(p + 0x32e8);
            fn_802D3DB4(p + 0x1cbc);
        }
        fn_801C09A4(lbl_8034CCC0, 0, 1.0f, 0.0f);
    }
    fn_80061614(p);
    fn_80062AE8(p);
}
