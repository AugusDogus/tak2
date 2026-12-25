#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Icon { char pad[0x198]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void SetPos(float, float); };
extern "C" {
extern GP(char) gWorld;
void fn_802D24E4(char*, int, int, int, int, int);
void CMenuItem_SetSize(char*, float, float);
void CMenuItem_SetColor(char*, float, float, float, float);
float GetScreenWidthF(void);
float GetScreenHeightF(void);
void fn_802D3130(char*, float, float);
void BaseMenu_SetMessage(char*, char*);
void fn_802CEDB0(char*, float, float, float);
void fn_802CED8C(char*, float, float, float, float);
void CMenuItem_AddChild(char*, char*);
void CMenuItem_SetPos(char*, float, float);
void fn_802D31F4(char*, int);
char* fn_802CF224(char*, int);
void BaseMenu_AddItem(char*, char*, int);
void fn_802D3024(char*, float, float);
void fn_802CF2C4(char*, int, int, int, int);
char* strcpy(char*, const char*);
float fn_802D84D0(char*);
void fn_802CDA1C(char*, float, int);
}
// Show a hint text box: main text and its shadow copy, then up to four inline button icons found in
// the text (^ * + @ { } [ ]) placed after the text before them on the line.
extern "C" void fn_8005EF08(char* s, char* text)
{
    char* slot[4];
    int icon[4];
    char* at[4];
    char buf[100];
    int i;
    fn_802D24E4(s + 0x757d8, 0, 0x12345678, 0, 1, 1);
    CMenuItem_SetSize(s + 0x757d8, 0.5f, 0.5f);
    CMenuItem_SetColor(s + 0x757d8, 1.0f, 1.0f, 1.0f, 1.0f);
    float sw = GetScreenWidthF();
    fn_802D3130(s + 0x757d8, sw, GetScreenHeightF());
    BaseMenu_SetMessage(s + 0x757d8, text);
    fn_802CEDB0(s + 0x757d8, 30.0f, -4.0f, 0.5f);
    fn_802CED8C(s + 0x757d8, 1.0f, 1.0f, 1.0f, 1.0f);
    CMenuItem_AddChild(s + 0x7b458, s + 0x8009c);
    fn_802D24E4(s + 0x8009c, F(S32, s, 0x19c), 0x12345678, 0, 1, 1);
    CMenuItem_SetSize(s + 0x8009c, 0.5f, 0.35f);
    sw = GetScreenWidthF();
    fn_802D3130(s + 0x8009c, sw, GetScreenHeightF() * 0.2f);
    CMenuItem_SetPos(s + 0x8009c, 0.0f, 0.0f);
    fn_802D31F4(s + 0x8009c, -150);
    CMenuItem_SetColor(s + 0x8009c, 0.0f, 0.0f, 0.0f, 0.6f);
    for (i = 0; i < 4; i++) {
        slot[i] = fn_802CF224(s + 0x757d8, i);
        if (!slot[i]) {
            BaseMenu_AddItem(s + 0x757d8, "", i);
            slot[i] = fn_802CF224(s + 0x757d8, i);
        }
    }
    fn_802D3024(s + 0x757d8, 0.5f, 1.0f);
    int n = 0;
    for (char* p = text; *p && n < 4; p++) {
        switch ((signed char)*p) {
        case '^': icon[n] = 0x16; at[n] = p; n++; break;
        case '*': icon[n] = 0x18; at[n] = p; n++; break;
        case '+': icon[n] = 0x17; at[n] = p; n++; break;
        case '@': icon[n] = 0x19; at[n] = p; n++; break;
        case '{': icon[n] = 0x1a; at[n] = p; n++; break;
        case '}': icon[n] = 0x1b; at[n] = p; n++; break;
        case '[':
        case ']': icon[n] = 0x1c; at[n] = p; n++; break;
        }
    }
    for (i = 0; i < 4; i++) {
        if (i >= n || icon[i] == -1) {
            fn_802CF2C4(s + 0x757d8, i, 0, 0, -1);
            continue;
        }
        strcpy(buf, text);
        buf[at[i] - text] = 0;
        BaseMenu_SetMessage(s + 0x757d8, buf);
        float before = fn_802D84D0(s + 0x7b458);
        BaseMenu_SetMessage(s + 0x757d8, text);
        float all = fn_802D84D0(s + 0x7b458);
        float x = GetScreenWidthF() * 0.5f - all * 0.5f;
        x += before;
        switch (icon[i]) {
        case 0x16: case 0x17: case 0x18: case 0x1a: case 0x1b: case 0x1c: x += 5.0f; break;
        case 0x19: x += 10.0f; break;
        }
        float y = -198.0f - (float)i * 28.0f;
        switch (icon[i]) {
        case 0x1a: case 0x1b: y += 2.0f; break;
        }
        fn_802CF2C4(s + 0x757d8, i, F(S32, F(GP(char), gWorld, 0x388c), 0x19c), icon[i], -1);
        ((Icon*)(slot[i] + 0x204))->SetPos(x - GetScreenWidthF() * 0.5f, y);
    }
    fn_802CDA1C(s + 0x757d8, 0.0f, 1);
}
