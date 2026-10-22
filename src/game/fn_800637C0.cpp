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
void fn_802D3DB4(void*);
void fn_80062AE8(char*);
void fn_80063FCC(char*, const char*, int);
}
// Inventory page, help pressed: toggle the help panel (text, "Cancel Help" caption) or close it
// again (owns its literals, including both strings).
extern "C" void fn_800637C0(char* p)
{
    if (!F(int, p, 0x3e80)) {
        if (F(int, p, 0x3e7c)) fn_80064074(p, 1);
        F(int, p, 0x3e80) = 1;
        char* panel = p + 0x3e88;
        char* bar = p + 0x4024;
        char* title = p + 0x2754;
        float w = fn_802D2388() * 0.6f;
        fn_802D3130(panel, w, fn_802D23D4() * 0.7f);
        fn_802D8B10(bar, fn_802D2388() * 0.56f);
        fn_80063FCC(p, "Juju Potion Help\n\nCollect Bugs, Fruits, and Crystals.  Find Recipe Cards that tell you what ingredients to mix.  If you have enough ingredients, mix the card to unlock the item.  Some secrets don't have recipe cards so you'll have to discover the recipe for yourself.\n\nGood Luck!", 0);
        fn_802D7018(title, "Cancel Help");
        fn_802D8A88(title, 28.0f);
    } else {
        F(int, p, 0x3e80) = 0;
        char* panel = p + 0x3e88;
        char* bar = p + 0x4024;
        char* title = p + 0x2754;
        float w = fn_802D2388() * 0.5f;
        fn_802D3130(panel, w, fn_802D23D4() * 0.25f);
        fn_802D8B10(bar, fn_802D2388() * 0.46f);
        fn_80064074(p, 1);
        fn_802D7018(title, lbl_803515BC);
        fn_802D8A88(title, 40.0f);
    }
}
