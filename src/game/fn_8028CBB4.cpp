#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_803D62B4[];
int fn_8028D2FC(void*);
void fn_8028D47C(void*);
void fn_8028D5A4(void*);
void fn_802A0BC8(void*);
void fn_802A0B44(void*);
void fn_8028CFCC(int, void*);
void fn_80274C38(void*, int);
}
#define POW2(OFFP, OFFS) { char* g = lbl_803D62B4; char* p = F(char*, g, OFFP); \
    int n = F(int, p, 4); \
    if (n == 0) F(int, g, OFFS) = n; \
    else { F(int, g, OFFS) = 1; if (1 <= F(int, p, 4)) { int s; do { s = F(int, g, OFFS); s += s; F(int, g, OFFS) = s; } while (s <= F(int, p, 4)); } } }
extern "C" void fn_8028CBB4(void* o)
{
    int id = fn_8028D2FC(o);
    if (id == 0x14)
        return;
    fn_8028D47C(o);
    fn_8028D5A4(o);
    fn_802A0BC8(o);
    fn_802A0B44(o);
    char* g = lbl_803D62B4;
    fn_8028CFCC(id, F(void*, g, 0x540));
    fn_8028CFCC(id, F(void*, g, 0x544));
    fn_8028CFCC(id, F(void*, g, 0x548));
    fn_8028CFCC(id, F(void*, g, 0x54c));
    fn_8028CFCC(id, F(void*, g, 0x550));
    POW2(0x540, 0x554)
    POW2(0x544, 0x558)
    POW2(0x548, 0x55c)
    POW2(0x54c, 0x560)
    POW2(0x550, 0x564)
    fn_80274C38(o, 0);
    F(int, lbl_803D62B4 + 0x4d0, id * 4) = 0;
    F(int, lbl_803D62B4 + 0x480, id * 4) = 0;
}
