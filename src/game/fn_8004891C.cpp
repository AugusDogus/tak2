#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Date { S32 year, month, day, hour, min, sec, h12, order; };
struct SaveInfo { S32 a; S32 level; char pad[0x6c]; Date date; char pad2[0xc]; };
struct LevelInfo { char pad[8]; GP(const char) name; char pad2[0x28]; };
extern "C" {
extern GP(char) lbl_80404EDC;              // HUD
extern GP(char) lbl_80404F64;              // game globals
extern GP(char) lbl_80405788;
extern LevelInfo lbl_80399440[];        // level table
extern char lbl_8034CFF0[];
extern char lbl_8034D9C4[];             // "All of your save game locations are in use, ..."
extern char lbl_8034DA34[];             // "New adventure"
extern char lbl_8034DA44[];             // "Empty"
extern char lbl_8034DA4C[];             // "No game file to load."
extern char lbl_8034DA64[];             // "Game in Progress"
extern char lbl_8034DA78[];             // "Continue Game"
extern char lbl_8034DA88[];             // "%02d:%02d:%02d AM"
extern char lbl_8034DA9C[];             // "%02d:%02d:%02d PM"
extern char lbl_8034DAB0[];             // "%02d:%02d:%02d"
extern char lbl_8034DAC0[];             // "%s\n%04d/%02d/%02d"
extern char lbl_8034DAD4[];             // "%s\n%02d/%02d/%04d"
int fn_802CF198(void*);                 // focused button
void fn_802CDFF0(void*, const char*);   // dialog title
void fn_802CED68(void*, const char*);   // dialog text
void fn_802D3494(void*, float, float, float, float);   // colour
void fn_800743A4(void*, int);
int fn_80071CEC(void*);                 // slot empty
void fn_800747B0(void*);
void fn_802D30A8(void*, float, float);  // position
int fn_80073C10(void*, SaveInfo*);      // read slot info
int fn_8018E650(char*, const char*, ...);   // sprintf
const char* fn_802D6284(const char*, ...);  // format into a static buffer
void fn_802C8A1C(void*, int, const char*, void*, int);
void fn_802C8E6C(void*, int, float, float);
void fn_802C8DD0(void*, int, float);
void fn_802D8B20(void*, float);
void fn_802C8E28(void*, int, float, float);
void fn_802602B8(void*, float);
void fn_80260484(void*);
}

// Save screen focus changed: show the description of the focused slot (level and save date).
extern "C" void fn_8004891C(char* w) {
    int r = fn_802CF198(w + 0x220f8);
    char* m = lbl_80405788;
    F(int, F(char*, lbl_80404EDC, 0x54a4), 0x48) = r - 0x210;
    fn_802602B8(m + 0xcc, 0.0f);
    fn_80260484(lbl_80405788 + 0xcc);
    fn_800743A4(F(char*, lbl_80404EDC, 0x54a4), F(int, F(char*, lbl_80404EDC, 0x54a4), 0x48));
    if (fn_80071CEC(F(char*, lbl_80404EDC, 0x54a4))) {
        fn_800747B0(F(char*, lbl_80404EDC, 0x54a4));
        fn_802CDFF0(w + 0x2cc04, lbl_8034DA44);
        fn_802CED68(w + 0x2cc04, "This save game location is empty.");
        fn_802D30A8(w + 0x32884, 0.0f, 0.0f);
        fn_802D3494(w + 0x37710, 1.0f, 1.0f, 1.0f, 0.0f);
        return;
    }
    fn_802CDFF0(w + 0x2cc04, "Saved Game");
    SaveInfo info;
    if (!fn_80073C10(F(char*, lbl_80404EDC, 0x54a4), &info)) {
        fn_802CED68(w + 0x2cc04, lbl_80399440[info.level].name);
        fn_802D30A8(w + 0x32884, 0.0f, -30.0f);
        Date t = info.date;
        char buf[16];
        int am;
        if (t.hour < 12) {
            am = 1;
            if (t.h12 && t.hour == 0) t.hour = 12;
        } else {
            am = 0;
            if (t.h12 && t.hour > 12) t.hour -= 12;
        }
        if (t.h12) {
            if (am) fn_8018E650(buf, lbl_8034DA88, t.hour, t.min, t.sec);
            else fn_8018E650(buf, lbl_8034DA9C, t.hour, t.min, t.sec);
        } else {
            fn_8018E650(buf, lbl_8034DAB0, t.hour, t.min, t.sec);
        }
        switch (t.order) {
        case 0:
            fn_802C8A1C(w + 0x37710, 0, fn_802D6284(lbl_8034DAC0, buf, t.year, t.month, t.day),
                        F(void*, F(char*, lbl_80404F64, 0x388c), 0x19c), 0x12345678);
            break;
        case 2:
            fn_802C8A1C(w + 0x37710, 0, fn_802D6284(lbl_8034DAD4, buf, t.day, t.month, t.year),
                        F(void*, F(char*, lbl_80404F64, 0x388c), 0x19c), 0x12345678);
            break;
        case 1:
        default:
            fn_802C8A1C(w + 0x37710, 0, fn_802D6284(lbl_8034DAD4, buf, t.month, t.day, t.year),
                        F(void*, F(char*, lbl_80404F64, 0x388c), 0x19c), 0x12345678);
            break;
        }
        fn_802C8E6C(w + 0x37710, 0, 0.7f, 0.7f);
        fn_802C8DD0(w + 0x37710, 0, 0.0f);
        fn_802D8B20(w + 0x37bf4, 0.5f);
        if (t.h12) fn_802C8E28(w + 0x37710, 0, -20.0f, 100.0f);
        else fn_802C8E28(w + 0x37710, 0, 0.0f, 100.0f);
    }
    fn_802D3494(w + 0x37710, 1.0f, 1.0f, 1.0f, 1.0f);
}
