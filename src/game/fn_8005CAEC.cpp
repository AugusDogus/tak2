#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern int lbl_80404E94;
extern char lbl_8034C660[];
void fn_802CD864(void*, int);
void fn_802CDA1C(void*, float, int);
void fn_801C09A4(char*, int, float, float);
}
// Open the screen's second box and play its sound cue (owns its literals).
extern "C" void fn_8005CAEC(char* s)
{
    char* d = s + 0x118b0;
    lbl_80404E94 = 0;
    fn_802CD864(d, 1);
    fn_802CDA1C(d, 0.0f, 0);
    fn_801C09A4(lbl_8034C660, 0, 1.0f, 0.0f);
}
