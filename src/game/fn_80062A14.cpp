#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_803515BC[];
float fn_802D2388();
float fn_802D23D4();
void fn_802D3130(void*, float, float);
void fn_802D8B10(void*, float);
void fn_802D7018(void*, const char*);
void fn_802D8A88(void*, float);
void fn_80064074(char*, int);
}
// Page update: when the layout is pending, redo the sizes of the panel and caption once, then
// refresh; returns whether the page is still running (owns its literals).
extern "C" int fn_80062A14(char* p)
{
    if (F(int, p, 0x3e7c)) {
        if (F(int, p, 0x3e80)) {
            F(int, p, 0x3e80) = 0;
            char* panel = p + 0x3e88;
            char* bar = p + 0x4024;
            char* title = p + 0x2754;
            float w = fn_802D2388() * 0.5f;
            fn_802D3130(panel, w, fn_802D23D4() * 0.25f);
            fn_802D8B10(bar, fn_802D2388() * 0.46f);
            fn_802D7018(title, lbl_803515BC);
            fn_802D8A88(title, 40.0f);
        }
        fn_80064074(p, 1);
    }
    return F(int, p, 0x1b4) ^ 1;
}
