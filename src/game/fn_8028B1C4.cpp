// ppcdiff-plain: off the release loop ends when fn_801BBB44 unlinks the head (lbl_803D6224+0x20); the stub does not, so unsteered runs never end
// ppcdiff-run: PPC_POKE=0x803D6238=0x81000000,0x81000000=0x81000100,0x81000004=4,0x81000038=11,0x81000100=0,0x81000104=1,0x803D6244=0x82000000 PPC_AFTER=fn_801BBB44:0x803D6244+0=0
// ppcdiff-run: PPC_POKE=0x803D6238=0,0x803D6244=0x82000000 PPC_AFTER=fn_801BBB44#1:0x803D6244+0=0x82000100;fn_801BBB44#2:0x803D6244+0=0
// ppcdiff-run: PPC_POKE=0x803D6238=0,0x803D6244=0
#include "port/types.h"
struct Node { GP(Node) next; U32 flags; char pad[0x38 - 8]; S32 id; char rest[0x5c - 0x3c]; };
struct List { GP(Node) head; GP(Node) tail; S32 count; };
extern "C" {
void fn_801BBB44(List* l, Node* p);      // unlink
void fn_801BBC00(List* l, Node* p);      // append
void fn_8028B01C(int id);
void fn_802BA81C(void* p);
void fn_8028B2EC(void);
}
struct Mgr {
    S32 count;
    GP(Node) records;
    List free;
    List used;
    List done;
};
extern "C" Mgr lbl_803D6224;
extern "C" void fn_8028B1C4(void)
{
    Node* n = lbl_803D6224.used.head;
    while (n) {
        Node* c = n;
        n = n->next;
        if (c->flags & 4) fn_8028B01C(c->id);
    }
    while (lbl_803D6224.done.head) {
        Node* n = lbl_803D6224.done.head;
        fn_801BBB44(&lbl_803D6224.done, n);
        fn_801BBC00(&lbl_803D6224.used, n);
        fn_802BA81C((char*)n + 4);
    }
    fn_8028B2EC();
}
