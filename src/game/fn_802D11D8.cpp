extern "C" {
extern char lbl_80389498[];
extern char lbl_803895A0[];
void fn_802C68A4(void*);
}
extern "C" char* fn_802D11D8(char* o)
{
    *(char**)(o + 0xb44) = lbl_80389498;
    char* p = o + 0x3c4;
    fn_802C68A4(o);
    int n = 3;
    *(char**)(o + 0x2c) = lbl_803895A0;
    fn_802C68A4(o + 0x34);
    fn_802C68A4(o + 0x64);
    fn_802C68A4(o + 0x94);
    fn_802C68A4(o + 0xc4);
    fn_802C68A4(o + 0xf4);
    fn_802C68A4(o + 0x124);
    fn_802C68A4(o + 0x154);
    fn_802C68A4(o + 0x184);
    fn_802C68A4(o + 0x1b4);
    fn_802C68A4(o + 0x1e4);
    fn_802C68A4(o + 0x214);
    fn_802C68A4(o + 0x244);
    fn_802C68A4(o + 0x274);
    fn_802C68A4(o + 0x2a4);
    fn_802C68A4(o + 0x2d4);
    fn_802C68A4(o + 0x304);
    fn_802C68A4(o + 0x334);
    fn_802C68A4(o + 0x364);
    fn_802C68A4(o + 0x394);
    do {
        fn_802C68A4(p);
        fn_802C68A4(p + 0x30);
        fn_802C68A4(p + 0x60);
        fn_802C68A4(p + 0x90);
        fn_802C68A4(p + 0xc0);
        fn_802C68A4(p + 0xf0);
        fn_802C68A4(p + 0x120);
        fn_802C68A4(p + 0x150);
        p += 0x180;
    } while (n--);
    p = o + 0x9c4;
    n = 3;
    do {
        fn_802C68A4(p);
        fn_802C68A4(p + 0x30);
        p += 0x60;
    } while (n--);
    return o;
}
