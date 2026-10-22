extern "C" { extern char lbl_80385AC8[]; void fn_802CD674(void* o); void fn_802D6D08(void* p); void fn_802C8158(void* p); void fn_802D2230(void* a, void* b); }
extern "C" char* fn_802D09EC(char* o) {
    char* sub = o + 0x1a0;
    fn_802CD674(o);
    *(char**)(o + 0x198) = lbl_80385AC8;
    { char* p = o + 0x5c80; int n = 7; do { fn_802D6D08(p); p += 0x1ec; } while (n-- != 0); }
    { char* p = o + 0x6be0; int n = 3; do { fn_802C8158(p); p += 0x540; } while (n-- != 0); }
    { char* p = o + 0x5c80; int n = 8; do { fn_802D2230(sub, p); p += 0x1ec; } while (--n != 0); }
    { char* p = o + 0x6be0; int n = 4; do { fn_802D2230(sub, p); p += 0x540; } while (--n != 0); }
    return o;
}
