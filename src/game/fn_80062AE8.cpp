#include "port/types.h"
// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
// Card table entry (0x28 bytes): ingredient counts, flags, name and description.
struct Card { char pad[8]; U16 need[3]; char pad2[2]; S32 special; S32 found; char pad3[8]; GP(char) name; GP(char) desc; };
extern "C" {
extern GP(char) lbl_80404F64;
extern Card lbl_8039A5CC[];
void fn_80064074(char*, int);
char* fn_802D6284(const char*, ...);           // format into a static buffer
void fn_802D7018(char*, const char*);          // set text
void fn_802D3E30(char*);                 // hide
void fn_802D3DB4(char*);                 // show
void fn_802D8A88(char*, float);
void fn_802D3010(char*, F32*, F32*); // get position; out a2=1 a3=1
void fn_802D3004(char*, float, float);   // set position
void fn_802D2FB0(char*, int, int, int, int);
}
static inline char* Player0() {
    char* g = lbl_80404F64;
    char* p = 0;
    if (F(unsigned, g, 0x3e4)) p = F(char*, g, 0x3dc);
    return p;
}

// Refresh the card-mixing screen: the player's three ingredient counts (+0x5bf8 -> +0xe4/+0xd8/
// +0xcc); in mixing mode (+0x1b4) the chosen ingredient amounts (+0x1b8..) with the four arrows
// placed around the selected slot (+0x1c4), otherwise the selected card (+0x1a8): its recipe
// (or "?" if not yet found), name/description, or the universal card when none is selected.
extern "C" void fn_80062AE8(char* o)
{
    if (!F(int, o, 0x3e7c)) fn_80064074(o, 0);
    char* p = Player0();
    fn_802D7018(o + 0x364, fn_802D6284("%d", (unsigned)F(float, F(char*, p, 0x5bf8), 0xe4)));
    fn_802D7018(o + 0x6ec, fn_802D6284("%d", (unsigned)F(float, F(char*, p, 0x5bf8), 0xd8)));
    fn_802D7018(o + 0xa74, fn_802D6284("%d", (unsigned)F(float, F(char*, p, 0x5bf8), 0xcc)));
    if (F(int, o, 0x1b4)) {
        fn_802D3E30(o + 0x3c90);
        fn_802D7018(o + 0x23cc, "Exit Card");
        fn_802D8A88(o + 0x23cc, 28.0f);
        fn_802D3E30(o + 0x16f8);
        fn_802D3E30(o + 0x18e4);
        fn_802D3E30(o + 0x3484);
        fn_802D7018(o + 0x2044, "Mix");
        fn_802D7018(o + 0x150c, fn_802D6284("%d", F(int, o, 0x1b8)));
        fn_802D7018(o + 0x1184, fn_802D6284("%d", F(int, o, 0x1bc)));
        fn_802D7018(o + 0xdfc, fn_802D6284("%d", F(int, o, 0x1c0)));
        float x, y;
        int sel = F(int, o, 0x1c4);
        if (sel == 0) fn_802D3010(o + 0x1370, &x, &y);   // out a2=1 a3=1
        else if (sel == 1) fn_802D3010(o + 0xfe8, &x, &y);   // out a2=1 a3=1
        else if (sel == 2) fn_802D3010(o + 0xc60, &x, &y);   // out a2=1 a3=1
        fn_802D3004(o + 0x3620, x, y - 70.0f + 25.0f);
        fn_802D3004(o + 0x37bc, x, y + 70.0f - 25.0f);
        fn_802D3004(o + 0x3958, x - 70.0f + 25.0f, y + 20.0f);
        fn_802D3004(o + 0x3af4, x + 70.0f - 25.0f, y + 20.0f);
        fn_802D3DB4(o + 0x3620);
        fn_802D3DB4(o + 0x37bc);
        fn_802D3DB4(o + 0x3958);
        fn_802D3DB4(o + 0x3af4);
        fn_802D2FB0(o + 0x2230, 0x16, 0, 1, 1);
        return;
    }
    fn_802D7018(o + 0x23cc, "Back");
    fn_802D8A88(o + 0x23cc, 40.0f);
    fn_802D3DB4(o + 0x16f8);
    fn_802D3DB4(o + 0x18e4);
    fn_802D3DB4(o + 0x3484);
    fn_802D3E30(o + 0x3620);
    fn_802D3E30(o + 0x37bc);
    fn_802D3E30(o + 0x3958);
    fn_802D3E30(o + 0x3af4);
    fn_802D2FB0(o + 0x2230, 0x16, 0, 1, 1);
    if (!F(int, o, 0x1a4)) {
        fn_802D3E30(o + 0x1ad0);
        fn_802D3E30(o + 0x314c);
        fn_802D3E30(o + 0x3c90);
        fn_802D7018(o + 0x16f8, "Universal Card");
        fn_802D7018(o + 0x18e4, "Try your hand at mixing your own formula");
        fn_802D7018(o + 0x2044, "Use");
        fn_802D7018(o + 0xdfc, "?");
        fn_802D7018(o + 0x1184, "?");
        fn_802D7018(o + 0x150c, "?");
        return;
    }
    fn_802D7018(o + 0x2044, "Mix");
    if (lbl_8039A5CC[F(int, o, 0x1a8)].found) {
        fn_802D7018(o + 0xdfc, fn_802D6284("%d", lbl_8039A5CC[F(int, o, 0x1a8)].need[0]));
        fn_802D7018(o + 0x1184, fn_802D6284("%d", lbl_8039A5CC[F(int, o, 0x1a8)].need[1]));
        fn_802D7018(o + 0x150c, fn_802D6284("%d", lbl_8039A5CC[F(int, o, 0x1a8)].need[2]));
    } else {
        fn_802D7018(o + 0xdfc, "?");
        fn_802D7018(o + 0x1184, "?");
        fn_802D7018(o + 0x150c, "?");
    }
    fn_802D7018(o + 0x16f8, lbl_8039A5CC[F(int, o, 0x1a8)].name);
    fn_802D7018(o + 0x18e4, lbl_8039A5CC[F(int, o, 0x1a8)].desc);
    if (lbl_8039A5CC[F(int, o, 0x1a8)].special) fn_802D3DB4(o + 0x3c90);
    else fn_802D3E30(o + 0x3c90);
}
