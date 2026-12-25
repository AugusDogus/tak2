#include "port/types.h"
struct Gfx { S32 w, h; S32 f8, fc; F32 nearz, farz, fov; };
struct Page { char pad[0x19c]; };
struct Text { char pad[0x388 - 0x19c]; };
extern "C" {
extern char lbl_80404BD8[], lbl_80404BF8[], lbl_80404C18[];   // message queues
extern Gfx gScreenWidth;                // screen size
extern GP(struct LoadScreen) lbl_80406400;              // loading screen
extern S32 lbl_804063FC;
extern S32 lbl_80404F40;
int OSReceiveMessage(void*, void*, int);     // OSReceiveMessage
int OSSendMessage(void*, void*, int);     // OSSendMessage
int CMenuItem_ctor(void*);                // page ctor
void CMenuItem_dtor(void*, int);           // page dtor
int CTextItem_ctor(void*);                // text ctor
void CTextItem_dtor(void*, int);           // text dtor
void fn_802D2690(void*);
void CMenuItem_AddChild(void*, void*);         // attach child
GP(void)* fn_802C792C(void);
void Sphere__SetTexture(void*, void*, int, int, int, int);
void Sphere__SetCornerColor(void*, int, float, float, float, float);
void CMenuItem_SetPos(void*, float, float);
void fn_802D3198(void*, float);
void fn_802D31A0(void*, float);
void fn_802D31F4(void*, int);
void fn_802D6DF4(void*);
void CMenuItem_SetSize(void*, float, float);
void fn_802D3024(void*, float, float);
void CMenuItem_SetColor(void*, float, float, float, float);   // colour
void fn_802D703C(void*);
void fn_802D8B10(void*, float);
void fn_802D3E3C(void*);
void CMenuItem_Draw(void*);
int DVDGetDriveStatus(void);
int DVD__MapStatusToFileError(int, int);              // drive status -> message code
char* fn_8004F378(unsigned int);        // message text
void CTextItem_SetText(void*, const char*);   // set text
void fn_802D3DC0(void*);
void fn_80273258(void);
void fn_80056BF0(void);
}

struct LoadScreen : Page {
    Text text;
    LoadScreen() {
        CMenuItem_ctor(this);
        CTextItem_ctor(&text);
        fn_802D2690(this);
        CMenuItem_AddChild(this, &text);
    }
    ~LoadScreen() {
        CTextItem_dtor(&text, 2);
        CMenuItem_dtor(this, 2);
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
        OSReceiveMessage(lbl_80404BD8, &msg, 1);
        LoadScreen* o = new LoadScreen;
        Sphere__SetTexture(o, *fn_802C792C(), 0x12345678, 0, 1, 1);
        Sphere__SetCornerColor(o, 0, 0.0f, 0.0f, 0.0f, 0.35f);
        Sphere__SetCornerColor(o, 1, 0.0f, 0.0f, 0.0f, 0.35f);
        Sphere__SetCornerColor(o, 2, 0.0f, 0.0f, 0.0f, 0.35f);
        Sphere__SetCornerColor(o, 3, 0.0f, 0.0f, 0.0f, 0.35f);
        CMenuItem_SetPos(o, 0.0f, 0.0f);
        fn_802D3198(o, (float)gScreenWidth.w);
        fn_802D31A0(o, (float)gScreenWidth.h);
        fn_802D31F4(o, 0x8064);
        fn_802D6DF4(&o->text);
        lbl_80406400 = o;
        CMenuItem_SetSize(&o->text, 0.5f, 0.5f);
        fn_802D3024(&lbl_80406400->text, 0.5f, 0.5f);
        CMenuItem_SetColor(&lbl_80406400->text, 1.0f, 1.0f, 1.0f, 1.0f);
        fn_802D703C(&lbl_80406400->text);
        fn_802D8B10(&lbl_80406400->text, 512.0f);
        fn_802D3E3C(lbl_80406400);
        CMenuItem_Draw(lbl_80406400);
        lbl_804063FC = 10;
        lbl_80404F40 = 0;
        do {
            int r = DVD__MapStatusToFileError(DVDGetDriveStatus(), 0);
            if (!r) {
                fn_802D3E3C(lbl_80406400);
                lbl_80404F40 = r;
            } else if (!lbl_804063FC) {
                CTextItem_SetText(&lbl_80406400->text, fn_8004F378(r));
                fn_802D3DC0(lbl_80406400);
                lbl_80404F40 = 1;
            }
            StepToZero(lbl_804063FC, 1);
            fn_80273258();
            fn_80056BF0();
        } while (!OSReceiveMessage(lbl_80404BF8, &msg, 0));
        delete lbl_80406400;
        OSSendMessage(lbl_80404C18, msg, 0);
    }
}
