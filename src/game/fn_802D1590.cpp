extern "C" {
void fn_802C76F8(void*, void*);
void fn_802C6C60(void*, void*);
}
extern "C" void fn_802D1590(char* o, char* src)
{
    if (!src) return;
    fn_802C76F8(o, src + 0x18);
    fn_802C6C60(o + 0x34, src + 0x24);
    fn_802C6C60(o + 0x64, src + 0x28);
    fn_802C6C60(o + 0x94, src + 0x2c);
    fn_802C6C60(o + 0xc4, src + 0x30);
    fn_802C6C60(o + 0xf4, src + 0x34);
    fn_802C6C60(o + 0x124, src + 0x38);
    fn_802C6C60(o + 0x244, src + 0x50);
    fn_802C6C60(o + 0x274, src + 0x54);
    fn_802C6C60(o + 0x2a4, src + 0x58);
    fn_802C6C60(o + 0x2d4, src + 0x5c);
    fn_802C6C60(o + 0x304, src + 0x60);
    fn_802C6C60(o + 0x334, src + 0x64);
    fn_802C6C60(o + 0x364, src + 0x68);
    fn_802C6C60(o + 0x394, src + 0x6c);
    fn_802C6C60(o + 0x214, src + 0x4c);
    fn_802C6C60(o + 0x154, src + 0x3c);
    fn_802C6C60(o + 0x184, src + 0x40);
    fn_802C6C60(o + 0x1b4, src + 0x44);
    fn_802C6C60(o + 0x1e4, src + 0x48);
    char* a[10] = { o + 0x3c4, o + 0x3f4, o + 0x424, o + 0x454, o + 0x484, o + 0x4b4, o + 0x4e4, o + 0x514, o + 0x9c4, o + 0x9f4 };
    char* b[10] = { src + 0x70, src + 0x74, src + 0x78, src + 0x7c, src + 0x80, src + 0x84, src + 0x88, src + 0x8c, src + 0xf0, src + 0xf4 };
    int n = 4;
    do {
        for (int i = 0; i < 10; i++) {
            fn_802C6C60(a[i], b[i]);
            if (i < 8) { a[i] += 0x180; b[i] += 0x20; }
            else { a[i] += 0x60; b[i] += 8; }
        }
    } while (--n);
}
