#include "port/types.h"
// ppcdiff-noreturn: thread loop (for (;;) never returns); runs are compared on the calls made before the step limit
extern "C" {
extern S32 lbl_80404ED4;
void VIWaitForRetrace(void);
int DVDGetDriveStatus(void);
int fn_801B97B0(int, int);              // drive status -> message code
void* fn_801BB8D8(unsigned int);        // operator new
void fn_801BB9E0(void*);                // operator delete
char* fn_8004F378(unsigned int);        // message text
void fn_802D2420(void);
void fn_80299188(void);
void fn_802D6D6C(void*, int);           // text dtor
}
inline void* operator new(unsigned int n) { return fn_801BB8D8(n); }
inline void operator delete(void* p) { fn_801BB9E0(p); }

struct Text {
    char data[0x1ec];
    Text() asm("fn_802D6D08");
    ~Text() { fn_802D6D6C(this, 2); }
    void SetAnchor(float, float) asm("fn_802D309C");
    void SetPos(float, float) asm("fn_802D3024");
    void SetColor(float, float, float, float) asm("fn_802D32EC");
    void SetText(const char*) asm("fn_802D7018");
    void SetWidth(float) asm("fn_802D8B10");
    void Draw() asm("fn_802D2A60");
};
struct Message {
    Text text;
};

// Loading-screen thread: while the disc reports a problem, draw its message each frame.
extern "C" void* fn_80053DDC(void*) {
    int last = 0;
    int shown = 0;                      // set but never read
    for (;;) {
        VIWaitForRetrace();
        int r = fn_801B97B0(DVDGetDriveStatus(), 0);
        if (r) {
            lbl_80404ED4 = 1;
            Message* m = new Message;
            m->text.SetAnchor(0.5f, 0.5f);
            m->text.SetPos(0.5f, 0.5f);
            m->text.SetColor(1.0f, 1.0f, 1.0f, 1.0f);
            m->text.SetText(fn_8004F378(r));
            m->text.SetWidth(512.0f);
            m->text.Draw();
            fn_802D2420();
            fn_80299188();
            delete m;
            shown = 1;
        } else if (last) {
            fn_80299188();
        }
        if (!r) shown = 0;
        last = r;
    }
}
