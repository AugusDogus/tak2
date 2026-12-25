#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)

struct Widget {                         // 0x19c bytes, vptr at 0x198
    char pad0[0x19c];
};
struct Hud {                            // front-end state
    char pad0[0xac];
    S32 screen;                         // 0xac
};
struct Item {                           // menu entry: a widget with parts
    Widget w;
    Widget label;                       // 0x19c
    char pad338[0x50];
    Widget icon;                        // 0x388
    Widget lock;                        // 0x524
    Widget group;                       // 0x6c0
};
struct Screen {                         // vptr at 8
    char pad0[0x10];
    char menu[4];                       // 0x10
};
extern "C" {
extern GP(Hud) lbl_80404EDC;
extern F32 lbl_8039121C[8], lbl_8039123C[8], lbl_8039125C[8];   // per-item layout tables
int fn_802D2358(char*);                 // number of items
Item* fn_8003DC0C(char*, int);          // first item
void fn_802D24E4(Widget*, char*, int, int, int, int);   // widget from texture bank entry
void fn_802D32EC(Widget*, float, float, float, float);  // colour
float fn_802D2388(void);                // screen width
float fn_802D84D0(Widget*);             // text width
float fn_802D4064(Widget*);             // height
float fn_802D405C(Widget*);             // width
void fn_802D3198(Widget*, float);       // set width
void fn_802D31A0(Widget*, float);       // set height
void fn_802D30A8(Widget*, float, float);   // offset
void fn_802D3004(Widget*, float, float);   // position
void fn_802D89C8(Widget*, float, float, float, float, float);
void fn_802D8B30(Widget*, float, float);
void fn_802D3EB8(Widget*);
void fn_802D3ED8(Widget*, int, int, int, int);
void fn_802D309C(Widget*, float, float);   // scale
void fn_802D30D4(Widget*);
void fn_802D31F4(Widget*, int);         // flags
void fn_802D30C8(Widget*, float, float);
void fn_802D3848(Widget*, float, float, float, float);   // texture rectangle
}

// Screen vtable entry 0x28 returns the texture bank, widget vtable entry 0x330 the next item.
#define VTHIS(o, vo, d) ((char*)(o) + F(S16, F(GP(char), o, vo), d))
#define VFN(R, args, o, vo, d) PORT_FNAT(R, args, F(GP(char), o, vo), (d) + 4)
#define BANK() VFN(char*, (char*), s, 8, 0x28)(VTHIS(s, 8, 0x28))
#define NEXT(it) VFN(Item*, (char*), it, 0x198, 0x330)(VTHIS(it, 0x198, 0x330))

// Lay out every entry of the extras menu: its icon, its label and, in a locked screen, a lock icon.
// Above screen 0 the entries form a list with offsets from the per-item tables, on screen 0 each
// entry has its own place.
extern "C" void fn_80042E44(Screen* s) {
    int i = 0;
    int n = fn_802D2358(s->menu);
    Item* it = fn_8003DC0C(s->menu, 0);
    for (; i < n; i++) {
        if (it) {
            if (lbl_80404EDC->screen > 0) {
                fn_802D24E4(&it->icon, BANK(), 0x12345678, 0, 1, 1);
                fn_802D32EC(&it->icon, 0.0f, 0.0f, 0.0f, 0.0f);
                fn_802D3198(&it->icon, fn_802D2388() * 0.9f);
                fn_802D31A0(&it->icon, 35.0f);
                fn_802D30A8(&it->icon, lbl_8039125C[i] + -116.0f, lbl_8039123C[i]);
                float x = 40.0f;
                float y = i * 53.0f + 8.0f;
                fn_802D3004(&it->group, x, y);
                fn_802D89C8(&it->label, 30.0f, -4.0f, 0.0f, 0.0f, 0.0f);
                fn_802D3004(&it->label, fn_802D84D0(&it->label) * -0.5f, fn_802D4064(&it->icon) * 0.34f);
                fn_802D30A8(&it->label, 276.0f - lbl_8039125C[i], 5.0f);
                fn_802D32EC(&it->label, 0.643f, 0.651f, 0.929f, 1.0f);
                fn_802D8B30(&it->label, 1000.0f, 100.0f);
                fn_802D3EB8(&it->label);
                fn_802D24E4(&it->lock, BANK(), 0x26, 0, 1, 1);
                fn_802D309C(&it->lock, 0.5f, 0.5f);
                fn_802D30D4(&it->lock);
                fn_802D31F4(&it->lock, 0x3000);
                fn_802D3004(&it->lock, x, y);
                fn_802D30C8(&it->lock, 0.8f, 0.8f);
                fn_802D30A8(&it->lock, lbl_8039121C[i], lbl_8039123C[i] + 18.0f);
                fn_802D3848(&it->lock, 0.0f, 0.0f, 1.0f, 1.0f);
                fn_802D32EC(&it->lock, 1.0f, 1.0f, 1.0f, 0.5f);
            } else {
                switch (i) {
                case 0:
                default:
                    fn_802D24E4(&it->icon, BANK(), 7, 0, 1, 1);
                    fn_802D3004(&it->group, -185.0f, -82.0f);
                    fn_802D30A8(&it->label, 55.0f, 31.0f);
                    break;
                case 1:
                    fn_802D24E4(&it->icon, BANK(), 7, 0, 1, 1);
                    fn_802D3848(&it->icon, 1.0f, 0.0f, 0.0f, 1.0f);
                    fn_802D3004(&it->group, 211.0f, -82.0f);
                    fn_802D30A8(&it->label, 70.0f, 31.0f);
                    break;
                case 2:
                    fn_802D24E4(&it->icon, BANK(), 5, 0, 1, 1);
                    fn_802D3848(&it->icon, 1.0f, 0.0f, 0.0f, 1.0f);
                    fn_802D3004(&it->group, 236.0f, 180.0f);
                    fn_802D30A8(&it->label, 85.0f, 31.0f);
                    break;
                case 3:
                    fn_802D24E4(&it->icon, BANK(), 3, 0, 1, 1);
                    fn_802D3004(&it->group, 24.0f, 260.0f);
                    fn_802D30A8(&it->label, 68.0f, 26.0f);
                    break;
                case 4:
                    fn_802D24E4(&it->icon, BANK(), 5, 0, 1, 1);
                    fn_802D3004(&it->group, -210.0f, 180.0f);
                    fn_802D30A8(&it->label, 110.0f, 31.0f);
                    break;
                }
                fn_802D32EC(&it->icon, 1.0f, 1.0f, 1.0f, 1.0f);
                fn_802D3198(&it->icon, fn_802D405C(&it->icon) * 1.2f);
                fn_802D89C8(&it->label, 34.5f, -4.0f, 0.0f, 0.0f, 0.0f);
                fn_802D32EC(&it->label, 0.643f, 0.651f, 0.929f, 1.0f);
                fn_802D8B30(&it->label, 208.0f, 100.0f);
                fn_802D3ED8(&it->label, 1, 0xff, 2, 2);
            }
            fn_802D309C(&it->label, 0.0f, 0.5f);
            it = NEXT(it);
        }
    }
}
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_802D2358=1,fn_8003DC0C=0x92100000 PPC_VRET=0x92500000 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0x1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_802D2358=3,fn_8003DC0C=0x92100000 PPC_VRET=0x92500000 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_802D2358=5,fn_8003DC0C=0x92100000 PPC_VRET=0x92500000 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_802D2358=6,fn_8003DC0C=0x92100000 PPC_VRET=0x92500000 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0xffffffff
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_802D2358=0,fn_8003DC0C=0x92100000 PPC_VRET=0x92500000 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_802D2358=2,fn_8003DC0C=0x92100000 PPC_VRET=0x92500000 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0x2
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_802D2358=5,fn_8003DC0C=0x92100000 PPC_VRET=0x92500000 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0x1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_802D2358=7,fn_8003DC0C=0x92100000 PPC_VRET=0x92500000 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_802D2358=4,fn_8003DC0C=0x92100000 PPC_VRET=0x92500000 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_802D2358=5,fn_8003DC0C=0 PPC_VRET=0x92500000 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0x0
// ppcdiff-run: PPC_POKE=0x80404EDC=0x92300000,0x923000ac=1 PPC_RET=fn_802D2358=3,fn_8003DC0C=0x92600000 PPC_VRET=0x92600000
// ppcdiff-run: PPC_POKE=0x80404EDC=0x92300000,0x923000ac=0 PPC_RET=fn_802D2358=7,fn_8003DC0C=0x92600000 PPC_VRET=0x92600000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=0x80404EDC=0x92300000,0x923000ac=0 PPC_RET=fn_802D2358=2,fn_8003DC0C=0 PPC_VRET=0
// ppcdiff-run: PPC_POKE=0x80404EDC=0x92300000,0x923000ac=2 PPC_RET=fn_802D2358=0,fn_8003DC0C=0x92600000
