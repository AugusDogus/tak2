#include "port/types.h"
#include "game/vtab.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
double fn_8018F6F8(const char*);   // atof
const char* fn_802D6284(const char*, ...);   // format into a static buffer
int fn_802D6458(const char*, const char*);   // strcmp
void fn_802D2A60(void*);
extern char lbl_803850C8[], lbl_80384F90[];
extern F32 lbl_803850D0[], lbl_803850D4[], lbl_803850D8[], lbl_803850DC[];
}
// Menu entry (vptr at +0x10). Slot n sits at vtable offset 8 + 8 * n.
struct Entry {
    char pad[0x10];
    virtual const char* Name();          // +0x08
    VS8(a)
    virtual Entry* Next();               // slot 9
    virtual void b0();
    virtual Entry* First();              // slot 11
    virtual void b1(); virtual void b2();
    virtual int Count();                 // slot 14
    VS8(c) VS8(d) VS7(e)
    virtual const char* Text(int i);     // slot 38
    VS8(f) VS4(g)
    virtual int IsSwitch();              // slot 51
    virtual void h0();
    virtual Entry* List();               // slot 53
    virtual Entry* Selected();           // slot 54
};
// Slot wrapper object (vptr at +0x2c).
struct Slot {
    char pad[0x2c];
    virtual void v0(); VS8(h) VS8(i) VS7(k)
    virtual void Select(int);            // slot 24
    VS7(j)
    virtual float Width();               // slot 32
};
// HUD widget (vptr at +0x198).
struct Wd {
    char pad[0x198];
    virtual void w0(); VS8(m) VS6(n)
    virtual void SetPos(float, float);   // slot 15
    VS8(o) VS8(p)
    virtual void SetColor(int, int, int, int);   // slot 32
    VS5(r)
    virtual void SetRect(float, float, float, float, float);   // slot 38
    VS8(t) VS2(u)
    virtual void SetFlags(int);          // slot 49
    VS1(v)
    virtual void Show();                 // slot 51
    VS1(x)
    virtual void Hide();                 // slot 53
    VS8(y) VS3(z)
    virtual float Height();              // slot 65
    VS8(cc) VS8(dd) VS8(ee) VS8(ff) VS4(gg)
    virtual void SetText(const char*);   // slot 102
};

// Debug menu page: lays the entries of the list T->List() out over the 18 slot columns (T+0x260 title, +0x2a8 back, +0x2f0 value,
// +0x338 name widgets, +0x3f8 slot objects); every entry that has all widgets gets its name/value text, a highlight colour when
// it is the selected entry, and the value bar position parsed from its text. Unused slots are hidden.
extern "C" void fn_802CAE30(char* T) {
    if (F(int, T, 0x444) == 0) return;
    Entry* list = ((Entry*)T)->List();
    if (list) {
        Entry* it = list->First();
        int n = list->Count();
        int off = 0;
        GP(char)* w0 = (GP(char)*)(T + 0x260);
        int cnt = n;
        if (n > 0) {
            float k1 = lbl_803850D8[0];
            float k2 = lbl_803850DC[0];
            do {
                Wd* W0 = *(GP(Wd)*)w0;
                if (W0 && F(Wd*, T + 0x2a8, off) && F(Wd*, T + 0x2f0, off) && F(Wd*, T + 0x338, off)) {
                    Wd* W1 = F(Wd*, T + 0x2a8, off);
                    Wd* W2 = F(Wd*, T + 0x2f0, off);
                    Wd* W3 = F(Wd*, T + 0x338, off);
                    W0->Show();
                    W1->Show();
                    W3->Show();
                    if (it->Text(1)) {
                        Wd* w = F(Wd*, T + 0x338, off);
                        const char* a = it->Text(0);
                        const char* b = it->Text(1);
                        w->SetText(fn_802D6284(lbl_803850C8, a, b));
                    } else {
                        Wd* w = F(Wd*, T + 0x338, off);
                        w->SetText(it->Text(0));
                    }
                    F(Wd*, T + 0x2f0, off)->SetColor(0, 0, 0, 0x80);
                    if (it == ((Entry*)T)->Selected()) {
                        if (it->IsSwitch()) F(Slot*, T + 0x3f8, off)->Select(0);   // (the original goes through the slot's sub-object)
                        (*(GP(Wd)*)w0)->SetColor(0x60, 0, 0, 0xc0);
                        F(Wd*, T + 0x2a8, off)->SetColor(0x60, 0, 0, 0xc0);
                        if (F(int, T, 0xc0) != 0) {
                            (*(GP(Wd)*)w0)->SetColor(0, 0, 0, 0xff);
                            F(Wd*, T + 0x2a8, off)->SetColor(0, 0, 0, 0xff);
                            F(Wd*, T + 0x2f0, off)->SetColor(0, 0, 0, 0xff);
                        }
                    } else {
                        F(Wd*, T + 0x338, off)->SetColor(0xff, 0xff, 0xff, 0xff);
                        (*(GP(Wd)*)w0)->SetColor(0, 0, 0xc0, 0);
                        F(Wd*, T + 0x2a8, off)->SetColor(0, 0, 0xc0, 0x80);
                    }
                    Slot* sl = F(Slot*, T + 0x3f8, off);
                    Wd* v1 = F(Wd*, T + 0x2a8, off);
                    float wd = sl->Width();
                    v1->SetRect(lbl_803850D0[0], lbl_803850D0[0], lbl_803850D4[0], lbl_803850D0[0], wd);
                    if (it->Text(1)) {
                        if (fn_802D6458(lbl_80384F90, it->Name()) == 0) {
                            Wd* v2 = F(Wd*, T + 0x2f0, off);
                            const char* t = it->Text(1);
                            float lo = F(float, it, 0x458);
                            float hi = F(float, it, 0x45c) - lo;
                            float x = (float)fn_8018F6F8(t);
                            x = (x - lo) * k1;
                            x = x / hi + k2;
                            v2->SetPos(x, v2->Height());
                            F(Wd*, T + 0x2f0, off)->SetFlags(-100);
                        } else {
                            Wd* v2 = F(Wd*, T + 0x2f0, off);
                            float x = (float)fn_8018F6F8(it->Text(1));
                            x = x * k1 + k2;
                            v2->SetPos(x, v2->Height());
                        }
                        F(Wd*, T + 0x2f0, off)->Show();
                    } else {
                        F(Wd*, T + 0x2f0, off)->Hide();
                    }
                }
                it = it->Next();
                off += 4;
                w0++;
                cnt--;
            } while (cnt != 0);
        }
        if (n <= 0x11) {
            int k = n * 4;
            GP(char)* p = (GP(char)*)(T + 0x260 + k);
            for (int c = 0x12 - n; c != 0; c--) {
                Wd* W0 = *(GP(Wd)*)p;
                p++;
                if (W0 && F(Wd*, T + 0x2a8, k) && F(Wd*, T + 0x2f0, k) && F(Wd*, T + 0x338, k)) {
                    Wd* W1 = F(Wd*, T + 0x2a8, k);
                    Wd* W2 = F(Wd*, T + 0x2f0, k);
                    Wd* W3 = F(Wd*, T + 0x338, k);
                    W0->Hide();
                    W1->Show();
                    W2->Hide();
                    W3->Hide();
                    F(Wd*, T + 0x2a8, k)->SetColor(0, 0, 0, 0x40);
                }
                k += 4;
            }
        }
    }
    fn_802D2A60(T + 0xc4);
}
