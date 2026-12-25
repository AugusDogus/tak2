// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
int fn_80238C4C(char *);
void *fn_801BB8D8(int);
char * fn_8018E650(char *, const char *, ...);
char * fn_80190DEC(char *, const char *);
char * fn_8030C7F0(const char *, int);
extern const char lbl_80380070[];
extern const char lbl_8038007C[];
extern S32 lbl_80405760;

typedef struct FMNode { char name[0x80]; S32 val; GP(FMNode) prev; GP(FMNode) next; } FMNode;
typedef struct FMQH { GP(FMNode) head; GP(FMNode) tail; S32 f8; S32 count; } FMQH;
typedef struct FMQ { S32 pad0; FMQH q; } FMQ;

int fn_8023857C(FMQ *arg0, char *arg1, int arg2) {
    char path[256];
    char tmp[252];
    char *sep;
    FMNode *node;
    FMNode *h;
    FMQH *q;

    if (lbl_80405760 != 0) {
        fn_80190DEC(tmp, arg1);
        sep = fn_8030C7F0(tmp, '\\');
        if ((sep == 0) && (sep = fn_8030C7F0(tmp, '/'), (sep == 0))) {
            fn_8018E650(path, lbl_80380070, tmp, tmp);
        } else {
            *sep = 0;
            sep += 1;
            fn_8018E650(path, lbl_8038007C, tmp, sep, sep);
        }
    } else {
        fn_80190DEC(path, arg1);
    }
    if (fn_80238C4C(path) == 0) {
        return 0;
    }
    node = (FMNode *) fn_801BB8D8(0x8C);
    if (node == 0) {
        return 0;
    }
    fn_80190DEC(node->name, path);
    node->val = arg2;
    q = &arg0->q;
    h = q->head;
    if (h == 0) {
        q->tail = node;
        q->head = node;
        node->next = h;
        node->prev = h;
    } else {
        node->next = 0;
        node->prev = q->tail;
        q->tail->next = node;
        q->tail = node;
    }
    q->count += 1;
    return 1;
}
}
