#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* lbl_80404F64;
extern char lbl_80399440[];              // level table (0x34-byte entries from +0x20)
float fn_802D403C(char*);
int fn_8013D230(char*);
void fn_802D2690(char*);
void fn_802D24E4(char*, int, int, int, int, int);
void fn_802D3004(char*, float, float);   // set position
float fn_802D405C(char*);                // width
float fn_802D2388(void);                 // screen width
float fn_802D23D4(void);                 // screen height
void fn_802D31F4(char*, int);
void fn_802D32EC(char*, float, float, float, float);
void fn_802D3198(char*, float);
void fn_802D3EEC(char*, int);
void fn_802D4BDC(char*, float, float, float, float);
void fn_802D1F1C(char*);
void fn_802C71CC(char*, int);
void fn_802C6DA8(char*, float, float);   // add key (time, value)
void fn_802C722C(char*, int);
}
static inline char* Player0() {
    char* g = lbl_80404F64;
    char* p = 0;
    if (F(unsigned, g, 0x3e4)) p = F(char*, g, 0x3dc);
    return p;
}
static inline unsigned LevelFlags(char* lv) { return F(unsigned, lbl_80399440 + 0x20, F(int, lv, 4) * 0x34); }
// Pulse animation on a HUD widget's track (+0x164 -> +0x304): 0 -> v, 1 -> 1, 4 -> 1, 5 -> 0.
#define PULSE(w, v) { \
    char* an_ = F(char*, w, 0x164); \
    if (an_ && !hide) { \
        fn_802D1F1C(an_); \
        fn_802C71CC(F(char*, w, 0x164) + 0x304, 1); \
        fn_802C6DA8(F(char*, w, 0x164) + 0x304, 0.0f, v); \
        fn_802C6DA8(F(char*, w, 0x164) + 0x304, 1.0f, 1.0f); \
        fn_802C6DA8(F(char*, w, 0x164) + 0x304, 4.0f, 1.0f); \
        fn_802C6DA8(F(char*, w, 0x164) + 0x304, 5.0f, 0.0f); \
        fn_802C722C(F(char*, w, 0x164) + 0x304, 0); \
    } }

// Player health HUD (frame +0x27068, fill +0x27204, icon +0x273a0): on first show or when forced,
// lay the widgets out (top left, or next to the frame in the special vehicle state), set the
// fill to the health fraction (+0x21c / +0x220) and start the fade-in pulses; otherwise just update
// the fill and pulse from the widgets' current alpha (+0x60). Hidden while riding (state 0xb with
// mode 0xf) (owns its literals).
extern "C" void fn_8005A4CC(char* o, int force)
{
    char* p = Player0();
    char* b = o + 0x20000;
    char* frame = b + 0x7068;
    float a = fn_802D403C(frame);
    int hide = 0;
    if (F(int, p, 0x32c) == 0xb) hide = fn_8013D230(F(char*, p, 0x438)) == 0xf;
    if (F(char*, b, 0x71cc)) a *= F(float, b, 0x70c8);
    if (force) a = 0.0f;
    if (a == 0.0f) {
        fn_802D2690(frame);
        fn_802D2690(b + 0x7204);
        fn_802D2690(b + 0x73a0);
        char* lv = F(char*, lbl_80404F64, 0x3a0);
        if (LevelFlags(lv) & 0x200) {
            if (F(int, lv, 4) == 2 || F(int, lv, 4) == 0x26) fn_802D24E4(b + 0x73a0, F(int, o, 0x1a8), 0x10, 0, 1, 1);
            else fn_802D24E4(b + 0x73a0, F(int, o, 0x1a8), 0x11, 0, 1, 1);
        } else {
            fn_802D24E4(b + 0x73a0, F(int, o, 0x1a8), 0xd, 0, 1, 1);
        }
        char* fill = b + 0x7204;
        fn_802D24E4(b + 0x7068, F(int, o, 0x1a8), 0xf, 0, 1, 1);
        fn_802D24E4(fill, F(int, o, 0x1a8), 0xe, 0, 1, 1);
        if (hide) {
            fn_802D3004(b + 0x7068, 40.0f, 30.0f);
            fn_802D3004(fill, 40.0f, 30.0f);
            fn_802D3004(b + 0x73a0, fn_802D405C(b + 0x7068) + 40.0f + 15.0f, 30.0f);
        } else {
            float x = fn_802D2388();
            x = x * 0.5f - fn_802D405C(b + 0x7068) * 0.5f;
            fn_802D3004(b + 0x7068, x, fn_802D23D4() * 0.05f);
            x = fn_802D2388();
            x = x * 0.5f - fn_802D405C(b + 0x7068) * 0.5f;
            fn_802D3004(fill, x, fn_802D23D4() * 0.05f);
            x = fn_802D2388();
            x = x * 0.5f + fn_802D405C(b + 0x7068) * 0.5f + 15.0f;
            fn_802D3004(b + 0x73a0, x, fn_802D23D4() * 0.05f);
        }
        frame = b + 0x7068;
        fn_802D31F4(frame, 200);
        fn_802D32EC(frame, 1.0f, 1.0f, 1.0f, 1.0f);
        fn_802D3198(frame, fn_802D405C(frame) * 1.4f);
        fn_802D3EEC(frame, 0);
        fill = b + 0x7204;
        fn_802D3198(fill, fn_802D405C(fill) * 1.4f);
        fn_802D4BDC(fill, 0.0f, 0.0f, F(float, p, 0x21c) / F(float, p, 0x220) * 0.71428573f, 1.0f);
        fn_802D31F4(fill, 100);
        if (F(float, p, 0x21c) / F(float, p, 0x220) == 0.0f) fn_802D32EC(fill, 1.0f, 1.0f, 1.0f, 0.0f);
        else fn_802D32EC(fill, 1.0f, 1.0f, 1.0f, 1.0f);
        fn_802D3EEC(b + 0x7204, 0);
        fn_802D31F4(b + 0x73a0, 300);
        fn_802D32EC(b + 0x73a0, 1.0f, 1.0f, 1.0f, 1.0f);
        fn_802D3EEC(b + 0x73a0, 0);
        PULSE(b + 0x7068, 0.1f)
        PULSE(b + 0x7204, 0.1f)
        PULSE(b + 0x73a0, 0.1f)
        return;
    }
    fn_802D4BDC(b + 0x7204, 0.0f, 0.0f, F(float, p, 0x21c) / F(float, p, 0x220) * 0.71428573f, 1.0f);
    PULSE(b + 0x7068, F(float, b, 0x70c8))
    PULSE(b + 0x7204, F(float, b, 0x7264))
    PULSE(b + 0x73a0, F(float, b, 0x7400))
}
// ppcdiff-run: PPC_POKE=0x80404F64=0x92400000,0x924003e4=1,0x924003dc=0x92500000,0x924003a0=0x92410000,0x9250021c=0x3f800000,0x92500220=0x40000000,a1+0x27164=0x92600000,a1+0x27300=0x92610000,a1+0x2749c=0x92620000,0x9250032c=0xb,0x92500438=0x92700000,a1+0x271cc=0,0x92410004=2,0x803994c8=0x200 PPC_RET=fn_8013D230=0xf PPC_ARGS=a2=0 PPC_RETF=fn_802D403C=0.0
// ppcdiff-run: PPC_POKE=0x80404F64=0x92400000,0x924003e4=1,0x924003dc=0x92500000,0x924003a0=0x92410000,0x9250021c=0x3f800000,0x92500220=0x40000000,a1+0x27164=0x92600000,a1+0x27300=0x92610000,a1+0x2749c=0x92620000,0x9250032c=0xb,0x92500438=0x92700000,a1+0x271cc=1,a1+0x270c8=0,0x92410004=0x26,0x80399460=0x200,0x80399460=0x200 PPC_RET=fn_8013D230=0x3 PPC_ARGS=a2=0 PPC_RETF=fn_802D403C=0.5
// ppcdiff-run: PPC_POKE=0x80404F64=0x92400000,0x924003e4=1,0x924003dc=0x92500000,0x924003a0=0x92410000,0x9250021c=0x3f800000,0x92500220=0x40000000,a1+0x27164=0x92600000,a1+0x27300=0x92610000,a1+0x2749c=0x92620000,0x9250032c=0x3,a1+0x271cc=0,0x92410004=3,0x803994fc=0 PPC_ARGS=a2=1 PPC_RETF=fn_802D403C=0.5
// ppcdiff-run: PPC_POKE=0x80404F64=0x92400000,0x924003e4=1,0x924003dc=0x92500000,0x924003a0=0x92410000,0x9250021c=0x3f800000,0x92500220=0x40000000,a1+0x27164=0x92600000,a1+0x27300=0x92610000,a1+0x2749c=0x92620000,0x9250032c=0x3,a1+0x271cc=1,a1+0x270c8=0x3f000000,0x92410004=3,0x803994fc=0x200,0x9250021c=0 PPC_ARGS=a2=0 PPC_RETF=fn_802D403C=0.5
// ppcdiff-run: PPC_POKE=0x80404F64=0x92400000,0x924003e4=1,0x924003dc=0x92500000,0x924003a0=0x92410000,0x9250021c=0x3f800000,0x92500220=0x40000000,a1+0x27164=0x92600000,a1+0x27300=0x92610000,a1+0x2749c=0x92620000,0x9250032c=0x3,a1+0x271cc=0,0x92410004=3,0x803994fc=0,a1+0x27164=0,a1+0x27300=0 PPC_ARGS=a2=1 PPC_RETF=fn_802D403C=0.5
