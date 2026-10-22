// ppcdiff-run: PPC_RET=fn_8029BD24=1 PPC_SEEDSTUB=1 PPC_ARGS=a2=1 PPC_POKE=a1+0x2f8=1,a1+0x2e4=2,0x803D6A54=0x81000000,0x81000000=0x82000000,0x81000004=0x82000100,0x82000000=0x83000000,0x82000010=0,0x82000100=0x83000100,0x82000110=0x82000200,0x82000200=0x83000200,0x82000210=0
// ppcdiff-run: PPC_RET=fn_8029BD24=1 PPC_SEEDSTUB=1 PPC_ARGS=a2=1,a3=0 PPC_POKE=a1+0x2f8=1,a1+0x2e4=2,0x803D6D44=1,0x803D6A54=0x81000000,0x81000000=0x82000000,0x81000004=0x82000100,0x82000000=0x83000000,0x82000010=0,0x82000100=0x83000100,0x82000110=0x82000200,0x82000200=0x83000200,0x82000210=0,0x83000000=0x00040000,0x83000100=0x00800000,0x83000200=0
// ppcdiff-run: PPC_RET=fn_8029BD24=1 PPC_SEEDSTUB=1 PPC_ARGS=a2=1,a4=0x83000100 PPC_POKE=a1+0x2f8=0,a1+0x2e4=2,0x803D6A54=0x81000000,0x81000000=0x82000000,0x81000004=0x82000100,0x82000000=0x83000000,0x82000010=0,0x82000100=0x83000100,0x82000110=0x82000200,0x82000200=0x83000200,0x82000210=0,0x83000200=0x00020000
// ppcdiff-run: PPC_RET=fn_8029BD24=1 PPC_ARGS=a2=1,a3=0 PPC_POKE=a1+0x2f8=1,a1+0x2e4=1,0x803D6A54=0x81000000,0x81000000=0x82000000,0x82000000=0x83000000,0x82000010=0
#include "port/types.h"
struct Ent { char pad[0x40]; F32 x, y, z; };
struct Node { GP(Ent) e; char pad[0xc]; GP(Node) next; };
extern "C" {
extern GP(GP(Node)) lbl_803D6A50[];
extern S32 lbl_803D6D1C[];
extern F32 lbl_803D5FB8[];
int fn_8029BD24(int);
int fn_802720D4(char*, char*, char*, int, int, int);
int fn_802993EC(void);
void fn_802B23A0(int);
void fn_802BA2C4(int);
void fn_802BA170(void);
void fn_802BA254(void);
void fn_802B97D8(char*);
void fn_80276990(Ent*, float);
}
extern "C" void fn_8029CBFC(char* o, int idx, char* a, Ent* skip)
{
    if (!fn_8029BD24(idx))
        return;
    int i, end, step;
    if (*(S32*)(o + 0x2f4 + idx * 4) == 0 || *(S32*)(o + 0x2f4 + idx * 4) != 1) {
        end = -1;
        step = -1;
        i = *(S32*)(o + 0x2e0 + idx * 4) - 1;
    } else {
        i = 0;
        end = *(S32*)(o + 0x2e0 + idx * 4);
        step = 1;
    }
    while (i != end) {
        int next = i + step;
        Node* n = lbl_803D6A50[idx][i];
        if (n) {
            do {
                Ent* e = n->e;
                n = n->next;
                if (e == skip)
                    continue;
                if (lbl_803D6D1C[10] && (*((unsigned char*)e + 1) & 0x80))
                    continue;
                int ok = 1;
                if (a)
                    ok = fn_802720D4(a, (char*)e + 0x50, (char*)e + 0x60, 0, 0, (*(U16*)((char*)e + 2) >> 9) & 1);   // flag bit is the 6th argument (r8)
                if (!ok)
                    continue;
                if (fn_802993EC()) {
                    fn_802B23A0(0);
                    fn_802BA2C4(2);
                    fn_802BA170();
                    fn_802B97D8((char*)e + 0x10);
                }
                float d = lbl_803D5FB8[6] * e->y + lbl_803D5FB8[2] * e->x + lbl_803D5FB8[10] * e->z + lbl_803D5FB8[14];
                fn_80276990(e, -d);
                if (fn_802993EC()) {
                    fn_802B23A0(0);
                    fn_802BA2C4(2);
                    fn_802BA254();
                }
            } while (n);
        }
        i = next;
    }
}
