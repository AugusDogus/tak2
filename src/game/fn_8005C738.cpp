#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_802CEA2C(void*);
void fn_802CDFF0(void*, const char*);
void BaseMenu_SetMessage(void*, const char*);
void BaseMenu_AddItem(void*, char*, int);
void fn_802CF0E8(void*, int);
void fn_802CDA1C(void*, float, int);
void fn_802CEAD4(void*, int);
void fn_802CED8C(void*, float, float, float, float);
void fn_802CEDB0(void*, float, float, float);
float fn_802D405C(void*);
void fn_802D8B10(void*, float);
void fn_802CF0D8(void*, void*, void*);
}
static inline char* Dlg(char* s) { return s + 0x1c558; }

// Open the screen's message box: title, text, two buttons (texture set + id each), default button
// (the first if `first`, else the second), styling, and the callback with its context (the
// screen itself if none given). Owns its literal pool.
extern "C" void fn_8005C738(char* s, const char* title, const char* text, char* tex1, char* tex2,
                            int id1, int id2, void* cb, void* ctx, int first)
{
    char* d = Dlg(s);
    fn_802CEA2C(d);
    fn_802CDFF0(d, title);
    BaseMenu_SetMessage(d, text);
    BaseMenu_AddItem(d, tex1, id1);
    BaseMenu_AddItem(d, tex2, id2);
    fn_802CF0E8(d, id2);
    fn_802CDA1C(d, 0.75f, 0);
    fn_802CEAD4(d, id2);
    if (first)
        fn_802CF0E8(d, id1);
    else
        fn_802CF0E8(d, id2);
    fn_802CED8C(Dlg(s), 1.0f, 0.75f, 0.3f, 1.0f);
    fn_802CEDB0(Dlg(s), 30.0f, -4.0f, 0.5f);
    fn_802D8B10(s + 0x221d8, fn_802D405C(Dlg(s)) - 40.0f);
    F(int, s, 0x6cf28) = 1;
    if (!ctx) ctx = s;
    fn_802CF0D8(Dlg(s), cb, ctx);
}
