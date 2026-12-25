#ifndef GAME_STRING_H
#define GAME_STRING_H
#include "port/types.h"
#include "game/check.h"

#ifndef TAK2_HOST
extern "C" const char _ctype_[];     // character classes of the C library, entry 0 is EOF
enum { kCtypeUpper = 1, kCtypeLower = 2 };

static inline int ToLower(int c) { return (_ctype_ + 1)[(unsigned)c] & kCtypeUpper ? c - 'A' + 'a' : c; }
static inline int ToUpper(int c) { return (_ctype_ + 1)[(unsigned)c] & kCtypeLower ? c - 'a' + 'A' : c; }

// Heap-allocated text, member of the text menu items (the name comes from the functions EzString__*).
// The character functions EzString__StrLen, StrCopy, StrNCopy and StrGreater are free functions.
struct EzString {
    S32 cap;     // characters that fit, without the terminator
    char* buf;   // 0x04, may be null
    // vtable pointer at 0x08, vtable 0x803894B0

    EzString();                                            // 0x802D65E4
    virtual ~EzString();                                   // slot 0, 0x802D6604
    virtual void Reserve(int n);                           // slot 1, new empty buffer for n characters
    virtual void Resize(int n);                            // slot 2, new buffer that keeps the text
    virtual void ShrinkToFit();                            // slot 3
    virtual void EzString_v04();                           // slot 4, 0x802D677C, frees the buffer
    virtual void Assign(const char* s);                    // slot 5
    virtual void AssignInt(int v);                         // slot 6
    virtual void AssignFloat(double v);                    // slot 7
    virtual char* EzString_v08();                          // slot 8, 0x802D68E0, returns buf
    virtual int GetChar(int i);                            // slot 9
    virtual int EzString_v10();                            // slot 10, 0x802D6940, length of the text
    virtual int EzString_v11();                            // slot 11, 0x802D6964, atoi
    virtual float EzString_v12();                          // slot 12, 0x802D6988, atof
    virtual int EzString_v13(const char* s);               // slot 13, 0x802D69B0, -1 if equal, else 0
    virtual int EqualsEzString(EzString* s);               // slot 14
    virtual int EzString_v15(const char* s);               // slot 15, 0x802D6B28, compares
    virtual int CompareEzString(EzString* s);              // slot 16
    virtual int EzString_v17(const char* s);               // slot 17, 0x802D6BB0, compares without case
    virtual int CompareNoCaseEzString(EzString* s);        // slot 18
    virtual int EzString_v19(EzString* s);                 // slot 19, 0x802D6A48, calls slot 14
    virtual int EzString_v20(const char* s);               // slot 20, 0x802D6A7C, calls slot 13
    virtual int OperatorNotEqualsEzString(EzString* s);    // slot 21
    virtual int OperatorNotEquals(const char* s);          // slot 22
    virtual void EzString_v23(const char* s);              // slot 23, 0x802D6C38, calls Assign
    virtual void AssignN(const char* s, int n);            // slot 24, the first n characters
};
SIZE_CHECK(EzString, 0xC);
#endif
#endif
