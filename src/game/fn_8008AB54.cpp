#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char gAttrReader[];   // config table
extern char lbl_80355778[];
extern char lbl_80355788[];
extern char lbl_803557A0[];
extern char lbl_803557B8[];
extern char lbl_80355804[];
extern char lbl_80355814[];
extern char lbl_80355824[];
extern char lbl_80355834[];
extern char lbl_80353768[];
extern char lbl_803557C8[];
extern char lbl_8035378C[];
extern char lbl_803557DC[];
extern char lbl_803537B0[];
extern char lbl_803557F0[];
int Attr_ReadInt(char*, const char*, const char*);
float Attr_ReadFloat(char*, const char*, const char*);
char* Attr_ReadString(char*, const char*, const char*);
int strcasecmp(char*, const char*);   // strcmp
}
// Read a 7-way mode name (1..6, 0 = unset/unknown) for config key `k` into p+off.
#define MODE(off, k) { \
    char* s = Attr_ReadString(gAttrReader, k, k); \
    F(int, p, off) = 0; \
    if (s) { \
        int v; \
        if (strcasecmp(s, lbl_80353768) == 0) v = 1; \
        else if (strcasecmp(s, lbl_803557C8) == 0) v = 2; \
        else if (strcasecmp(s, lbl_8035378C) == 0) v = 3; \
        else if (strcasecmp(s, lbl_803557DC) == 0) v = 4; \
        else if (strcasecmp(s, lbl_803537B0) == 0) v = 5; \
        else if (strcasecmp(s, lbl_803557F0) == 0) v = 6; \
        else goto skip##off; \
        F(int, p, off) = v; \
    } \
    skip##off:; }

// Load the vehicle handling flags/modes of p from the config table.
extern "C" int fn_8008AB54(char* p) {
    F(int, p, 0x768) = Attr_ReadInt(gAttrReader, lbl_80355778, lbl_80355778) == 1;
    F(float, p, 0x784) = Attr_ReadFloat(gAttrReader, lbl_80355788, lbl_80355788);
    F(int, p, 0x76c) = Attr_ReadInt(gAttrReader, lbl_803557A0, lbl_803557A0) == 1;
    MODE(0x770, lbl_803557B8)
    MODE(0x774, lbl_80355804)
    MODE(0x778, lbl_80355814)
    MODE(0x77c, lbl_80355824)
    MODE(0x780, lbl_80355834)
    return 1;
}
