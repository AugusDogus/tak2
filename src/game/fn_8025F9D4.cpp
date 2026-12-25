extern "C" {
extern char lbl_80381A04[];
extern char lbl_80381A10[];
extern char lbl_80381A18[];
extern char lbl_80381A24[];
extern char lbl_80381A30[];
extern char lbl_80381A3C[];
extern char lbl_80381A48[];
extern char lbl_80381A54[];
extern char lbl_80381A5C[];
extern char lbl_80381A64[];
extern char lbl_80381A6C[];
extern char lbl_80381A7C[];
extern char lbl_80381A84[];
extern char lbl_80381A94[];
extern char lbl_80381A9C[];
extern char lbl_80381AA4[];
extern char lbl_80381AAC[];
extern char lbl_80381AB8[];
extern char lbl_80381AC0[];
extern char lbl_80381AC8[];
extern char lbl_80381AD4[];
extern char lbl_80381AE0[];
int strcasecmp(const char*, const char*);
}
extern "C" int EaxEnvironment__FromName(const char* s)
{
    if (!strcasecmp(lbl_80381A04, s))
        return 2;
    if (!strcasecmp(lbl_80381A10, s))
        return 3;
    if (!strcasecmp(lbl_80381A18, s))
        return 4;
    if (!strcasecmp(lbl_80381A24, s))
        return 5;
    if (!strcasecmp(lbl_80381A30, s))
        return 6;
    if (!strcasecmp(lbl_80381A3C, s))
        return 7;
    if (!strcasecmp(lbl_80381A48, s))
        return 8;
    if (!strcasecmp(lbl_80381A54, s))
        return 9;
    if (!strcasecmp(lbl_80381A5C, s))
        return 10;
    if (!strcasecmp(lbl_80381A64, s))
        return 11;
    if (!strcasecmp(lbl_80381A6C, s))
        return 12;
    if (!strcasecmp(lbl_80381A7C, s))
        return 13;
    if (!strcasecmp(lbl_80381A84, s))
        return 14;
    if (!strcasecmp(lbl_80381A94, s))
        return 15;
    if (!strcasecmp(lbl_80381A9C, s))
        return 16;
    if (!strcasecmp(lbl_80381AA4, s))
        return 17;
    if (!strcasecmp(lbl_80381AAC, s))
        return 18;
    if (!strcasecmp(lbl_80381AB8, s))
        return 19;
    if (!strcasecmp(lbl_80381AC0, s))
        return 20;
    if (!strcasecmp(lbl_80381AC8, s))
        return 21;
    if (!strcasecmp(lbl_80381AD4, s))
        return 22;
    if (!strcasecmp(lbl_80381AE0, s))
        return 23;
    return 0;
}
