#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8034CE68[];
void fn_801C09A4(char*, int, float, float);
void fn_802D3E30(void*);
}
// Close the page's message box, optionally with a sound (owns its literals).
extern "C" void fn_80064074(char* p, int sound)
{
    if (sound) fn_801C09A4(lbl_8034CE68, 0, 1.0f, 0.0f);
    F(int, p, 0x3e7c) = 0;
    F(float, p, 0x3e84) = 0.0f;
    fn_802D3E30(p + 0x3e88);
    fn_802D3E30(p + 0x4024);
}
