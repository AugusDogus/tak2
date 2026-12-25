#include "port/types.h"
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
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual void s113();
    virtual void s114();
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
    virtual void Refresh();   // vtable +0x3f0
};
struct Entry { char name[0x18]; char key[0x20]; S32 value; S32 flag; };
struct Store { S32 a, b; S32 count; Entry e[0x140]; };
struct Trigger { GP(const char) name; S32 value; char p8; unsigned char kind; char pa[0x18 - 0xa]; S32 count; char p1c[8]; S32 event; };
extern "C" {
extern Trigger lbl_8039AAD0[];
extern char lbl_8034F4EC[];             // end marker
extern GP(char) gWorld;              // game globals
int strcasecmp(const char*, const char*);   // strcmp
int strcmp(const char*, const char*);
int PersistentData__TallyDataByNameImpl(Store*, const char*);
int fn_8006D5D8(void*, int, int);      // fire a game event
}

// A flag-store entry changed: fire the trigger whose name/value/count it now matches.
extern "C" void fn_800551B0(Store* s, Entry* e) {
    int i = 0;
    if (!e) return;
    for (; strcmp(lbl_8039AAD0[i].name, lbl_8034F4EC); i++) {
        if (strcasecmp(lbl_8039AAD0[i].name, e->name)) continue;
        if (lbl_8039AAD0[i].value == -1) {
            if (PersistentData__TallyDataByNameImpl(s, e->name) != lbl_8039AAD0[i].count) continue;
            fn_8006D5D8(gWorld, lbl_8039AAD0[i].event, 2);
            return;
        }
        if (lbl_8039AAD0[i].value != e->value) {
            if (e->value != -1) continue;
            if ((unsigned int)(lbl_8039AAD0[i].kind - 1) > 1) continue;
        }
        if (e->flag != lbl_8039AAD0[i].count) return;
        (*(GP(Wd)*)(gWorld + 0x388c))->Refresh();
        if (lbl_8039AAD0[i].event) fn_8006D5D8(gWorld, lbl_8039AAD0[i].event, 2);
        return;
    }
}
