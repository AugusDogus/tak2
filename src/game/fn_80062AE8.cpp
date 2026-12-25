#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
// Card table entry (0x28 bytes): ingredient counts, flags, name and description.
struct Card { char pad[8]; U16 need[3]; char pad2[2]; S32 special; S32 found; char pad3[8]; GP(char) name; GP(char) desc; };
extern "C" {
extern GP(char) gWorld;
extern Card lbl_8039A5CC[];
void fn_80064074(char*, int);
char* CMenuItem_Printf(const char*, ...);           // format into a static buffer
void CTextItem_SetText(char*, const char*);          // set text
void fn_802D3E30(char*);                 // hide
void fn_802D3DB4(char*);                 // show
void fn_802D8A88(char*, float);
void fn_802D3010(char*, F32*, F32*); // get position; out a2=1 a3=1
void CMenuItem_SetPos(char*, float, float);   // set position
void fn_802D2FB0(char*, int, int, int, int);
}
static inline char* Player0() {
    char* g = gWorld;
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
    CTextItem_SetText(o + 0x364, CMenuItem_Printf("%d", (unsigned)F(float, F(char*, p, 0x5bf8), 0xe4)));
    CTextItem_SetText(o + 0x6ec, CMenuItem_Printf("%d", (unsigned)F(float, F(char*, p, 0x5bf8), 0xd8)));
    CTextItem_SetText(o + 0xa74, CMenuItem_Printf("%d", (unsigned)F(float, F(char*, p, 0x5bf8), 0xcc)));
    if (F(int, o, 0x1b4)) {
        fn_802D3E30(o + 0x3c90);
        CTextItem_SetText(o + 0x23cc, "Exit Card");
        fn_802D8A88(o + 0x23cc, 28.0f);
        fn_802D3E30(o + 0x16f8);
        fn_802D3E30(o + 0x18e4);
        fn_802D3E30(o + 0x3484);
        CTextItem_SetText(o + 0x2044, "Mix");
        CTextItem_SetText(o + 0x150c, CMenuItem_Printf("%d", F(int, o, 0x1b8)));
        CTextItem_SetText(o + 0x1184, CMenuItem_Printf("%d", F(int, o, 0x1bc)));
        CTextItem_SetText(o + 0xdfc, CMenuItem_Printf("%d", F(int, o, 0x1c0)));
        float x, y;
        int sel = F(int, o, 0x1c4);
        if (sel == 0) fn_802D3010(o + 0x1370, &x, &y);   // out a2=1 a3=1
        else if (sel == 1) fn_802D3010(o + 0xfe8, &x, &y);   // out a2=1 a3=1
        else if (sel == 2) fn_802D3010(o + 0xc60, &x, &y);   // out a2=1 a3=1
        CMenuItem_SetPos(o + 0x3620, x, y - 70.0f + 25.0f);
        CMenuItem_SetPos(o + 0x37bc, x, y + 70.0f - 25.0f);
        CMenuItem_SetPos(o + 0x3958, x - 70.0f + 25.0f, y + 20.0f);
        CMenuItem_SetPos(o + 0x3af4, x + 70.0f - 25.0f, y + 20.0f);
        fn_802D3DB4(o + 0x3620);
        fn_802D3DB4(o + 0x37bc);
        fn_802D3DB4(o + 0x3958);
        fn_802D3DB4(o + 0x3af4);
        fn_802D2FB0(o + 0x2230, 0x16, 0, 1, 1);
        return;
    }
    CTextItem_SetText(o + 0x23cc, "Back");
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
        CTextItem_SetText(o + 0x16f8, "Universal Card");
        CTextItem_SetText(o + 0x18e4, "Try your hand at mixing your own formula");
        CTextItem_SetText(o + 0x2044, "Use");
        CTextItem_SetText(o + 0xdfc, "?");
        CTextItem_SetText(o + 0x1184, "?");
        CTextItem_SetText(o + 0x150c, "?");
        return;
    }
    CTextItem_SetText(o + 0x2044, "Mix");
    if (lbl_8039A5CC[F(int, o, 0x1a8)].found) {
        CTextItem_SetText(o + 0xdfc, CMenuItem_Printf("%d", lbl_8039A5CC[F(int, o, 0x1a8)].need[0]));
        CTextItem_SetText(o + 0x1184, CMenuItem_Printf("%d", lbl_8039A5CC[F(int, o, 0x1a8)].need[1]));
        CTextItem_SetText(o + 0x150c, CMenuItem_Printf("%d", lbl_8039A5CC[F(int, o, 0x1a8)].need[2]));
    } else {
        CTextItem_SetText(o + 0xdfc, "?");
        CTextItem_SetText(o + 0x1184, "?");
        CTextItem_SetText(o + 0x150c, "?");
    }
    CTextItem_SetText(o + 0x16f8, lbl_8039A5CC[F(int, o, 0x1a8)].name);
    CTextItem_SetText(o + 0x18e4, lbl_8039A5CC[F(int, o, 0x1a8)].desc);
    if (lbl_8039A5CC[F(int, o, 0x1a8)].special) fn_802D3DB4(o + 0x3c90);
    else fn_802D3E30(o + 0x3c90);
}
