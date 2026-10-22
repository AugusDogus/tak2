#define F(T, p, off) (*(T*)((char*)(p) + (off)))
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
    virtual void s115();
    virtual void s116();
    virtual void s117();
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void s121();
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
};
struct Card {
    char pad[0xc];
    virtual void c0();
    virtual int Check(int);         // vtable +0x10
};
struct Panel { char pad[0x48]; int cur; char pad2[0x14]; int slot[3]; };
extern "C" {
extern char* lbl_804055B0;
extern Card* lbl_804055C0;
extern char* lbl_80404EDC;              // HUD
extern char* lbl_80404F64;              // game globals
extern char lbl_8034CFF0[];
extern char lbl_8034C6C0[];
extern const float lbl_8034D904[];
extern const float lbl_8034D908[];
void fn_801BC184(float);                // wait
int fn_800743D4(void*);                 // read the save slots
int fn_800746F0(void*, int);            // load a slot
void fn_800680E4(void*, int, int);
void fn_802CDD90(void*, float, int);
void fn_800435B0(void*, int, int);
void fn_802CDFF0(void*, const char*);   // dialog title
void fn_802CF0D8(void*, void (*)(int, Wd*), void*);   // result callback
void fn_800463DC(int, Wd*);
void fn_801BC1C4(void);                 // end task
}

// Memory card action "load": check the card, read the save slots, then load the first used
// slot (in game) or show the file list.
extern "C" void fn_80046F68(Wd* w) {
    F(int, lbl_804055B0, 0x8) = 1;
    w->ShowChecking();
    fn_801BC184(lbl_8034D904[0]);
    int r = lbl_804055C0->Check(0);
    F(int, lbl_804055B0, 0x8) = 0;
    if (r) {
        w->Fail(r);
    } else if ((r = fn_800743D4(F(void*, lbl_80404EDC, 0x54a4))) != 0 && r != 2) {
        w->Fail(r);
    } else {
        fn_802CDD90((char*)w + 0x6548, lbl_8034D908[0], 0);
        int used = 0;
        int first = -1;
        lbl_804055C0->Check(0);
        for (int i = 0; i < 3; i++) {
            if (F(Panel*, lbl_80404EDC, 0x54a4)->slot[i]) {
                if (first == -1) first = i;
                used++;
            }
        }
        if (F(int, lbl_80404F64, 0x3888)) {
            if (used > 0) {
                F(Panel*, lbl_80404EDC, 0x54a4)->cur = first;
                if (fn_800746F0(F(void*, lbl_80404EDC, 0x54a4), first)) w->Fail(4);
                else fn_800680E4(lbl_80404F64, -1, 0);
            } else {
                char* pg = (char*)w + 0x17400;
                fn_800435B0(pg, 0, 1);
                fn_802CDFF0(pg, lbl_8034CFF0);
                fn_802CF0D8((char*)w + 0x220f8, fn_800463DC, w);
                w->Refresh();
            }
        } else {
            char* pg = (char*)w + 0x17400;
            fn_800435B0(pg, 0, 1);
            fn_802CDFF0(pg, lbl_8034C6C0);
            fn_802CF0D8((char*)w + 0x220f8, fn_800463DC, w);
            w->Refresh();
        }
    }
    fn_801BC1C4();
}
