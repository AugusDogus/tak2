#include "port/types.h"
extern "C" void* memset(void*, int, unsigned);
struct List { GP(char) head; GP(char) tail; S32 count; };
struct Mgr {
    GP(char) recA;                          // +0x00 n x 0x18
    List freeA;                          // +0x04
    List usedA;                          // +0x10
    S32 nA;                              // +0x1c
    GP(char) recB;                          // +0x20 m x 0x34
    List freeB;                          // +0x24
    S32 nB;                              // +0x30
    char pad34[0x5c - 0x34];
    S32 w5c;
    char rest[0x88 - 0x60];
};
extern "C" {
extern Mgr lbl_803D6D58;
char* MemAlloc(int, int);             // aligned heap allocation
void fn_801BBAB8(List*, int);            // list ctor
void SList__LinkArray(List*, char*, int, int);   // chain array elements into list
void fn_80273360(void);
void fn_80273370(void);
}
// Init: n 0x18-byte and m 0x34-byte records on their free lists.
extern "C" void fn_80272D24(int n, int m)
{
    memset(&lbl_803D6D58, 0, 0x88);
    lbl_803D6D58.nA = n;
    lbl_803D6D58.recA = MemAlloc(n * 0x18, 8);
    fn_801BBAB8(&lbl_803D6D58.freeA, 0);
    SList__LinkArray(&lbl_803D6D58.freeA, lbl_803D6D58.recA, lbl_803D6D58.nA, 0x18);
    fn_801BBAB8(&lbl_803D6D58.usedA, 0);
    lbl_803D6D58.nB = m;
    lbl_803D6D58.recB = MemAlloc(m * 0x34, 8);
    fn_801BBAB8(&lbl_803D6D58.freeB, 0);
    SList__LinkArray(&lbl_803D6D58.freeB, lbl_803D6D58.recB, lbl_803D6D58.nB, 0x34);
    lbl_803D6D58.w5c = 0;
    fn_80273360();
    fn_80273370();
}
