#define F(T, p, off) (*(T*)((char*)(p) + (off)))
// Memory card screen: file slot description, save action, save write. One TU: the three share
// the .rodata pool 0x8034DAE8-0x8034DBD0.
struct Pair { int a, b; };
struct Wd {
    char data[0x198];
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual void s92();
    virtual void s93();
    virtual void s94();
    virtual void s95();
    virtual void s96();
    virtual void s97();
    virtual void s98();
    virtual void s99();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void Fail(int);   // vtable +0x378
    virtual void s111();
    virtual void s112();
    virtual void s113();
    virtual void ShowChecking();   // vtable +0x398
    virtual void Status(const char*, const char*);   // vtable +0x3a0
    virtual void s116();
    virtual void s117();
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void Message(Pair*);   // vtable +0x3d0
    virtual void s122();
    virtual void s123();
    virtual void s124();
    virtual void s125();
    virtual void s126();
    virtual void s127();
    virtual void s128();
    virtual void s129();
    virtual void s130();
    virtual void s131();
    virtual void s132();
    virtual void s133();
    virtual void s134();
    virtual void s135();
    virtual void s136();
    virtual void s137();
    virtual void s138();
    virtual void s139();
    virtual void Refresh();   // vtable +0x468
    virtual void s141();
    virtual void s142();
    virtual void s143();
    virtual void s144();
    virtual void s145();
    virtual void s146();
    virtual void s147();
    virtual void s148();
    virtual void s149();
    virtual void SaveFailed(int);   // vtable +0x4b8
};
struct Card {
    char pad[0xc];
    virtual void c0();
    virtual int Check(int);         // vtable +0x10
};
struct Slots { int s[3]; int& operator[](int i) { return s[i]; } };
struct Panel { char pad[0x48]; int cur; char pad2[0x14]; Slots slot; };
struct Busy { int a, b, flag; };
struct Timer { int a, b, c; unsigned int ms; };
struct Date { int year, month, day, hour, min, sec, h12, order; };
struct SaveInfo { int a; int level; char pad[0x6c]; Date date; char pad2[0xc]; };
struct LevelInfo { char pad[8]; const char* name; char pad2[0x28]; };
extern "C" {
extern char* lbl_80404EDC;              // HUD
extern char* lbl_80404F64;              // game globals
extern LevelInfo lbl_80399440[];        // level table
extern char lbl_8034CFF0[];
extern char lbl_8034D9C4[];             // "All of your save game locations are in use, ..."
extern char lbl_8034DA34[];             // "New adventure"
extern char lbl_8034DA44[];             // "Empty"
extern char lbl_8034DA4C[];             // "No game file to load."
extern char lbl_8034DA64[];             // "Game in Progress"
extern char lbl_8034DA78[];             // "Continue Game"
extern char lbl_8034DA88[];             // "%02d:%02d:%02d AM"
extern char lbl_8034DA9C[];             // "%02d:%02d:%02d PM"
extern char lbl_8034DAB0[];             // "%02d:%02d:%02d"
extern char lbl_8034DAC0[];             // "%s\n%04d/%02d/%02d"
extern char lbl_8034DAD4[];             // "%s\n%02d/%02d/%04d"
int fn_802CF198(void*);                 // focused button
void fn_802CDFF0(void*, const char*);   // dialog title
void fn_802CED68(void*, const char*);   // dialog text
void fn_802D3494(void*, float, float, float, float);   // colour
void fn_800743A4(void*, int);
int fn_80071CEC(void*);                 // slot empty
void fn_800747B0(void*);
void fn_802D30A8(void*, float, float);  // position
int fn_80073C10(void*, SaveInfo*);      // read slot info
int fn_8018E650(char*, const char*, ...);   // sprintf
const char* fn_802D6284(const char*, ...);  // format into a static buffer
void fn_802C8A1C(void*, int, const char*, void*, int);
void fn_802C8E6C(void*, int, float, float);
void fn_802C8DD0(void*, int, float);
void fn_802D8B20(void*, float);
void fn_802C8E28(void*, int, float, float);
extern Busy* lbl_804055B0;
extern Card* lbl_804055C0;
extern char* lbl_80405788;
extern char lbl_8034BB90[];
extern Pair lbl_8034D30C[];             // message id
void fn_801BC144(int);                  // yield
void fn_801BC184(float);                // wait
int fn_800743D4(void*);                 // read the save slots
int fn_800745F4(void*);
int fn_80074358(void*);
void fn_802CDD90(void*, float, int);
void fn_800435B0(void*, int, int);
void fn_802CF0D8(void*, void (*)(int, Wd*), void*);   // result callback
void fn_800463DC(int, Wd*);
void fn_802D32EC(void*, float, float, float, float);   // colour
void fn_802602B8(void*, float);
void fn_80260484(void*);
extern Timer lbl_803D525C;              // frame timer
extern char lbl_8034D1C4[];
int fn_800746F0(void*, int);            // write a slot
int fn_80071A48(void*);
float fn_802D2388(void);                // screen width
float fn_802D23D4(void);                // screen height
void fn_802D3130(void*, float, float);
void fn_800682D0(void*, int, int, int);
}

// File list focus changed: show the description of the focused slot (level and save date).
extern "C" void fn_800476C8(char* w) {
    int r = fn_802CF198(w + 0x220f8);
    if (r == 0x213) {
        char* d = w + 0x2cc04;
        fn_802CDFF0(d, lbl_8034CFF0);
        fn_802CED68(d, lbl_8034D9C4);
        fn_802D3494(w + 0x37710, 1.0f, 1.0f, 1.0f, 0.0f);
        return;
    }
    r -= 0x210;
    if ((unsigned)r > 2) return;
    char* hud = lbl_80404EDC;
    F(int, F(char*, hud, 0x54a4), 0x48) = r;
    fn_800743A4(F(char*, hud, 0x54a4), F(int, F(char*, hud, 0x54a4), 0x48));
    if (fn_80071CEC(F(char*, lbl_80404EDC, 0x54a4))) {
        if (F(int, lbl_80404F64, 0x3888)) {
            fn_800747B0(F(char*, lbl_80404EDC, 0x54a4));
            fn_802CED68(w + 0x2cc04, lbl_8034DA34);
            fn_802CDFF0(w + 0x2cc04, lbl_8034DA34);
        } else {
            fn_802CDFF0(w + 0x2cc04, lbl_8034DA44);
            fn_802CED68(w + 0x2cc04, lbl_8034DA4C);
        }
        fn_802D30A8(w + 0x32884, 0.0f, 0.0f);
        fn_802D3494(w + 0x37710, 1.0f, 1.0f, 1.0f, 0.0f);
        return;
    }
    if (F(int, lbl_80404F64, 0x3888)) fn_802CDFF0(w + 0x2cc04, lbl_8034DA64);
    else fn_802CDFF0(w + 0x2cc04, lbl_8034DA78);
    SaveInfo info;
    if (!fn_80073C10(F(char*, lbl_80404EDC, 0x54a4), &info)) {
        fn_802CED68(w + 0x2cc04, lbl_80399440[info.level].name);
        fn_802D30A8(w + 0x32884, 0.0f, -30.0f);
        Date t = info.date;
        char buf[32];
        int am;
        if (t.hour < 12) {
            am = 1;
            if (t.h12 && t.hour == 0) t.hour = 12;
        } else {
            am = 0;
            if (t.h12 && t.hour > 12) t.hour -= 12;
        }
        if (t.h12) {
            if (am) fn_8018E650(buf, lbl_8034DA88, t.hour, t.min, t.sec);
            else fn_8018E650(buf, lbl_8034DA9C, t.hour, t.min, t.sec);
        } else {
            fn_8018E650(buf, lbl_8034DAB0, t.hour, t.min, t.sec);
        }
        switch (t.order) {
        case 0:
            fn_802C8A1C(w + 0x37710, 0, fn_802D6284(lbl_8034DAC0, buf, t.year, t.month, t.day),
                        F(void*, F(char*, lbl_80404F64, 0x388c), 0x19c), 0x12345678);
            break;
        case 2:
            fn_802C8A1C(w + 0x37710, 0, fn_802D6284(lbl_8034DAD4, buf, t.day, t.month, t.year),
                        F(void*, F(char*, lbl_80404F64, 0x388c), 0x19c), 0x12345678);
            break;
        case 1:
        default:
            fn_802C8A1C(w + 0x37710, 0, fn_802D6284(lbl_8034DAD4, buf, t.month, t.day, t.year),
                        F(void*, F(char*, lbl_80404F64, 0x388c), 0x19c), 0x12345678);
            break;
        }
        fn_802C8E6C(w + 0x37710, 0, 0.7f, 0.7f);
        fn_802C8DD0(w + 0x37710, 0, 0.0f);
        fn_802D8B20(w + 0x37bf4, 0.5f);
        if (t.h12) fn_802C8E28(w + 0x37710, 0, -20.0f, 100.0f);
        else fn_802C8E28(w + 0x37710, 0, 0.0f, 100.0f);
    }
    fn_802D3494(w + 0x37710, 1.0f, 1.0f, 1.0f, 1.0f);
}

extern "C" const char lbl_8034DB04[] = "Save Game";   // also used by fn_8005DB84

// Memory card action "save": check the card and open the slot list, or save straight away when
// autosaving.
extern "C" void fn_80047B48(Wd* w) {
    if (!F(int, lbl_80404F64, 0x3884)) {
        fn_801BC144(0);
        lbl_804055B0->flag = 1;
        w->ShowChecking();
        fn_801BC184(2.0f);
        int r = lbl_804055C0->Check(0);
        lbl_804055B0->flag = 0;
        if (!r) {
            char* hud = lbl_80404EDC;
            F(int, hud, 0xe0) = 1;
            r = fn_800743D4(F(void*, hud, 0x54a4));
            if (r == 0 || r == 2) {
                r = lbl_804055C0->Check(0);
                if (r == 2) r = fn_800745F4(F(void*, lbl_80404EDC, 0x54a4));
            }
        }
        if (r) {
            w->Fail(r);
            return;
        }
        fn_802CDD90((char*)w + 0x6548, 0.2f, 0);
        char* pg = (char*)w + 0x17400;
        fn_800435B0(pg, 0, 1);
        fn_802CDFF0(pg, lbl_8034DB04);
        fn_802CF0D8((char*)w + 0x220f8, fn_800463DC, w);
        fn_802D32EC(pg, 0.0f, 0.0f, 0.0f, 0.0f);
        fn_802D32EC((char*)w + 0x1a310, 1.0f, 1.0f, 1.0f, 1.0f);
        w->Refresh();
        fn_802602B8(lbl_80405788 + 0xcc, 0.0f);
        fn_80260484(lbl_80405788 + 0xcc);
    } else {
        fn_801BC144(0);
        lbl_804055B0->flag = 1;
        w->Status(lbl_8034BB90, "Autosave in progress");
        fn_801BC184(2.0f);
        int r = lbl_804055C0->Check(0);
        lbl_804055B0->flag = 0;
        if (r) {
            w->Status(lbl_8034BB90, "PROBLEM:  Autosave failed.");
            F(int, lbl_80404EDC, 0xe0) = 0;
            return;
        }
        char* hud = lbl_80404EDC;
        F(int, hud, 0xe0) = 1;
        r = fn_800743D4(F(void*, hud, 0x54a4));
        if (r == 2) {
            fn_80074358(F(void*, lbl_80404EDC, 0x54a4));
            lbl_804055C0->Check(0);
            r = fn_800745F4(F(void*, lbl_80404EDC, 0x54a4));
            F(int, F(char*, lbl_80404EDC, 0x54a4), 0x48) = 0;
        }
        if (r) {
            w->Status(lbl_8034BB90, "PROBLEM:  Autosave failed.");
            return;
        }
        Panel* pn = F(Panel*, lbl_80404EDC, 0x54a4);
        pn->slot[pn->cur] = 1;
        fn_802CDD90((char*)w + 0x19c, 0.2f, 0);
        Pair m = lbl_8034D30C[0];
        w->Message(&m);
    }
}

// Save into the selected slot (or autosave): wait for the card, write, report the result.
extern "C" void fn_80047EC0(Wd* w) {
    Panel* pn = F(Panel*, lbl_80404EDC, 0x54a4);
    switch (pn->cur + 0x210) {
    case 0x210: pn->cur = 0; break;
    case 0x211: pn->cur = 1; break;
    case 0x212: pn->cur = 2; break;
    }
    lbl_804055B0->flag = 1;
    if (!F(int, lbl_80404F64, 0x3884)) {
        float t = 1.5f;
        w->ShowChecking();
        int r = lbl_804055C0->Check(0);
        while (t > 0.0f && !r) {
            fn_801BC144(0);
            t -= (float)lbl_803D525C.ms * 0.001f;
            r = lbl_804055C0->Check(0);
        }
        fn_802CDD90((char*)w + 0x6548, 0.2f, 0);
        if (!r) {
            r = fn_800746F0(F(Panel*, lbl_80404EDC, 0x54a4), F(Panel*, lbl_80404EDC, 0x54a4)->cur);
            if (!r) {
                t = 1.5f;
                w->Status("Saving Game", lbl_8034D1C4);
                r = fn_800746F0(F(Panel*, lbl_80404EDC, 0x54a4), F(Panel*, lbl_80404EDC, 0x54a4)->cur);
                while (t > 0.0f && !r) {
                    fn_801BC144(0);
                    t -= (float)lbl_803D525C.ms * 0.001f;
                    r = fn_800746F0(F(Panel*, lbl_80404EDC, 0x54a4), F(Panel*, lbl_80404EDC, 0x54a4)->cur);
                }
                if (!r) {
                    fn_800743A4(F(Panel*, lbl_80404EDC, 0x54a4), F(Panel*, lbl_80404EDC, 0x54a4)->cur);
                    r = fn_80071A48(F(Panel*, lbl_80404EDC, 0x54a4));
                    if (!r) {
                        Panel* p = F(Panel*, lbl_80404EDC, 0x54a4);
                        p->slot[p->cur] = 0;
                    }
                }
            }
        }
        lbl_804055B0->flag = 0;
        fn_802CDD90((char*)w + 0x19c, 0.2f, 0);
        fn_802CDD90((char*)w + 0x6548, 0.2f, 0);
        if (r) {
            w->SaveFailed(r);
            return;
        }
        fn_802602B8(lbl_80405788 + 0xcc, 0.0f);
        fn_80260484(lbl_80405788 + 0xcc);
        w->Status("Saving Successful!", "Your game has been saved.");
        float x = fn_802D2388() * 0.5f;
        fn_802D3130((char*)w + 0x19c, x, fn_802D23D4() * 0.33f);
        lbl_804055B0->flag = 1;
        fn_801BC184(3.0f);
        fn_802CDD90((char*)w + 0x19c, 0.2f, 0);
        char* g = lbl_80404F64;
        F(int, F(char*, g, 0x388c), 0x6cf28) = 0;
        fn_800682D0(g, 1, 1, 1);
        lbl_804055B0->flag = 0;
    } else {
        float t = 1.0f;
        int r = lbl_804055C0->Check(0);
        while (t > 0.0f && !r) {
            fn_801BC144(0);
            t -= (float)lbl_803D525C.ms * 0.001f;
            r = lbl_804055C0->Check(0);
        }
        if (!r) {
            fn_800743A4(F(Panel*, lbl_80404EDC, 0x54a4), F(Panel*, lbl_80404EDC, 0x54a4)->cur);
            r = fn_80071A48(F(Panel*, lbl_80404EDC, 0x54a4));
            Panel* p = F(Panel*, lbl_80404EDC, 0x54a4);
            p->slot[p->cur] = 0;
        }
        lbl_804055B0->flag = 0;
        if (r) {
            w->Status(lbl_8034BB90, "PROBLEM:  Autosave failed.");
            F(int, lbl_80404EDC, 0xe0) = 0;
            return;
        }
        w->Status(lbl_8034BB90, "Autosave completed.");
        F(int, lbl_80404EDC, 0xe0) = 1;
        fn_801BC184(3.0f);
        fn_802CDD90((char*)w + 0x19c, 0.2f, 0);
        F(int, F(char*, lbl_80404F64, 0x388c), 0x6cf28) = 0;
    }
}
