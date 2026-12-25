#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8038AF18[];
extern char lbl_8038AF28[];
extern char lbl_8038AF30[];
extern char lbl_8038AF3C[];
extern char lbl_8038AF48[];
extern char lbl_8038AF58[];
extern char lbl_8038AF6C[];
extern char lbl_8038AF7C[];
extern char lbl_8038AF8C[];
extern char lbl_8038AF98[];
extern char lbl_8038AFA8[];
extern char lbl_8038AFBC[];
extern char lbl_8038AFCC[];
extern char lbl_8038AFDC[];
extern char lbl_8038AFE8[];
extern char lbl_8038AFF0[];
extern char lbl_8038B000[];
extern char lbl_8038B010[];
extern char lbl_8038B02C[];
extern char lbl_8038B03C[];
char* fn_803069EC(char*, int);
void DataVarInt(char*, char*, char*, int, int, int, int);
void CTuningSet_BindFloat(char*, char*, char*, float, float, float, int);
}
#define E(k) ((char*)(p) + 0x24 + 4 * (k) + i * 0x50)

// Create the 3 x 20 sprite/text widget slots of a three-column HUD page (labels from the string table).
extern "C" void fn_80308B90(char* p) {
    for (int i = 0; i < 3; i++) {
        DataVarInt(p, E(0), fn_803069EC(lbl_8038AF18, i), 0, 1, 0xa, -1);
        DataVarInt(p, E(1), fn_803069EC(lbl_8038AF28, i), 0, 1, 0xa, -1);
        CTuningSet_BindFloat(p, E(2), fn_803069EC(lbl_8038AF30, i), 0.0f, 0.0f, 3.0f, -1);
        CTuningSet_BindFloat(p, E(3), fn_803069EC(lbl_8038AF3C, i), 1.0f, 0.0f, 2.0f, -1);
        CTuningSet_BindFloat(p, E(4), fn_803069EC(lbl_8038AF48, i), 0.0f, 0.0f, 1.0f, -1);
        CTuningSet_BindFloat(p, E(5), fn_803069EC(lbl_8038AF58, i), 1.0f, 0.0f, 1.0f, -1);
        CTuningSet_BindFloat(p, E(6), fn_803069EC(lbl_8038AF6C, i), 0.0f, 0.0f, 0.0f, -1);
        CTuningSet_BindFloat(p, E(7), fn_803069EC(lbl_8038AF7C, i), 0.0f, 0.0f, 1.0f, -1);
        CTuningSet_BindFloat(p, E(8), fn_803069EC(lbl_8038AF8C, i), 0.0f, 0.0f, 0.0f, -1);
        CTuningSet_BindFloat(p, E(9), fn_803069EC(lbl_8038AF98, i), 0.0f, 0.0f, 1.0f, -1);
        CTuningSet_BindFloat(p, E(10), fn_803069EC(lbl_8038AFA8, i), 1.0f, 0.0f, 1.0f, -1);
        CTuningSet_BindFloat(p, E(11), fn_803069EC(lbl_8038AFBC, i), 1.0f, 0.0f, 1.0f, -1);
        CTuningSet_BindFloat(p, E(12), fn_803069EC(lbl_8038AFCC, i), 1.0f, 0.0f, 1.0f, -1);
        CTuningSet_BindFloat(p, E(13), fn_803069EC(lbl_8038AFDC, i), 1.0f, 0.0f, 1.0f, -1);
        CTuningSet_BindFloat(p, E(14), fn_803069EC(lbl_8038AFE8, i), 0.0f, -1.0f, 1.0f, -1);
        DataVarInt(p, E(15), fn_803069EC(lbl_8038AFF0, i), 1, 0xa, 1, -1);
        CTuningSet_BindFloat(p, E(16), fn_803069EC(lbl_8038B000, i), 0.0f, -180.0f, 180.0f, -1);
        CTuningSet_BindFloat(p, E(17), fn_803069EC(lbl_8038B010, i), 180.0f, 0.0f, 180.0f, -1);
        CTuningSet_BindFloat(p, E(18), fn_803069EC(lbl_8038B02C, i), 0.0f, -720.0f, 720.0f, -1);
        CTuningSet_BindFloat(p, E(19), fn_803069EC(lbl_8038B03C, i), 0.0f, 0.0f, 720.0f, -1);
    }
}
