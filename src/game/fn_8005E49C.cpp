#include "port/types.h"
#include "game/widget.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404F64;
extern GP(char) lbl_80404EDC;
extern char lbl_80350A1C[];   // "Warp?"
extern char lbl_80350A24[];   // "You are here:\n%s\nWarp destination:\n%s\n "
extern char lbl_80350A4C[];   // "You are here:"
extern char lbl_80350A5C[];   // "Warp destination:"
extern char lbl_80350A70[];   // "Next"
extern char lbl_80350A78[];   // "OK"
extern char lbl_80350A7C[];   // "Warp"
extern char lbl_8034CC24[];   // "Cancel"
void fn_802D24E4(char*, int, int, int, int, int);
void fn_802D309C(char*, float, float);
void fn_802D3024(char*, float, float);
void fn_802D32EC(char*, float, float, float, float);
void fn_802CE048(char*, float, float, float);
void fn_802CE0A8(char*, int, int, int, int);
void fn_802CDFF0(char*, char*);
char* fn_80054D50(char*, int, int);
int fn_8018E650(char*, char*, ...);   // sprintf
void fn_802D0D3C(char*, int, char*);
void fn_802D0D84(char*, int, float, float);
void fn_802D0E00(char*, int, float, float, float, float);
void fn_802D3130(char*, float, float);
}
#define FONT F(int, F(char*, lbl_80404F64, 0x388c), 0x19c)
#define W(off) ((Widget*)(o + 0x70000 + (off)))
static inline char* LevelName(int id, int which) { return fn_80054D50(lbl_80404EDC + 0x15c, id, which); }

// Build the warp dialog: title "Warp?", a two-row table (current level / chosen destination),
// and the Next (several destinations only), OK/Warp and Cancel buttons (owns its literals).
extern "C" void fn_8005E49C(char* o, int here)
{
    char* t = o + 0x6d6e8;
    fn_802D24E4(t, FONT, 9, 0, 1, 1);
    fn_802D309C(t, 0.5f, 0.5f);
    fn_802D3024(t, 0.5f, 0.5f);
    fn_802D32EC(t, 0.0f, 0.0f, 0.0f, 0.0f);
    fn_802CE048(t, 56.0f, -4.0f, 0.5f);
    fn_802CE0A8(t, 1, 0xff, 2, 2);
    fn_802CDFF0(t, lbl_80350A1C);
    int dest = 0;
    if (F(int, o, 0x757cc)) dest = F(S32*, o, 0x757c8)[F(int, o, 0x757d0)];
    char msg[200];
    char* hn = LevelName(here, 1);
    fn_8018E650(msg, lbl_80350A24, hn, LevelName(dest, 0));
    W(0x3368)->SetOffset(0.0f, -50.0f);
    fn_802D0D3C(t, 0, lbl_80350A4C);
    fn_802D0D84(t, 0, 30.0f, -4.0f);
    fn_802D0E00(t, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    W(0x3554)->SetOffset(0.0f, -20.0f);
    fn_802D0D3C(t, 1, LevelName(here, 1));
    fn_802D0D84(t, 1, 30.0f, -4.0f);
    fn_802D0E00(t, 1, 1.0f, 0.75f, 0.3f, 1.0f);
    W(0x3740)->SetOffset(0.0f, 10.0f);
    fn_802D0D3C(t, 2, lbl_80350A5C);
    fn_802D0D84(t, 2, 30.0f, -4.0f);
    fn_802D0E00(t, 2, 1.0f, 1.0f, 1.0f, 1.0f);
    W(0x392c)->SetOffset(0.0f, 40.0f);
    fn_802D0D3C(t, 3, LevelName(dest, 0));
    fn_802D0D84(t, 3, 30.0f, -4.0f);
    fn_802D0E00(t, 3, 1.0f, 0.75f, 0.3f, 1.0f);
    if (F(int, o, 0x757cc) > 1) W(0x42c8)->SetLabel(lbl_80350A70, FONT, 0x12, 0x12);
    W(0x4808)->SetLabel(!dest ? lbl_80350A78 : lbl_80350A7C, FONT, 0x17, 0x17);
    W(0x4d48)->SetLabel(lbl_8034CC24, FONT, 0x18, 0x18);
    W(0x42c8)->SetOffset(65.0f, 240.0f);
    if (F(int, o, 0x757cc) <= 1) {
        W(0x4808)->SetOffset(110.0f, 234.0f);
        W(0x4d48)->SetOffset(200.0f, 234.0f);
    } else {
        W(0x4808)->SetOffset(155.0f, 234.0f);
        W(0x4d48)->SetOffset(245.0f, 234.0f);
    }
    fn_802D3130(o + 0x74474, 50.0f, 50.0f);
    fn_802D3130(o + 0x749b4, 30.0f, 30.0f);
    fn_802D3130(o + 0x74ef4, 30.0f, 30.0f);
    W(0x42c8)->SetSize(0.8f, 0.8f);
    W(0x4808)->SetSize(0.8f, 0.8f);
    W(0x4d48)->SetSize(0.8f, 0.8f);
}
