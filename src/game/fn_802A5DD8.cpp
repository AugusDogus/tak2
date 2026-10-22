// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
struct Sub { char pad[0x14]; unsigned n; };
struct P { char pad[0x108]; int f108; };
struct E { char pad[0x1c]; Sub* s; char pad2[8]; int* v; unsigned char* t; };
struct O { char pad[0xf0]; E* e[1]; };
extern "C" {
extern int (*lbl_80405840)(P*);
extern const float lbl_80384198[];
int fn_802A5CE4(P*);
int fn_802A5D24(P*);
int fn_802A5D44(int);
int fn_80275D48(int);
}
extern "C" void fn_802A5DD8(O* o, int idx, int flag)
{
    E* e = o->e[idx];
    if (e) {
        unsigned j = 0;
        int off = 0;
        if (j < e->s->n) {
            do {
                if (flag) {
                    int t = e->t[j];
                    if (t == 1) {
                        P* p = (P*)*(int*)((char*)e->v + off);
                        if (fn_802A5CE4(p)) {
                            e->t[j] = 6;
                            *(int*)((char*)e->v + off) = p->f108;
                            if (lbl_80405840) {
                                if (lbl_80405840(p)) {
                                    e->t[j] = t;
                                    *(float*)((char*)e->v + off) = lbl_80384198[0];
                                }
                            }
                        } else {
                            int q = fn_802A5D24(p);
                            if (q) {
                                e->t[j] = 7;
                                *(int*)((char*)e->v + off) = q;
                            }
                        }
                    }
                } else {
                    int t = e->t[j];
                    if (t == 6) {
                        int* v = e->v;
                        int a = *(int*)((char*)v + off);
                        e->t[j] = 1;
                        *(int*)((char*)v + off) = fn_802A5D44(a);
                    } else if (t == 7) {
                        int* v = e->v;
                        int a = *(int*)((char*)v + off);
                        e->t[j] = 1;
                        *(int*)((char*)v + off) = fn_80275D48(a);
                    }
                }
                j++;
                off += 4;
            } while (j < e->s->n);
        }
    }
}
