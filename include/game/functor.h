#ifndef GAME_FUNCTOR_H
#define GAME_FUNCTOR_H
#include "port/types.h"
#include "game/check.h"
#ifndef TAK2_HOST
// Objects that call a member function of their owner. Every owner class has its own vtable for each template, so a
// file that uses one declares `extern template struct FunctorA<Owner>;` first; otherwise the compiler emits the
// vtable there. The class that owns the vtable instantiates it: `template struct FunctorA<Owner>;`.

// Base: one virtual at slot 0 (descriptive name). Not pure here, so that no vtable of the base is emitted.
struct Functor {
    // vtable pointer at 0x00
    virtual void Call();
};

// The three kinds that follow have the same layout and different vtables. They have no common base with the members: the copy
// constructor of a state that holds one would then store the vtable twice.

// Handlers in the event table of an avatar state (entries 0, 12 and 15).
template <class T> struct FunctorA : Functor {
    typedef void (T::*Method)();
    T* owner;     // 0x04
    Method fn;    // 0x08

    FunctorA() {}
    FunctorA(T* o, Method f) { owner = o; fn = f; }
    void Init(T* o, Method f) { owner = o; fn = f; }
    virtual void Call();
};

// Handler in the last entry (57) of the event table.
template <class T> struct FunctorB : Functor {
    typedef void (T::*Method)();
    T* owner;     // 0x04
    Method fn;    // 0x08

    FunctorB() {}
    FunctorB(T* o, Method f) { owner = o; fn = f; }
    void Init(T* o, Method f) { owner = o; fn = f; }
    virtual void Call();
};

// Handler registered by name for an animation event. Call does nothing if the owner or the method is null.
template <class T> struct EventFunctor : Functor {
    typedef void (T::*Method)();
    T* owner;     // 0x04
    Method fn;    // 0x08

    EventFunctor() { owner = 0; fn = 0; }
    EventFunctor* Set(T* o, Method f)
    {
        owner = o;
        fn = f;
        return this;
    }
    virtual void Call();
};

// Base of the values that are computed on demand (descriptive name). The slots are pure in the original.
struct LazyValueBase {
    S32 valid;
    // vtable pointer at 0x04, vtable 0x8036D610
    LazyValueBase() { valid = 0; }
    virtual void Set(const void* v);   // slot 0, stores a value and marks it valid
    virtual void Get(void* out);       // slot 1, calls the method of the owner first if there is no valid value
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
