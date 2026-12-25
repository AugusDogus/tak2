// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
void GroundDecalSet__ReleaseDecal(void*, void*);
void Heap_DeleteArray(void*);
void Heap_Delete(void*);
}
extern "C" void GroundDecalSet__Destroy(void *arg0, int arg1) {
    void *head;
    void *cur;
    char *p2;
    char *p3;
    void *arr;
    int n;
    int cnt;
    int idx;
    void *e;
    void *data;
    void *node;
    void *tail;
    head = PORT_F(GP(void), arg0, 0x34);
    if (head != 0) {
        do {
            cur = head;
            head = PORT_F(GP(void), head, 0xF8);
            GroundDecalSet__ReleaseDecal(arg0, cur);
        } while (head != 0);
    }
    p2 = (char*)arg0 + 68;
    p3 = (char*)arg0 + 52;
    arr = PORT_F(GP(void), p2, 8);
    if (arr != 0) {
        n = PORT_F(S32, arr, 4);
        if (n > 0) {
            cnt = n;
            idx = 0;
            do {
                e = *(GP(void)*)((char*)PORT_F(GP(void), PORT_F(GP(void), p2, 8), 0) + idx);
                if (e != 0) {
                    Heap_DeleteArray(e);
                }
                idx += 4;
                cnt -= 1;
            } while (cnt != 0);
        }
        data = PORT_F(GP(void), p2, 8);
        if (data != 0) {
            e = PORT_F(GP(void), data, 0);
            if (e != 0) {
                Heap_Delete(e);
            }
            Heap_Delete(data);
        }
        PORT_F(GP(void), p2, 8) = 0;
    }
    if (PORT_F(GP(void), p3, 8) != 0 && PORT_F(GP(void), arg0, 0x34) != 0) {
        do {
            node = PORT_F(GP(void), p3, 0);
            tail = PORT_F(GP(void), p3, 4);
            PORT_F(GP(void), p3, 0) = PORT_F(GP(void), node, 0xF8);
            if (tail == node) {
                PORT_F(GP(void), p3, 4) = PORT_F(GP(void), node, 0xF4);
            } else {
                PORT_F(GP(void), PORT_F(GP(void), node, 0xF8), 0xF4) = PORT_F(GP(void), node, 0xF4);
            }
            if (PORT_F(GP(void), p3, 8) != 0) {
                Heap_Delete(node);
            } else {
                PORT_F(GP(void), node, 0xF4) = 0;
                PORT_F(GP(void), node, 0xF8) = 0;
            }
            PORT_F(S32, p3, 12) = PORT_F(S32, p3, 12) - 1;
        } while (PORT_F(GP(void), p3, 0) != 0);
    }
    if (arg1 & 1) {
        Heap_Delete(arg0);
    }
}
