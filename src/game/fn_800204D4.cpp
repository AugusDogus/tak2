#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404F64;
extern GP(char) lbl_80404EDC;
int fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);

extern char lbl_80346BBC[], lbl_80346BD0[], lbl_80346C24[], lbl_80346C34[], lbl_80346C48[];
void fn_8005CBE4(void);
}
struct Hud {
    char pad[0x198];
    virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3(); virtual void p4(); virtual void p5(); virtual void p6(); virtual void p7(); virtual void p8(); virtual void p9(); virtual void p10(); virtual void p11(); virtual void p12(); virtual void p13(); virtual void p14(); virtual void p15(); virtual void p16(); virtual void p17(); virtual void p18(); virtual void p19(); virtual void p20(); virtual void p21(); virtual void p22(); virtual void p23(); virtual void p24(); virtual void p25(); virtual void p26(); virtual void p27(); virtual void p28(); virtual void p29(); virtual void p30(); virtual void p31(); virtual void p32(); virtual void p33(); virtual void p34(); virtual void p35(); virtual void p36(); virtual void p37(); virtual void p38(); virtual void p39(); virtual void p40(); virtual void p41(); virtual void p42(); virtual void p43(); virtual void p44(); virtual void p45(); virtual void p46(); virtual void p47(); virtual void p48(); virtual void p49(); virtual void p50(); virtual void p51(); virtual void p52(); virtual void p53(); virtual void p54(); virtual void p55(); virtual void p56(); virtual void p57(); virtual void p58(); virtual void p59(); virtual void p60(); virtual void p61(); virtual void p62(); virtual void p63(); virtual void p64(); virtual void p65(); virtual void p66(); virtual void p67(); virtual void p68(); virtual void p69(); virtual void p70(); virtual void p71(); virtual void p72(); virtual void p73(); virtual void p74(); virtual void p75(); virtual void p76(); virtual void p77(); virtual void p78(); virtual void p79(); virtual void p80(); virtual void p81(); virtual void p82(); virtual void p83(); virtual void p84(); virtual void p85(); virtual void p86(); virtual void p87(); virtual void p88(); virtual void p89(); virtual void p90(); virtual void p91(); virtual void p92(); virtual void p93(); virtual void p94(); virtual void p95(); virtual void p96(); virtual void p97(); virtual void p98(); virtual void p99(); virtual void p100(); virtual void p101(); virtual void p102(); virtual void p103(); virtual void p104(); virtual void p105(); virtual void p106(); virtual void p107(); virtual void p108(); virtual void p109(); virtual void p110(); virtual void p111();
    virtual void Ask(const char*, const char*, const char*, const char*, int, int, void (*)(void), int, int);   // +0x388
};

// Script: ask "Restart the Temple?" (Restart / Return to Challenge or Free Mode).
extern "C" void fn_800204D4(void) {
    char* g2 = lbl_80404EDC;
    F(int, g2, 0xc0) = 0;
    if (F(int, F(char*, g2, 0xdc), 0x84))
        F(Hud*, lbl_80404F64, 0x388c)->Ask(lbl_80346BBC, lbl_80346BD0, lbl_80346C24, lbl_80346C34, 0x181, 0x17d, fn_8005CBE4, 0, 0);
    else
        F(Hud*, lbl_80404F64, 0x388c)->Ask(lbl_80346BBC, lbl_80346BD0, lbl_80346C24, lbl_80346C48, 0x181, 0x17d, fn_8005CBE4, 0, 0);
}
