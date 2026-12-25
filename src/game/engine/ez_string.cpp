// EzString, a text on the heap, and the null-safe character functions it is built on.
#define OWNS_802D6350
#include "game/functions.h"
#include "game/array.h"
#include "game/string.h"

extern "C" const char _ctype_[];            // character classes of the C library, entry 0 is EOF
enum { kCtypeUpper = 1 };

// Length of a text, 0 for a null pointer.
extern "C" int EzString__StrLen(const char* s)
{
    int n = 0;
    if (s) while (s[n]) n++;
    return n;
}

// Copies a text; a null source gives an empty text. Returns the new length.
extern "C" int EzString__StrCopy(char* to, const char* from)
{
    if (to) {
        *to = 0;
        if (from) memcpy(to, from, EzString__StrLen(from) + 1);
    }
    return EzString__StrLen(to);
}

// Copies at most max characters, the terminator included. A longer text is cut and gets no terminator here.
extern "C" int EzString__StrNCopy(char* to, const char* from, int max)
{
    if (to) {
        *to = 0;
        if (from) {
            int n = EzString__StrLen(from) + 1;
            if (n > max) n = max;
            memcpy(to, from, n);
        }
    }
    return EzString__StrLen(to);
}

// Compares two texts: 0 if equal, else the first difference as b - a, the reverse of strcmp.
extern "C" int EzString__StrCompare(const signed char* a, const signed char* b)
{
    if (a == b) return 0;
    if (a && !b) return *a;
    if (b && !a) return -*b;
    int i = 0;
    while (a[i] == b[i]) {
        if (a[i] == 0) return 0;
        i++;
    }
    return b[i] - a[i];
}

static inline int ToLower(int c)
{
    if ((_ctype_ + 1)[(unsigned)c] & kCtypeUpper) c += 'a' - 'A';
    return c;
}

// The same without regard to case. The difference returned is that of the characters as they are.
extern "C" int EzString__StrCompareNoCase(const signed char* a, const unsigned char* b)
{
    if (a == (const signed char*)b) return 0;
    if (a && !b) return *a;
    if (b && !a) return -(signed char)*b;
    int i = 0;
    int other;
    while (ToLower(a[i]) == ToLower((signed char)(other = b[i]))) {
        if (a[i] == 0) return 0;
        i++;
    }
    return (signed char)b[i] - a[i];
}

// -1 if a comes after b, else 0.
extern "C" int EzString__StrGreater(const char* a, const char* b)
{
    int i = 0;
    while (a[i] == b[i]) {
        if (a[i] == 0) return 0;
        i++;
    }
    if ((signed char)a[i] - (signed char)b[i] > 0) return -1;
    return 0;
}

EzString::EzString()
{
    cap = 0;
    buf = 0;
}

EzString::~EzString()
{
    EzString::EzString_v04();
}

void EzString::Reserve(int n)
{
    if (buf) delete[] buf;
    buf = new char[n + 1];
    if (buf) {
        buf[n] = 0;
        buf[0] = 0;
    }
    cap = n;
}

void EzString::Resize(int n)
{
    char* resized = new char[n + 1];
    if (resized) {
        resized[n] = 0;
        EzString__StrNCopy(resized, buf, n);
        if (buf) delete[] buf;
        buf = resized;
        cap = n;
    }
}

void EzString::ShrinkToFit()
{
    Resize(EzString_v10());
}

// Frees the buffer.
void EzString::EzString_v04()
{
    if (buf) delete[] buf;
    buf = 0;
    cap = 0;
}

void EzString::Assign(const char* s)
{
    int n = EzString__StrLen(s);
    if (n > cap) Reserve(n);
    EzString__StrCopy(buf, s);
}

void EzString::AssignInt(int v)
{
    Assign(CMenuItem__Printf("%d", v));
}

void EzString::AssignFloat(double v)
{
    Assign(CMenuItem__Printf("%f", v));
}

// The text, null if there is no buffer.
char* EzString::EzString_v08()
{
    return buf;
}

// Character i, 0 if there is no buffer.
int EzString::GetChar(int i)
{
    char* s = EzString_v08();
    if (s) return s[i];
    return 0;
}

// Length of the text.
int EzString::EzString_v10()
{
    return EzString__StrLen(buf);
}

// The text as a whole number.
int EzString::EzString_v11()
{
    return atoi(buf);
}

// The text as a float.
float EzString::EzString_v12()
{
    return (float)atof(buf);
}

// Equality with a text. The tests return -1 for true.
int EzString::EzString_v13(const char* s)
{
    int difference = EzString__StrCompare((const signed char*)buf, (const signed char*)s);
    int equal = -1;
    if (difference == 0) return equal;
    return 0;
}

int EzString::EqualsEzString(EzString* s)
{
    return EzString_v13(s->EzString_v08());
}

// operator== with a string and with a text.
int EzString::EzString_v19(EzString* s)
{
    return EqualsEzString(s);
}

int EzString::EzString_v20(const char* s)
{
    return EzString_v13(s);
}

// These two return 1 for true.
int EzString::OperatorNotEqualsEzString(EzString* s)
{
    return EqualsEzString(s) == 0;
}

int EzString::OperatorNotEquals(const char* s)
{
    return EzString_v13(s) == 0;
}

// Order of two texts: 0 if equal, positive if s comes after this one.
int EzString::EzString_v15(const char* s)
{
    return EzString__StrCompare((const signed char*)buf, (const signed char*)s);
}

int EzString::CompareEzString(EzString* s)
{
    return EzString_v15(s->EzString_v08());
}

// The same without regard to case.
int EzString::EzString_v17(const char* s)
{
    return EzString__StrCompareNoCase((const signed char*)buf, (const unsigned char*)s);
}

int EzString::CompareNoCaseEzString(EzString* s)
{
    return EzString_v17(s->EzString_v08());
}

// operator= with a text.
void EzString::EzString_v23(const char* s)
{
    Assign(s);
}

// Takes the first n characters of s. Only a buffer that had to grow gets a terminator behind them.
void EzString::AssignN(const char* s, int n)
{
    if (EzString__StrLen(s) < n) {
        EzString_v23(s);
    } else {
        if (n > cap) Reserve(n);
        memcpy(buf, s, n);
    }
}
