#ifndef GAME_LAZY_VALUE_H
#define GAME_LAZY_VALUE_H
#include "port/types.h"
#include "game/check.h"
#ifndef TAK2_HOST
// Base of the values that are computed on demand (descriptive name).
struct LazyValueBase {
    S32 valid;
    // vtable pointer at 0x04, vtable 0x8036D610
    LazyValueBase() { valid = 0; }
    virtual void Set(const void* v) = 0;   // slot 0, stores a value and marks it valid
    virtual void Get(void* out) = 0;       // slot 1, calls the method of the owner first if there is no valid value
};
SIZE_CHECK(LazyValueBase, 0x8);

// Value of type V computed by a member function of T, which stores it with Set.
template <class T, class V> struct LazyValue : LazyValueBase {
    typedef void (T::*Method)();
    T* owner;     // 0x08
    Method fn;    // 0x0C
    V value;      // 0x14
    LazyValue()
    {
        owner = 0;
        fn = 0;
    }
    void Init(T* o, Method f) { fn = f; owner = o; }
    virtual void Set(const void* v);
    virtual void Get(void* out);
};
#endif
#endif
