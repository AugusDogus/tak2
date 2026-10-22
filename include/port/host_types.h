// port/host_types.h - HOST implementation of the portable type layer (see port/types.h). Requires C++17. Not used by the matching build.
#ifndef PORT_HOST_TYPES_H
#define PORT_HOST_TYPES_H
#include "port/host_abi.h"
#include <new>
#include <string.h>
#include <tuple>
#include <type_traits>
#include <utility>

namespace port {
static inline uint16_t bs(uint16_t v) { return __builtin_bswap16(v); }
static inline uint32_t bs(uint32_t v) { return __builtin_bswap32(v); }
static inline uint64_t bs(uint64_t v) { return __builtin_bswap64(v); }
template <class T> static inline T swap_scalar(T v) {   // byte-swap any arithmetic type (floats through their bit pattern)
    if constexpr (sizeof(T) == 1) return v;
    else {
        typename std::conditional<sizeof(T) == 2, uint16_t, typename std::conditional<sizeof(T) == 4, uint32_t, uint64_t>::type>::type u;
        memcpy(&u, &v, sizeof(T)); u = bs(u); memcpy(&v, &u, sizeof(T)); return v;
    }
}
static inline uint32_t to_guest_addr(const void* p) { return p ? (uint32_t)((const uint8_t*)p - gm_mem) + 0x80000000u : 0u; }
static inline void* from_guest_addr(uint32_t a) { return a ? (void*)(gm_mem + (int64_t)(int32_t)(a - 0x80000000u)) : nullptr; }
}  // namespace port

// ---- big-endian scalar stored in guest memory: same size and alignment as T, value kept byte-swapped ----------------------------------------
template <class T> struct Be {
    static_assert(std::is_arithmetic<T>::value, "Be<T> holds scalars; use GPtr<T> for pointers");
    T raw;   // byte-swapped
    Be() = default;
    Be(T v) : raw(port::swap_scalar(v)) {}
    operator T() const { return port::swap_scalar(raw); }
    // `(char*)lbl_X` where the global is an int holding a guest address: the host view of that address
    template <class U, class V = T, class = typename std::enable_if<std::is_integral<V>::value && sizeof(V) == 4>::type> explicit operator U*() const { return (U*)port::from_guest_addr((uint32_t)port::swap_scalar(raw)); }
    Be& operator=(T v) { raw = port::swap_scalar(v); return *this; }
    // volatile cells (`F(volatile F32, p, off)`: the decomp forces a dead load/store): the same conversions on a volatile object
    operator T() const volatile { T r = raw; return port::swap_scalar(r); }
    volatile Be& operator=(T v) volatile { raw = port::swap_scalar(v); return *this; }
    volatile Be& operator=(const Be& o) volatile { raw = o.raw; return *this; }
    Be(const Be&) = default; Be& operator=(const Be&) = default;   // (the volatile copy-assignment above would otherwise suppress these)
    template <class U> Be& operator+=(U v) { return *this = (T)((T)*this + v); }
    template <class U> Be& operator-=(U v) { return *this = (T)((T)*this - v); }
    template <class U> Be& operator*=(U v) { return *this = (T)((T)*this * v); }
    template <class U> Be& operator/=(U v) { return *this = (T)((T)*this / v); }
    template <class U> Be& operator%=(U v) { return *this = (T)((T)*this % v); }
    template <class U> Be& operator&=(U v) { return *this = (T)((T)*this & v); }
    template <class U> Be& operator|=(U v) { return *this = (T)((T)*this | v); }
    template <class U> Be& operator^=(U v) { return *this = (T)((T)*this ^ v); }
    template <class U> Be& operator<<=(U v) { return *this = (T)((T)*this << v); }
    template <class U> Be& operator>>=(U v) { return *this = (T)((T)*this >> v); }
    Be& operator++() { return *this = (T)((T)*this + 1); }
    Be& operator--() { return *this = (T)((T)*this - 1); }
    T operator++(int) { T o = *this; *this = (T)(o + 1); return o; }
    T operator--(int) { T o = *this; *this = (T)(o - 1); return o; }
};
// Mixed arithmetic: without these, `be_int + 1.0f` is ambiguous (two user-conversion paths).
#define PORT_BINOP(op)                                                                                                                               \
    template <class T, class U> inline auto operator op(const Be<T>& a, const U& b) -> typename std::enable_if<std::is_arithmetic<U>::value, decltype(T() op U())>::type { return (T)a op b; } \
    template <class T, class U> inline auto operator op(const U& a, const Be<T>& b) -> typename std::enable_if<std::is_arithmetic<U>::value, decltype(U() op T())>::type { return a op (T)b; } \
    template <class T, class U> inline auto operator op(const Be<T>& a, const Be<U>& b) -> decltype(T() op U()) { return (T)a op (U)b; }
PORT_BINOP(+) PORT_BINOP(-) PORT_BINOP(*) PORT_BINOP(/) PORT_BINOP(%) PORT_BINOP(&) PORT_BINOP(|) PORT_BINOP(^) PORT_BINOP(<<) PORT_BINOP(>>)
PORT_BINOP(<) PORT_BINOP(>) PORT_BINOP(<=) PORT_BINOP(>=) PORT_BINOP(==) PORT_BINOP(!=)
#undef PORT_BINOP

typedef int8_t S8;      // one byte: no byte order (a plain byte keeps `unsigned char*` and U8* interchangeable; was Be<int8_t>)
typedef uint8_t U8;
typedef Be<int16_t> S16;
typedef Be<uint16_t> U16;
typedef Be<int32_t> S32;
typedef Be<uint32_t> U32;
typedef Be<float> F32;
typedef Be<double> F64;

// ---- a 32-bit guest pointer stored in guest memory, with natural -> * [] and implicit conversion to a host pointer ---------------------------------
template <class T> struct GPtr {
    uint32_t raw;   // big-endian guest address
    typedef typename std::remove_const<T>::type MT;
    GPtr() = default;
    GPtr(T* p) : raw(port::bs(port::to_guest_addr(p))) {}
    GPtr(decltype(nullptr)) : raw(0) {}
    template <class I, class = typename std::enable_if<std::is_integral<I>::value>::type> GPtr(I) : raw(0) {}   // the literal 0 (`c ? p : 0`)
    T* get() const { return (T*)port::from_guest_addr(port::bs(raw)); }
    operator T*() const { return get(); }
    template <class U, class = typename std::enable_if<!std::is_same<typename std::remove_const<U>::type, MT>::value>::type> explicit operator U*() const { return (U*)get(); }   // (Globals*)lbl_X
    explicit operator uint32_t() const { return port::bs(raw); }   // (unsigned)ptr = the guest address
    explicit operator int32_t() const { return (int32_t)port::bs(raw); }
    T* operator->() const { return get(); }
    typename std::add_lvalue_reference<T>::type operator*() const { return *get(); }
    template <class I> typename std::add_lvalue_reference<T>::type operator[](I i) const { return get()[i]; }
    GPtr& operator=(T* p) { raw = port::bs(port::to_guest_addr(p)); return *this; }
    GPtr& operator+=(ptrdiff_t n) { return *this = get() + n; }
    GPtr& operator-=(ptrdiff_t n) { return *this = get() - n; }
    GPtr& operator++() { return *this += 1; }
    GPtr& operator--() { return *this -= 1; }
    T* operator++(int) { T* o = get(); *this += 1; return o; }
    T* operator--(int) { T* o = get(); *this -= 1; return o; }
};
#define GP(T) GPtr<T>

// ---- function pointers stored in guest memory ------------------------------------------------------------------------------------------------
// A GFnPtr is a guest ADDRESS. Calling it runs the guest code (interpreted, an HLE stub, or another host override) through gm_call.
// Assigning a HOST function to it registers a trampoline (port/host_abi.h) so guest code can call the host function.
namespace port {
template <class T> inline void pack1(uint32_t* ii, double* ff, int& ni, int& nf, T v) {
    if constexpr (std::is_floating_point<T>::value) ff[nf++] = (double)v;
    else if constexpr (std::is_pointer<T>::value) ii[ni++] = to_guest_addr((const void*)v);
    else ii[ni++] = (uint32_t)(int64_t)v;   // sign-extends signed narrow types, as PowerPC does
}
template <class R> inline R unpack(const GmRet& r) {
    if constexpr (std::is_void<R>::value) return;
    else if constexpr (std::is_floating_point<R>::value) return (R)r.f1;
    else if constexpr (std::is_pointer<R>::value) return (R)from_guest_addr(r.r3);
    else return (R)r.r3;
}
template <class T> struct ArgReader;   // reads one argument of type T from the guest registers
}
template <class Sig> struct GFnPtr;
template <class R, class... A> struct GFnPtr<R(A...)> {
    uint32_t raw;   // big-endian guest address
    GFnPtr() = default;
    GFnPtr(decltype(nullptr)) : raw(0) {}
    GFnPtr(R (*host)(A...));      // registers a trampoline (defined below)
    uint32_t addr() const { return port::bs(raw); }
    explicit operator bool() const { return raw != 0; }
    const GFnPtr& operator*() const { return *this; }   // `(*fp)(args)`: C call syntax through a guest function pointer
    bool operator==(const GFnPtr& o) const { return raw == o.raw; }   // callback identity = the guest code address
    bool operator!=(const GFnPtr& o) const { return raw != o.raw; }
    R operator()(A... a) const {
        uint32_t ii[8]; double ff[8]; int ni = 0, nf = 0;
        (port::pack1(ii, ff, ni, nf, a), ...);
        return port::unpack<R>(gm_call(addr(), ii, ni, ff, nf));
    }
};
namespace port {
template <class T> struct ArgReader {
    static T get(const uint32_t* ii, const double* ff, int& ni, int& nf) {
        if constexpr (std::is_floating_point<T>::value) return (T)ff[nf++];
        else if constexpr (std::is_pointer<T>::value) return (T)from_guest_addr(ii[ni++]);
        else return (T)ii[ni++];
    }
};
template <class R, class... A> struct Tramp {
    static GmRet thunk(void* ctx, const uint32_t* ii, const double* ff) {
        R (*f)(A...) = (R (*)(A...))ctx; int ni = 0, nf = 0;
        // braced-init-list evaluates left to right
        std::tuple<A...> args{ArgReader<A>::get(ii, ff, ni, nf)...};
        GmRet out{0, 0.0};
        if constexpr (std::is_void<R>::value) std::apply(f, args);
        else {
            R r = std::apply(f, args);
            if constexpr (std::is_floating_point<R>::value) out.f1 = (double)r;
            else if constexpr (std::is_pointer<R>::value) out.r3 = to_guest_addr((const void*)r);
            else out.r3 = (uint32_t)(int64_t)r;
        }
        return out;
    }
};
}
template <class R, class... A> GFnPtr<R(A...)>::GFnPtr(R (*host)(A...)) {
    raw = host ? port::bs(gm_tramp_register(&port::Tramp<R, A...>::thunk, (void*)host)) : 0;
}
#define GFN(R, name, args) GFnPtr<R args> name

// ---- field accessors by byte offset (same macro names as the matching build) --------------------------------------------------------------------
namespace port {
template <class T, bool Scalar = std::is_arithmetic<T>::value> struct TyS { typedef Be<T> type; };   // plain scalar -> big-endian cell
template <class T> struct TyS<T, false> { typedef T type; };                                          // already a portable type (S32, F32, GPtr, a struct of those)
template <class T> struct Ty { typedef typename TyS<T>::type type; };
template <class T> struct Ty<T*> { typedef GPtr<T> type; };
}
#undef PORT_F
#define PORT_F(T, p, off) (*(typename port::Ty<T>::type*)((char*)(void*)(p) + (off)))
#define PORT_FNAT(R, args, p, off) (*(GFnPtr<R args>*)((char*)(void*)(p) + (off)))
// guest allocator (see gm.h gm_op_new): scalar element types only
#define PORT_NEW(T) ((T*)port_alloc(sizeof(T), 0))
#define PORT_NEW_ARR(T, n) ((T*)port_alloc((n) * sizeof(T), 1))
#define PORT_DELETE(p) port_free((p), 0)
extern "C" void* port_temp(size_t n);              // short-lived scratch object in guest memory (ring buffer; do not keep past the enclosing call)
static inline uint32_t port_addr(const void* p) { return port::to_guest_addr(p); }
template <class T> static inline uint32_t port_addr(const GPtr<T>& p) { return port::to_guest_addr(p.get()); }
#undef PORT_ADDR
#define PORT_ADDR(p) port_addr(p)
#undef PORT_PTR
#define PORT_PTR(T, v) ((T*)port::from_guest_addr((uint32_t)(v)))
#undef PORT_OPAQUE
#define PORT_OPAQUE(x) (x)
// temporaries passed by address: constructed with placement new in guest scratch memory
#undef PORT_TEMP
#undef PORT_TEMP0
#define PORT_TEMP(T, name) T& name = *new (port_temp(sizeof(T))) T
#define PORT_TEMP0(T, name) T& name = *new (port_temp(sizeof(T))) T()
extern "C" void* port_alloc(size_t n, int array);   // runtime: guest operator new / new[]
extern "C" void port_free(void* p, int array);
#endif
