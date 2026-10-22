#include "port/types.h"
struct Nd { GP(Nd) prev; GP(Nd) next; GP(struct Q) q; S32 ic; S32 i10; char pad[8]; F32 f1c; };
struct Q { char pad[0x84]; U32 flags; };
struct L { GP(Nd) head; GP(Nd) tail; S32 flag; S32 count; };
struct O { char pad[0x114]; L l; char pad2[0x154 - 0x124]; S32 i154; char pad3[8]; GP(GP(Nd)) l2; };
extern "C" {
extern F32 lbl_803D5278[];
extern F32 lbl_8037B154[];
extern F32 lbl_8037B158[];
extern F32 lbl_8037B15C[];
extern F32 lbl_8037B160[];
extern char lbl_8037B0A8[];
extern S32 lbl_80405750;
int fn_801CC7C8(O*, void*, Q*);
void* fn_80274F60(int, char*, int, int);
void fn_80281F94(void* n);   // takes the previous call's result, left in r3 (protoscan LEFTOVER, 2026-10-07)
void fn_8021D0B0(int, int);
void fn_801CA940(Nd*, int);
}
extern "C" void fn_801CC884(O* o, int flag)
{
    float f31 = lbl_8037B154[0];
    if (lbl_803D5278[0] < f31) f31 = lbl_803D5278[0];
    if (flag) f31 = lbl_8037B158[0];
    Nd* n = o->l.head;
    if (n) {
        float f29 = lbl_8037B15C[0];
        float f30 = lbl_8037B160[0];
        do {
            Nd* cur = n;
            n = cur->next;
            if (fn_801CC7C8(o, (char*)o + 0x124, cur->q)) cur->f1c = f29;
            float t = cur->f1c - f31;
            cur->f1c = t;
            if (t < f30) {
                L* l = &o->l;
                fn_80281F94(fn_80274F60(0x68, lbl_8037B0A8, cur->ic, 0));
                fn_8021D0B0(lbl_80405750, cur->i10);
                cur->q->flags &= ~4u;
                if (o->l.head == cur) o->l.head = cur->next;
                else cur->prev->next = cur->next;
                if (l->tail == cur) l->tail = cur->prev;
                else cur->next->prev = cur->prev;
                if (l->flag) {
                    if (cur) fn_801CA940(cur, 3);
                } else {
                    cur->next = 0;
                    cur->prev = 0;
                }
                l->count--;
                GP(Nd)* l2 = o->l2;
                if (cur) {
                    fn_801CA940(cur, 2);
                    cur->prev = *l2;
                    *l2 = cur;
                }
                o->i154 = 1;
            }
        } while (n);
    }
}
