extern "C" { extern char lbl_80385AC8[]; int fn_802CD674(void* o); int CTextItem_ctor(void* p); int fn_802C8158(void* p); void CMenuItem_AddChild(void* a, void* b); }
static inline char* Inline1(char* a, const int& b) { return a + b; }
static inline void Inline1(char* o) { char* p = o + 0x6be0; int n = 3; do { fn_802C8158(p); p += 0x540; } while (n-- != 0); }
static inline char* Inline2(char* a, const int& b) { return a + b; }
extern "C" char* fn_802D09EC(char* o) {
    char* sub = o + 0x1a0;
    fn_802CD674(o);
    *(char**)(o + 0x198) = lbl_80385AC8;
    { char* p = o + 0x5c80; int n = 7; do { CTextItem_ctor(p); p += 0x1ec; } while (n-- != 0); }
    { Inline1(o); }
    { char* p = Inline2(o, 0x5c80); int n = 8; do { CMenuItem_AddChild((o + 0x1a0), p); p += 0x1ec; } while (--n != 0); }
    { char* p = Inline1(o, 0x6be0); int n = 4; do { CMenuItem_AddChild((o + 0x1a0), p); p += 0x540; } while (--n != 0); }
    return o;
}
