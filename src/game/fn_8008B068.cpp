#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char gAttrReader[];
extern char lbl_803537F8[];
extern char lbl_8035381C[];
extern char lbl_80353840[];
extern char lbl_80355778[];
extern char lbl_80355788[];
extern char lbl_803557A0[];
extern char lbl_803557B8[];
extern char lbl_80355804[];
extern char lbl_80355814[];
extern char lbl_80355824[];
extern char lbl_80355834[];
extern char lbl_80355844[];
extern char lbl_80355858[];
extern char lbl_8035586C[];
int Attr_ReadInt(char*, const char*, const char*);
float Attr_ReadFloat(char*, const char*, const char*);
char* Attr_ReadString(char*, const char*, const char*);
int strcasecmp(char*, const char*);
}
#define MODE(off, k, ENUM) { \
    char* s = Attr_ReadString(gAttrReader, k, k); \
    F(int, p, off) = 0; \
    if (s) { \
        int v; \
        ENUM \
        F(int, p, off) = v; \
    } \
    skip##off:; }
extern "C" int fn_8008B068(char* p) {
    F(int, p, 0x768) = Attr_ReadInt(gAttrReader, lbl_80355778, lbl_80355778) == 1;
    F(float, p, 0x784) = Attr_ReadFloat(gAttrReader, lbl_80355788, lbl_80355788);
    F(int, p, 0x76c) = Attr_ReadInt(gAttrReader, lbl_803557A0, lbl_803557A0) == 1;
    MODE(0x770, lbl_803557B8, if (strcasecmp(s, lbl_803537F8) == 0) v = 7; else if (strcasecmp(s, lbl_80355844) == 0) v = 8; else if (strcasecmp(s, lbl_8035381C) == 0) v = 9; else if (strcasecmp(s, lbl_80355858) == 0) v = 10; else if (strcasecmp(s, lbl_80353840) == 0) v = 11; else if (strcasecmp(s, lbl_8035586C) == 0) v = 12; else goto skip0x770; )
    MODE(0x774, lbl_80355804, if (strcasecmp(s, lbl_803537F8) == 0) v = 7; else if (strcasecmp(s, lbl_80355844) == 0) v = 8; else if (strcasecmp(s, lbl_8035381C) == 0) v = 9; else if (strcasecmp(s, lbl_80355858) == 0) v = 10; else if (strcasecmp(s, lbl_80353840) == 0) v = 11; else if (strcasecmp(s, lbl_8035586C) == 0) v = 12; else goto skip0x774; )
    MODE(0x778, lbl_80355814, if (strcasecmp(s, lbl_803537F8) == 0) v = 7; else if (strcasecmp(s, lbl_80355844) == 0) v = 8; else if (strcasecmp(s, lbl_8035381C) == 0) v = 9; else if (strcasecmp(s, lbl_80355858) == 0) v = 10; else if (strcasecmp(s, lbl_80353840) == 0) v = 11; else if (strcasecmp(s, lbl_8035586C) == 0) v = 12; else goto skip0x778; )
    MODE(0x77c, lbl_80355824, if (strcasecmp(s, lbl_803537F8) == 0) v = 7; else if (strcasecmp(s, lbl_80355844) == 0) v = 8; else if (strcasecmp(s, lbl_8035381C) == 0) v = 9; else if (strcasecmp(s, lbl_80355858) == 0) v = 10; else if (strcasecmp(s, lbl_80353840) == 0) v = 11; else if (strcasecmp(s, lbl_8035586C) == 0) v = 12; else goto skip0x77c; )
    MODE(0x780, lbl_80355834, if (strcasecmp(s, lbl_803537F8) == 0) v = 7; else if (strcasecmp(s, lbl_80355844) == 0) v = 8; else if (strcasecmp(s, lbl_8035381C) == 0) v = 9; else if (strcasecmp(s, lbl_80355858) == 0) v = 10; else if (strcasecmp(s, lbl_80353840) == 0) v = 11; else if (strcasecmp(s, lbl_8035586C) == 0) v = 12; else goto skip0x780; )
    return 1;
}
