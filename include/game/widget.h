#ifndef GAME_WIDGET_H
#define GAME_WIDGET_H
#ifdef TAK2_HOST
#error "game/widget.h: virtual class (matching build only); see docs/port/portable_source.md, Virtual classes"
#endif
// HUD/menu widget: vptr at +0x198 (g++ 2.95 layout: data first). Only the slots used by
// matched code are named; vtable entry offset = 8 + 8 * slot. Text widgets are 0x1ec bytes
// (ctor CTextItem__ctor), sprites 0x19c (ctor CMenuItem__ctor).
struct Widget {
    char data[0x198];
    virtual void s0();
    virtual void Init(void* tex, int id, int, int, int);   // +0x10
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void Refresh();   // +0x38
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void Reset();   // +0x78
    virtual void s15();
    virtual void SetX(float);   // +0x88
    virtual void SetY(float);   // +0x90
    virtual void s18();
    virtual void SetPos(float x, float y);   // +0xa0
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void SetSize(float, float);   // +0xc0 (name guessed: called with (0.8, 0.8))
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void SetScale(float x, float y);   // +0xe0
    virtual void SetOffset(float x, float y);   // +0xe8 (name guessed)
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void SetColor(int r, int g, int b, int a);   // +0x108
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
    virtual void SetRGBA(int, int, int, int);   // +0x170 (name guessed)
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void SetFlags(int);   // +0x190
    virtual void s50();
    virtual void s51();
    virtual void Show();   // +0x1a8
    virtual void s53();
    virtual void Hide();   // +0x1b8
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void SetFont(int, int, int, int);   // +0x1f0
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
    virtual void SetCorners(float, float, float, float, float, float, float, float);   // +0x298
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
    virtual void SetLabel(const char*, int font, int, int);   // +0x330 (name guessed)
    virtual void SetText(const char*);   // +0x338
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void s110();
    virtual void Confirm(const char*, const char*, const char*, int yesId, int noId, void (*)(void), void*);   // +0x380 (name guessed)
    virtual void Ask(const char*, const char*, const char*, const char*, int, int, void (*)(void), int, int);   // +0x388
    virtual void Close();   // +0x390 (name guessed)
    virtual void s114();
    virtual void s115();
    virtual void s116();
    virtual void SetBox(float, float, float, float, float);   // +0x3b0
    virtual void SetTextSize(float);   // +0x3b8 (name guessed)
    virtual void s119(); virtual void s120(); virtual void s121();
    virtual void SetEnabled(int);   // +0x3d8
};
#endif
