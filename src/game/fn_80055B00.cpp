#include "port/types.h"
// ppcdiff-noreturn: thread loop (for (;;) never returns); runs are compared on the calls made before the step limit
struct Gfx { S32 w, h; S32 f8, fc; F32 nearz, farz, fov; };
struct Page { char pad[0x19c]; };
struct Text { char pad[0x388 - 0x19c]; };
extern "C" {
extern char lbl_80404BD8[], lbl_80404BF8[], lbl_80404C18[];   // message queues
extern Gfx lbl_803A9380;                // screen size
extern GP(struct LoadScreen) lbl_80406400;              // loading screen
extern S32 lbl_804063FC;
extern S32 lbl_80404F40;
int fn_8019AB50(void*, void*, int);     // OSReceiveMessage
int fn_8019AA88(void*, void*, int);     // OSSendMessage
void fn_802D208C(void*);                // page ctor
void fn_802D2124(void*, int);           // page dtor
void fn_802D6D08(void*);                // text ctor
void fn_802D6D6C(void*, int);           // text dtor
void fn_802D2690(void*);
void fn_802D2230(void*, void*);         // attach child
GP(void)* fn_802C792C(void);
void fn_802D2DE0(void*, void*, int, int, int, int);
void fn_802D3728(void*, int, float, float, float, float);
void fn_802D3004(void*, float, float);
void fn_802D3198(void*, float);
void fn_802D31A0(void*, float);
void fn_802D31F4(void*, int);
void fn_802D6DF4(void*);
void fn_802D309C(void*, float, float);
void fn_802D3024(void*, float, float);
void fn_802D32EC(void*, float, float, float, float);   // colour
void fn_802D703C(void*);
void fn_802D8B10(void*, float);
void fn_802D3E3C(void*);
void fn_802D2A60(void*);
int DVDGetDriveStatus(void);
int fn_801B97B0(int, int);              // drive status -> message code
char* fn_8004F378(unsigned int);        // message text
void fn_802D7018(void*, const char*);   // set text
void fn_802D3DC0(void*);
void fn_80273258(void);
void fn_80056BF0(void);
}

struct LoadScreen : Page {
    Text text;
    LoadScreen() {
        fn_802D208C(this);
        fn_802D6D08(&text);
        fn_802D2690(this);
        fn_802D2230(this, &text);
    }
    ~LoadScreen() {
        fn_802D6D6C(&text, 2);
        fn_802D2124(this, 2);
    }
};

// Step a counter toward zero.
static inline void StepToZero(S32& v, int step) {
    int zero = 0;
    if (v > zero) {
        v -= step;
        if (v < zero) v = zero;
    } else if (v < zero) {
        v += step;
        if (v > zero) v = zero;
    }
}

// Streaming thread: on request, show the loading screen and keep streaming (showing disc
// errors) until told to stop, then answer.
extern "C" void* fn_80055B00(void*) {
    for (;;) {
        void* msg;
        fn_8019AB50(lbl_80404BD8, &msg, 1);
        LoadScreen* o = new LoadScreen;
        fn_802D2DE0(o, *fn_802C792C(), 0x12345678, 0, 1, 1);
        fn_802D3728(o, 0, 0.0f, 0.0f, 0.0f, 0.35f);
        fn_802D3728(o, 1, 0.0f, 0.0f, 0.0f, 0.35f);
        fn_802D3728(o, 2, 0.0f, 0.0f, 0.0f, 0.35f);
        fn_802D3728(o, 3, 0.0f, 0.0f, 0.0f, 0.35f);
        fn_802D3004(o, 0.0f, 0.0f);
        fn_802D3198(o, (float)lbl_803A9380.w);
        fn_802D31A0(o, (float)lbl_803A9380.h);
        fn_802D31F4(o, 0x8064);
        fn_802D6DF4(&o->text);
        lbl_80406400 = o;
        fn_802D309C(&o->text, 0.5f, 0.5f);
        fn_802D3024(&lbl_80406400->text, 0.5f, 0.5f);
        fn_802D32EC(&lbl_80406400->text, 1.0f, 1.0f, 1.0f, 1.0f);
        fn_802D703C(&lbl_80406400->text);
        fn_802D8B10(&lbl_80406400->text, 512.0f);
        fn_802D3E3C(lbl_80406400);
        fn_802D2A60(lbl_80406400);
        lbl_804063FC = 10;
        lbl_80404F40 = 0;
        do {
            int r = fn_801B97B0(DVDGetDriveStatus(), 0);
            if (!r) {
                fn_802D3E3C(lbl_80406400);
                lbl_80404F40 = r;
            } else if (!lbl_804063FC) {
                fn_802D7018(&lbl_80406400->text, fn_8004F378(r));
                fn_802D3DC0(lbl_80406400);
                lbl_80404F40 = 1;
            }
            StepToZero(lbl_804063FC, 1);
            fn_80273258();
            fn_80056BF0();
        } while (!fn_8019AB50(lbl_80404BF8, &msg, 0));
        delete lbl_80406400;
        fn_8019AA88(lbl_80404C18, msg, 0);
    }
}
