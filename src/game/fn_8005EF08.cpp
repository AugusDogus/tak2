#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=0
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Icon { char pad[0x198]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void SetPos(float, float); };
extern "C" {
extern char lbl_8034BB90[];
extern GP(char) lbl_80404F64;
void fn_802D24E4(char*, int, int, int, int, int);
void fn_802D309C(char*, float, float);
void fn_802D32EC(char*, float, float, float, float);
float fn_802D2388(void);
float fn_802D23D4(void);
void fn_802D3130(char*, float, float);
void fn_802CED68(char*, char*);
void fn_802CEDB0(char*, float, float, float);
void fn_802CED8C(char*, float, float, float, float);
void fn_802D2230(char*, char*);
void fn_802D3004(char*, float, float);
void fn_802D31F4(char*, int);
char* fn_802CF224(char*, int);
void fn_802CE8B8(char*, char*, int);
void fn_802D3024(char*, float, float);
void fn_802CF2C4(char*, int, int, int, int);
void fn_80190DEC(char*, const char*);
float fn_802D84D0(char*);
void fn_802CDA1C(char*, float, int);
}
// Show a hint text box: main text and its shadow copy, then up to four inline button icons found in
// the text (^ * + @ { } [ ]) placed after the text before them on the line (owns its literals).
extern "C" void fn_8005EF08(char* hud, char* text)
{
    char* t = hud + 0x757d8;
    fn_802D24E4(t, 0, 0x12345678, 0, 1, 1);
    fn_802D309C(t, 0.5f, 0.5f);
    fn_802D32EC(t, 1.0f, 1.0f, 1.0f, 1.0f);
    float sw = fn_802D2388();
    fn_802D3130(t, sw, fn_802D23D4());
    fn_802CED68(t, text);
    fn_802CEDB0(t, 30.0f, -4.0f, 0.5f);
    fn_802CED8C(t, 1.0f, 1.0f, 1.0f, 1.0f);
    char* t2 = hud + 0x8009c;
    fn_802D2230(hud + 0x7b458, t2);
    fn_802D24E4(t2, F(int, hud, 0x19c), 0x12345678, 0, 1, 1);
    fn_802D309C(t2, 0.5f, 0.35f);
    sw = fn_802D2388();
    fn_802D3130(t2, sw, fn_802D23D4() * 0.2f);
    fn_802D3004(t2, 0.0f, 0.0f);
    fn_802D31F4(t2, -150);
    fn_802D32EC(t2, 0.0f, 0.0f, 0.0f, 0.6f);
    char* slot[4];
    int icon[4];
    char* at[4];
    for (int i = 0; i <= 3; i++) {
        slot[i] = fn_802CF224(t, i);
        if (!slot[i]) {
            fn_802CE8B8(t, lbl_8034BB90, i);
            slot[i] = fn_802CF224(t, i);
        }
    }
    fn_802D3024(t, 0.5f, 1.0f);
    int n = 0;
    if (*text) {
        char* s = text;
        do {
            int k;
            switch ((signed char)*s) {
            case '^': k = 0x16; break;
            case '*': k = 0x18; break;
            case '+': k = 0x17; break;
            case '@': k = 0x19; break;
            case '{': k = 0x1a; break;
            case '}': k = 0x1b; break;
            case '[':
            case ']': k = 0x1c; break;
            default: goto next;
            }
            icon[n] = k;
            at[n] = s;
            n++;
        next:;
        } while (*++s && n <= 3);
    }
    for (int i = 0; i <= 3; i++) {
        if (i >= n || icon[i] == -1) {
            fn_802CF2C4(t, i, 0, 0, -1);
            continue;
        }
        char buf[0x70];
        fn_80190DEC(buf, text);
        buf[at[i] - text] = 0;
        fn_802CED68(t, buf);
        float before = fn_802D84D0(hud + 0x7b458);
        fn_802CED68(t, text);
        float all = fn_802D84D0(hud + 0x7b458);
        float x = fn_802D2388() * 0.5f - all * 0.5f + before;
        int k = icon[i];
        if (k == 0x19) x += 10.0f;
        else if (k >= 0x16 && k <= 0x1c) x += 5.0f;
        float y = -198.0f - (float)i * 28.0f;
        if (k <= 0x1b && k >= 0x1a) y += 2.0f;
        fn_802CF2C4(t, i, F(int, F(char*, lbl_80404F64, 0x388c), 0x19c), icon[i], -1);
        ((Icon*)(slot[i] + 0x204))->SetPos(x - fn_802D2388() * 0.5f, y);
    }
    fn_802CDA1C(t, 0.0f, 1);
}
