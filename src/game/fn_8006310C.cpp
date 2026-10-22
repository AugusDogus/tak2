#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8034CCB4[], lbl_8034CCE0[];
void fn_802D3DB4(void*);
void fn_802D3E30(void*);
void fn_801C09A4(char*, int, float, float);
void fn_80061614(char*);
void fn_80062AE8(char*);
}
// List page: move the selection up one; at the top the "up" arrow hides; buzz at the limit,
// click otherwise (owns its literals).
extern "C" void fn_8006310C(char* p)
{
    F(int, p, 0x1a4)--;
    fn_802D3DB4(p + 0x32e8);
    fn_802D3DB4(p + 0x1cbc);
    if (F(int, p, 0x1a4) < 0) {
        fn_801C09A4(lbl_8034CCB4, 0, 1.0f, 0.0f);
        F(int, p, 0x1a4) = 0;
    } else {
        if (F(int, p, 0x1a4) == 0) {
            fn_802D3E30(p + 0x314c);
            fn_802D3E30(p + 0x1ad0);
        } else {
            fn_802D3DB4(p + 0x314c);
            fn_802D3DB4(p + 0x1ad0);
        }
        fn_801C09A4(lbl_8034CCE0, 0, 1.0f, 0.0f);
    }
    fn_80061614(p);
    fn_80062AE8(p);
}
