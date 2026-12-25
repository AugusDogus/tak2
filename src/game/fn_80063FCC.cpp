#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8034CCB4[];
int Sfx_Play2D(char*, float, int, float);
void fn_802D3DB4(void*);
void fn_802D3EB8(void*);
char* CMenuItem_Printf(const char*, ...);
void CTextItem_SetText(void*, const char*);
}
// Pop up a message box on the page (formatted fmt/arg) for 4 seconds, with a sound (owns its
// literals).
extern "C" void fn_80063FCC(char* p, const char* fmt, char* arg)
{
    if (F(int, p, 0x3e7c)) return;
    char* text = p + 0x4024;
    Sfx_Play2D(lbl_8034CCB4, 1.0f, 0, 0.0f);
    F(int, p, 0x3e7c) = 1;
    F(float, p, 0x3e84) = 4.0f;
    fn_802D3DB4(p + 0x3e88);
    fn_802D3EB8(text);
    CTextItem_SetText(text, CMenuItem_Printf(fmt, arg));
    fn_802D3DB4(text);
}
