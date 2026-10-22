#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "game/widget.h"
extern "C" {
extern GP(char) lbl_80404F64;
extern GP(char) lbl_80404EDC;
void* fn_801BB8D8(int);                 // new
Widget* fn_802D6D08(void*);             // text widget ctor
Widget* fn_802D208C(void*);             // sprite widget ctor
extern F32 lbl_80346E54[], lbl_80346E58[], lbl_80346E5C[], lbl_80346E60[], lbl_80346E64[], lbl_80346E68[];
extern F32 lbl_80346E6C[], lbl_80346E70[], lbl_80346E74[], lbl_80346E78[], lbl_80346E7C[], lbl_80346E80[];
extern F32 lbl_80346E84[], lbl_80346E88[], lbl_80346E8C[], lbl_80346E90[], lbl_80346E94[], lbl_80346E98[];
extern F32 lbl_80346E9C[];
extern char lbl_80346E20[], lbl_80346E30[], lbl_80346E3C[], lbl_80346E4C[], lbl_80346DE4[], lbl_80346DF8[];
}
#define DINKY(off) F(Widget*, F(char*, lbl_80404EDC, 0xdc), off)
#define K(a) lbl_80346##a[0]

// Script: build the dinky-game HUD widgets (titles, labels, button sprites), all hidden.
extern "C" void fn_80021838(void) {
    { char* st = F(char*, lbl_80404EDC, 0xdc); F(Widget*, st, 0x88) = fn_802D6D08(fn_801BB8D8(0x1ec)); }
    DINKY(0x88)->SetFont(1, 0xff, 2, 2);
    DINKY(0x88)->SetColor(0xff, 0xff, 0xff, 0xff);
    DINKY(0x88)->SetBox(K(E54), K(E58), K(E5C), K(E60), K(E60));
    DINKY(0x88)->SetScale(K(E5C), K(E5C));
    DINKY(0x88)->SetPos(K(E64), K(E68));
    DINKY(0x88)->Hide();
    { char* st = F(char*, lbl_80404EDC, 0xdc); F(Widget*, st, 0x98) = fn_802D6D08(fn_801BB8D8(0x1ec)); }
    DINKY(0x98)->SetFont(1, 0xff, 2, 2);
    DINKY(0x98)->SetColor(0xff, 0xff, 0xff, 0xff);
    DINKY(0x98)->SetBox(K(E6C), K(E58), K(E5C), K(E60), K(E60));
    DINKY(0x98)->SetScale(K(E5C), K(E5C));
    DINKY(0x98)->SetPos(K(E70), K(E74));
    DINKY(0x98)->SetText(lbl_80346E20);
    DINKY(0x98)->Hide();
    { char* st = F(char*, lbl_80404EDC, 0xdc); F(Widget*, st, 0x9c) = fn_802D6D08(fn_801BB8D8(0x1ec)); }
    DINKY(0x9c)->SetFont(1, 0xff, 2, 2);
    DINKY(0x9c)->SetColor(0xff, 0xff, 0xff, 0xff);
    DINKY(0x9c)->SetBox(K(E6C), K(E58), K(E5C), K(E60), K(E60));
    DINKY(0x9c)->SetScale(K(E5C), K(E5C));
    DINKY(0x9c)->SetPos(K(E78), K(E74));
    DINKY(0x9c)->SetText(lbl_80346E20);
    DINKY(0x9c)->Hide();
    { char* st = F(char*, lbl_80404EDC, 0xdc); F(Widget*, st, 0xa0) = fn_802D6D08(fn_801BB8D8(0x1ec)); }
    DINKY(0xa0)->SetFont(1, 0xff, 2, 2);
    DINKY(0xa0)->SetColor(0xff, 0xff, 0xff, 0xff);
    DINKY(0xa0)->SetBox(K(E6C), K(E58), K(E5C), K(E60), K(E60));
    DINKY(0xa0)->SetScale(K(E5C), K(E5C));
    DINKY(0xa0)->SetPos(K(E78), K(E7C));
    DINKY(0xa0)->SetText(lbl_80346E30);
    DINKY(0xa0)->Hide();
    { char* st = F(char*, lbl_80404EDC, 0xdc); F(Widget*, st, 0xa4) = fn_802D6D08(fn_801BB8D8(0x1ec)); }
    DINKY(0xa4)->SetFont(1, 0xff, 2, 2);
    DINKY(0xa4)->SetColor(0xff, 0xff, 0xff, 0xff);
    DINKY(0xa4)->SetBox(K(E6C), K(E58), K(E5C), K(E60), K(E60));
    DINKY(0xa4)->SetScale(K(E5C), K(E5C));
    DINKY(0xa4)->SetPos(K(E70), K(E7C));
    DINKY(0xa4)->SetText(lbl_80346E3C);
    DINKY(0xa4)->Hide();
    { char* st = F(char*, lbl_80404EDC, 0xdc); F(Widget*, st, 0xa8) = fn_802D208C(fn_801BB8D8(0x19c)); }
    DINKY(0xa8)->Init(F(void*, F(char*, lbl_80404F64, 0x388c), 0x19c), 0x16, 0, 1, 1);
    DINKY(0xa8)->Reset();
    DINKY(0xa8)->SetScale(K(E60), K(E60));
    DINKY(0xa8)->SetPos(K(E80), K(E84));
    DINKY(0xa8)->SetFlags(0x1000);
    DINKY(0xa8)->Hide();
    DINKY(0xa8)->Refresh();
    { char* st = F(char*, lbl_80404EDC, 0xdc); F(Widget*, st, 0xb4) = fn_802D6D08(fn_801BB8D8(0x1ec)); }
    DINKY(0xb4)->SetFont(1, 0xff, 2, 2);
    DINKY(0xb4)->SetColor(0xff, 0xff, 0xff, 0xff);
    DINKY(0xb4)->SetBox(K(E88), K(E58), K(E60), K(E60), K(E60));
    DINKY(0xb4)->SetScale(K(E60), K(E60));
    DINKY(0xb4)->SetPos(K(E8C), K(E54));
    DINKY(0xb4)->SetText(lbl_80346DE4);
    DINKY(0xb4)->Hide();
    { char* st = F(char*, lbl_80404EDC, 0xdc); F(Widget*, st, 0xac) = fn_802D208C(fn_801BB8D8(0x19c)); }
    DINKY(0xac)->Init(F(void*, F(char*, lbl_80404F64, 0x388c), 0x19c), 0x17, 0, 1, 1);
    DINKY(0xac)->Reset();
    DINKY(0xac)->SetScale(K(E60), K(E60));
    DINKY(0xac)->SetPos(K(E80), K(E90));
    DINKY(0xac)->SetFlags(0x1000);
    DINKY(0xac)->Hide();
    DINKY(0xac)->Refresh();
    { char* st = F(char*, lbl_80404EDC, 0xdc); F(Widget*, st, 0xb8) = fn_802D6D08(fn_801BB8D8(0x1ec)); }
    DINKY(0xb8)->SetFont(1, 0xff, 2, 2);
    DINKY(0xb8)->SetColor(0xff, 0xff, 0xff, 0xff);
    DINKY(0xb8)->SetBox(K(E88), K(E58), K(E60), K(E60), K(E60));
    DINKY(0xb8)->SetScale(K(E60), K(E60));
    DINKY(0xb8)->SetPos(K(E8C), K(E94));
    DINKY(0xb8)->SetText(lbl_80346DF8);
    DINKY(0xb8)->Hide();
    { char* st = F(char*, lbl_80404EDC, 0xdc); F(Widget*, st, 0xb0) = fn_802D208C(fn_801BB8D8(0x19c)); }
    DINKY(0xb0)->Init(F(void*, F(char*, lbl_80404F64, 0x388c), 0x19c), 0x19, 0, 1, 1);
    DINKY(0xb0)->Reset();
    DINKY(0xb0)->SetScale(K(E60), K(E60));
    DINKY(0xb0)->SetPos(K(E80), K(E98));
    DINKY(0xb0)->SetFlags(0x1000);
    DINKY(0xb0)->Hide();
    DINKY(0xb0)->Refresh();
    { char* st = F(char*, lbl_80404EDC, 0xdc); F(Widget*, st, 0xbc) = fn_802D6D08(fn_801BB8D8(0x1ec)); }
    DINKY(0xbc)->SetFont(1, 0xff, 2, 2);
    DINKY(0xbc)->SetColor(0xff, 0xff, 0xff, 0xff);
    DINKY(0xbc)->SetBox(K(E88), K(E58), K(E60), K(E60), K(E60));
    DINKY(0xbc)->SetScale(K(E60), K(E60));
    DINKY(0xbc)->SetPos(K(E8C), K(E9C));
    DINKY(0xbc)->SetText(lbl_80346E4C);
    DINKY(0xbc)->Hide();
}
