// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
int fn_802648D4(char *, int, float);
int SfxPlayer__StartVoice(char *, int);
char * strcat(char *, char *);
int SfxPlayer__StopVoice(char *, char *);
char * strcpy(char *, const char *);
int fn_8026556C(char *);
int fn_80265690(char *);
char *fn_8026568C(char *);
float fn_80265698(char *);
int fn_80263FDC(float, char *, int);
extern char lbl_80381D44[];
extern char lbl_80381D48[];

void AmbientMixer__StartTrack(char *arg0, float farg0) {
    char sp8[40];
    char sp30[40];
    char *temp_r11;
    char *temp_r11_2;
    char *temp_r29;
    char *temp_r29_2;
    char *temp_r29_3;
    char *temp_r29_4;
    char *temp_r29_5;
    int temp_r3;
    int temp_r3_2;
    int temp_r3_3;
    char *temp_r27;
    char *temp_r30;
    char *temp_r30_2;
    char *temp_r9;
    char *temp_r9_2;

    if ((PORT_F(GP(char), arg0, 0) != 0) && (temp_r27 = arg0 + 0x38, ((fn_8026556C(temp_r27) == 0) != 0))) {
        SfxPlayer__StopVoice(PORT_F(GP(char), arg0, 0), arg0 + 4);
        SfxPlayer__StopVoice(PORT_F(GP(char), arg0, 0), arg0 + 8);
        if (fn_80265690(temp_r27) == 0) {
            temp_r29 = PORT_F(GP(char), arg0, 0);
            temp_r30 = PORT_F(GP(char), temp_r29, 0x3C);
            temp_r30_2 = temp_r30 + 0x10;
            temp_r29_2 = temp_r29 + PORT_F(S16, temp_r30, 0x10);
            temp_r3 = PORT_FNAT(int, (char *, char *), temp_r30_2, 4)(temp_r29_2, fn_8026568C(temp_r27));
            temp_r29_3 = PORT_F(GP(char), arg0, 0);
            PORT_F(S32, arg0, 4) = temp_r3;
            fn_802648D4(temp_r29_3, temp_r3, fn_80265698(temp_r27) * farg0);
            SfxPlayer__StartVoice(PORT_F(GP(char), arg0, 0), PORT_F(S32, arg0, 4));
            return;
        }
        strcpy(sp8, fn_8026568C(temp_r27));
        strcat(sp8, lbl_80381D44);
        strcpy(sp30, fn_8026568C(temp_r27));
        strcat(sp30, lbl_80381D48);
        temp_r11 = PORT_F(GP(char), arg0, 0);
        temp_r9 = PORT_F(GP(char), temp_r11, 0x3C);
        temp_r3_2 = PORT_FNAT(int, (char *, char *), temp_r9, 0x14)(temp_r11 + PORT_F(S16, temp_r9, 0x10), sp8);
        temp_r29_4 = PORT_F(GP(char), arg0, 0);
        PORT_F(S32, arg0, 4) = temp_r3_2;
        fn_802648D4(temp_r29_4, temp_r3_2, fn_80265698(temp_r27) * farg0);
        fn_80263FDC(-1.0f, PORT_F(GP(char), arg0, 0), PORT_F(S32, arg0, 8));
        SfxPlayer__StartVoice(PORT_F(GP(char), arg0, 0), PORT_F(S32, arg0, 4));
        temp_r11_2 = PORT_F(GP(char), arg0, 0);
        temp_r9_2 = PORT_F(GP(char), temp_r11_2, 0x3C);
        temp_r3_3 = PORT_FNAT(int, (char *, char *), temp_r9_2, 0x14)(temp_r11_2 + PORT_F(S16, temp_r9_2, 0x10), sp30);
        temp_r29_5 = PORT_F(GP(char), arg0, 0);
        PORT_F(S32, arg0, 8) = temp_r3_3;
        fn_802648D4(temp_r29_5, temp_r3_3, fn_80265698(temp_r27) * farg0);
        fn_80263FDC(1.0f, PORT_F(GP(char), arg0, 0), PORT_F(S32, arg0, 8));
        SfxPlayer__StartVoice(PORT_F(GP(char), arg0, 0), PORT_F(S32, arg0, 8));
    }
}
}
