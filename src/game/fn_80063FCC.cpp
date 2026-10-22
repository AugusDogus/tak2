#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8034CCB4[];
void fn_801C09A4(char*, int, float, float);
void fn_802D3DB4(void*);
void fn_802D3EB8(void*);
char* fn_802D6284(const char*, ...);
void fn_802D7018(void*, const char*);
}
// Pop up a message box on the page (formatted fmt/arg) for 4 seconds, with a sound (owns its
// literals).
extern "C" void fn_80063FCC(char* p, const char* fmt, char* arg)
{
    if (F(int, p, 0x3e7c)) return;
    char* text = p + 0x4024;
    fn_801C09A4(lbl_8034CCB4, 0, 1.0f, 0.0f);
    F(int, p, 0x3e7c) = 1;
    F(float, p, 0x3e84) = 4.0f;
    fn_802D3DB4(p + 0x3e88);
    fn_802D3EB8(text);
    fn_802D7018(text, fn_802D6284(fmt, arg));
    fn_802D3DB4(text);
}
