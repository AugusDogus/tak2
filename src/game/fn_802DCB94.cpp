// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_802DD8BC(char*, char*);       // default-fill the 0x74c-byte description  // out a2=467
char* fn_802DDAD0(char*, char*, int); // create from description  // in a2=467
int fn_802DF080(char*, char*);
char* fn_80190DEC(char*, const char*);
char* strcpy(char*, const char*);  // literal copies are expanded inline by the compiler
char* fn_80191044(char*, char*, int);
int fn_80191110(char*, const char*);
void fn_8029AEA0(char*, int, int);
float fn_8018D424(float);
float fn_8018D25C(float);
int fn_802DC9E8(char*, char*);
extern float lbl_80406F8C;
}

// Builds a description (0x74c bytes) for a new emitter from template p (up to five named entries of 0xb0 bytes,
// written into the six 0xe8-byte records at +0x1d8), then creates it and links it into list `list`.
extern "C" int fn_802DCB94(char* list, char* p, char* name, int ix, int iz) {
    char S[0x74c];
    for (int i = 0; i < 6; i++) {}
    fn_802DD8BC(list, S);
    F(int, list, 0) = 0;
    float ax = (float)ix * F(float, p, 4);
    float az = (float)iz * F(float, p, 8);
    float ay = 0.0f;
    float ang = F(float, p, 0x41c);
    float sn = fn_8018D424(ang);
    float cs = fn_8018D25C(ang);
    float bx = ax * cs + az * sn;
    float bz = ax * -sn + az * cs;
    F(float, S, 0) = F(float, p, 0x410) + bx;
    F(float, S, 4) = F(float, p, 0x414) + ay;
    F(float, S, 8) = F(float, p, 0x418) + bz;
    F(float, S, 0xc) = 90.0f;
    F(float, S, 0x10) = F(float, p, 0x41c) * lbl_80406F8C;
    F(float, S, 0x14) = 0.0f;
    float sx = F(float, p, 4);
    float sz = F(float, p, 8);
    F(float, S, 0x60) = sx;
    F(float, S, 0x64) = sz;
    int level;
    if (sx < 10.0f && sz < 10.0f) level = 2;
    else if (sx < 20.0f && sz < 20.0f) level = 10;
    else {
        level = 15;
        if (sx > 200.0f && sz > 200.0f) level = 30;
    }
    F(int, S, 0x5c) = level;
    F(int, S, 0x58) = level;
    F(float, S, 0xd4) = 10.0f;
    F(float, S, 0xd8) = 20.0f;
    F(float, S, 0xc8) = 0.5f;
    F(float, S, 0xcc) = 0.02f;
    F(int, S, 0x84) = F(int, p, 0x2c);
    F(int, S, 0xc4) = F(int, p, 0x28);
    F(int, S, 0x8c) = 1;
    F(int, list, 0) = 0;
    F(int, S, 0x7c) = 1;
    F(int, S, 0x88) = 1;
    char* e = p + 0x9c;
    for (int i = 0; i < 5; i++, e += 0xb0) {
        if (fn_802DF080(list, e + 5) == -1) continue;
        char* r = S + 0x1d8 + F(int, list, 0) * 0xe8;
        F(int, r, 0) = F(int, e, 0);
        fn_80190DEC(r + 0x24, e + 0x25);
        F(float, r, 0x4c) = F(float, e, 0x68);
        F(float, r, 0x50) = F(float, e, 0x6c);
        F(float, r, 0xe0) = F(float, e, 0x70);
        F(float, r, 0xe4) = F(float, e, 0x74);
        fn_80190DEC(r + 4, e + 5);
        fn_80190DEC(r + 0x54, e + 0x45);
        F(int, list, 0) = F(int, list, 0) + 1;
    }
    int v = fn_80191110(p + 0x38, "lava") == 0 ? 4 : 0;
    int n = F(int, list, 0);
    for (int i = 0; i < 5 - n; i++) {
        char* r = S + 0x1d8 + (n + i) * 0xe8;
        F(int, r, 0) = v;
        strcpy(r + 0x24, "DEFAULT");
        F(float, r, 0xe0) = 0.0f;
        F(float, r, 0xe4) = 0.0f;
        F(float, r, 0x4c) = 1.0f;
        F(float, r, 0x50) = 1.0f;
        strcpy(r + 0x54, "DECAL");
        strcpy(r + 4, "NONE");
    }
    strcpy(S + 0xe8, "NOISE");
    F(float, S, 0xe0) = 0.5f;
    F(float, S, 0xe4) = 0.5f;
    strcpy(S + 0x110, "NOISE");
    F(float, S, 0x108) = 1.5f;
    F(float, S, 0x10c) = 0.2f;
    strcpy(S + 0x138, "NOISE");
    F(float, S, 0x134) = 0.2f;
    F(float, S, 0x130) = 1.5f;
    strcpy(S + 0x270, "NOISE");
    F(float, S, 0x268) = 1.0f;
    F(float, S, 0x26c) = 0.02f;
    strcpy(S + 0x298, "NONE");
    F(float, S, 0x290) = 0.5f;
    F(float, S, 0x294) = 0.4f;
    fn_80190DEC(S + 0x158, p + 0x38);
    F(int, S, 0x748) = F(int, list, 0);
    char* o = fn_802DDAD0(list, S, 1);
    if (!o) return 0;
    F(int, o, 0x44) = F(int, list, 0);
    fn_8029AEA0(F(char*, o, 0x8c), 0, 0);
    fn_80191044(F(char*, o, 0xcc) + 0x20, name, 0x20);
    return fn_802DC9E8(list, o);
}
