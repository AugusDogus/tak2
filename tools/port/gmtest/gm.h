// gm.h - guest-memory shim (proof of concept for the port's memory model).
//
// The guest address space (GameCube MEM1, big-endian, 32-bit addresses) is mapped at the SAME virtual
// addresses in the host process (mmap MAP_FIXED at 0x80000000, executable linked with a small
// __PAGEZERO), so a guest address IS a valid host pointer and decompiled code that passes `char*`
// around keeps working. What the host cannot give for free is:
//   - big-endian scalars          -> Ref<T> / Be* wrappers byte-swap on every load and store
//   - 4-byte pointers in objects  -> Ref<T*> / gptr<T> store u32, convert on access
//   - host vtables                -> gvcall() walks the GUEST vtable (GCC 2.95 layout: header 8 bytes,
//                                    entry = s16 delta + u32 pfn) and dispatches by guest function address
//   - globals at fixed addresses  -> generated macros (lbl_XXXXXXXX -> typed view of guest memory)
#pragma once
#include <stdint.h>
#include <string.h>
#include <stddef.h>
#include <cstddef>
#include <type_traits>
#ifndef TAK2_HOST
#define TAK2_HOST 1
#endif
#include "port/types.h"

typedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32; typedef uint64_t u64; typedef int16_t s16; typedef int32_t s32;

static inline u16 bs16(u16 v) { return __builtin_bswap16(v); }
static inline u32 bs32(u32 v) { return __builtin_bswap32(v); }

#define GM_BASE_ADDR 0x80000000u
// the offset is SIGNED: the 12 MB VM heap (0x7E000000..) sits below MEM1 in the contiguous reservation
#define GM(a) ((u8*)gm_mem + (int32_t)((u32)(a) - GM_BASE_ADDR))
static inline u32 to_guest(const void* p) { return p ? (u32)((const u8*)p - gm_mem) + GM_BASE_ADDR : 0; }
static inline void* from_guest(u32 a) { return a ? (void*)GM(a) : nullptr; }

// ---- scalar load/store with byte swap -------------------------------------------------------
template <class T, bool IsPtr = std::is_pointer<T>::value> struct Codec;
template <class T> struct Codec<T, false> {
    static T load(const u8* p) {
        T v; memcpy(&v, p, sizeof(T));
        if (sizeof(T) == 2) { u16 x; memcpy(&x, &v, 2); x = bs16(x); memcpy(&v, &x, 2); }
        else if (sizeof(T) == 4) { u32 x; memcpy(&x, &v, 4); x = bs32(x); memcpy(&v, &x, 4); }
        else if (sizeof(T) == 8) { u64 x; memcpy(&x, &v, 8); x = __builtin_bswap64(x); memcpy(&v, &x, 8); }
        return v;
    }
    static void store(u8* p, T v) {
        if (sizeof(T) == 2) { u16 x; memcpy(&x, &v, 2); x = bs16(x); memcpy(p, &x, 2); }
        else if (sizeof(T) == 4) { u32 x; memcpy(&x, &v, 4); x = bs32(x); memcpy(p, &x, 4); }
        else if (sizeof(T) == 8) { u64 x; memcpy(&x, &v, 8); x = __builtin_bswap64(x); memcpy(p, &x, 8); }
        else memcpy(p, &v, sizeof(T));
    }
};
template <class T> struct Codec<T, true> {   // guest pointers are 32 bits
    static T load(const u8* p) { u32 x; memcpy(&x, p, 4); return (T)from_guest(bs32(x)); }
    static void store(u8* p, T v) { u32 x = bs32(to_guest((const void*)v)); memcpy(p, &x, 4); }
};

// ---- Ref<T>: proxy for one guest scalar -------------------------------------------------------
template <class T> struct Ref {
    u8* p;
    explicit Ref(void* a) : p((u8*)a) {}
    operator T() const { return Codec<T>::load(p); }
    Ref& operator=(T v) { Codec<T>::store(p, v); return *this; }
    Ref& operator=(const Ref& o) { Codec<T>::store(p, (T)o); return *this; }
    template <class U> Ref& operator+=(U v) { Codec<T>::store(p, (T)(Codec<T>::load(p) + v)); return *this; }
    template <class U> Ref& operator-=(U v) { Codec<T>::store(p, (T)(Codec<T>::load(p) - v)); return *this; }
    template <class U> Ref& operator*=(U v) { Codec<T>::store(p, (T)(Codec<T>::load(p) * v)); return *this; }
    template <class U> Ref& operator&=(U v) { Codec<T>::store(p, (T)(Codec<T>::load(p) & v)); return *this; }
    template <class U> Ref& operator^=(U v) { Codec<T>::store(p, (T)(Codec<T>::load(p) ^ v)); return *this; }
    template <class U> Ref& operator/=(U v) { Codec<T>::store(p, (T)(Codec<T>::load(p) / v)); return *this; }
    template <class U> Ref& operator<<=(U v) { Codec<T>::store(p, (T)(Codec<T>::load(p) << v)); return *this; }
    template <class U> Ref& operator>>=(U v) { Codec<T>::store(p, (T)(Codec<T>::load(p) >> v)); return *this; }
    // ++/-- step by one element for pointer cells (pointer arithmetic), by 1 otherwise
    Ref& operator++() { Codec<T>::store(p, (T)(Codec<T>::load(p) + 1)); return *this; }
    Ref& operator--() { Codec<T>::store(p, (T)(Codec<T>::load(p) - 1)); return *this; }
    T operator++(int) { T o = Codec<T>::load(p); Codec<T>::store(p, (T)(o + 1)); return o; }
    T operator--(int) { T o = Codec<T>::load(p); Codec<T>::store(p, (T)(o - 1)); return o; }
    template <class U> Ref& operator|=(U v) { Codec<T>::store(p, (T)(Codec<T>::load(p) | v)); return *this; }
    typename std::remove_pointer<T>::type* operator->() const { return (typename std::remove_pointer<T>::type*)Codec<T>::load(p); }
    T get() const { return Codec<T>::load(p); }
    T* operator&() const { return (T*)p; }   // `&lbl_X` of a guest scalar handed to a callee: the host view of the guest cell (callees take guest addresses via gm_arg)
    // `(Screen*)F(char*, p, 8)`: a pointer field cast to another pointer type
    template <class U, class V = T, class = typename std::enable_if<std::is_pointer<V>::value>::type> explicit operator U*() const { return (U*)Codec<T>::load(p); }
    // `(char*)tbl[i]` where the table holds guest addresses as ints: yields the host view of that guest address
    template <class U, class V = T, class = typename std::enable_if<std::is_integral<V>::value && sizeof(V) == 4>::type, class = void> explicit operator U*() const { return (U*)from_guest((u32)Codec<T>::load(p)); }
    // C-style casts of a pointer field to an integer yield the GUEST address: (unsigned)F(char*, p, 8)
    template <class U = T, class = typename std::enable_if<std::is_pointer<U>::value>::type> explicit operator u32() const { return to_guest((const void*)Codec<T>::load(p)); }
    template <class U = T, class = typename std::enable_if<std::is_pointer<U>::value>::type> explicit operator s32() const { return (s32)to_guest((const void*)Codec<T>::load(p)); }
};

// The decompiled sources use F(T, p, off) everywhere; with the shim it is a typed, byte-swapping view.
// struct views (Vec3f, Mtx33, ... whose members are F32/S32/GP wrappers and therefore already big-endian) are plain lvalue references into guest memory; scalars and pointers get the swapping proxy
// `F(volatile int, p, off)` (the matching source's forced loads): guest RAM has no side effects on a read, so the view drops volatile
template <class T> inline std::conditional_t<std::is_class<T>::value, T&, Ref<std::remove_volatile_t<T>>> gm_view(void* a) {
    if constexpr (std::is_class<T>::value) return *(T*)a; else return Ref<std::remove_volatile_t<T>>(a);
}
#define F(T, p, off) (gm_view<T>((u8*)(void*)(p) + (off)))

// Array of scalars in guest memory (extern const float lbl_X[]; extern int lbl_Y[];)
// ---- bit-fields in guest memory -------------------------------------------------------------------------------------------
// The console (GCC, big-endian) allocates bit-fields from the MOST significant bit of a big-endian 32-bit unit; clang on the host from the least
// significant bit of a host-order unit. xform replaces each run of 32-bit bit-fields with an anonymous union of these proxies over one Be<u32> word
// (`union { U32 bfw_0; BeBits<u32, 0, 20> hi; BeBits<u32, 20, 1> paused; BeBits<u32, 21, 11> lo; };`): OFF is the bit offset from the MSB.
template <class T, int OFF, int W> struct BeBits {
    Be<u32> w;
    static constexpr int SH = 32 - OFF - W;
    static constexpr u32 M = W >= 32 ? 0xffffffffu : ((1u << W) - 1u);
    T get() const { u32 v = ((u32)w >> SH) & M; if (std::is_signed<T>::value && W < 32 && (v >> (W - 1)) & 1) v |= ~M; return (T)v; }
    operator T() const { return get(); }
    BeBits& operator=(T v) { w = (u32)(((u32)w & ~(M << SH)) | (((u32)v & M) << SH)); return *this; }
    BeBits& operator=(const BeBits& o) { return *this = o.get(); }
    template <class U> BeBits& operator|=(U v) { return *this = (T)(get() | v); }
    template <class U> BeBits& operator&=(U v) { return *this = (T)(get() & v); }
    template <class U> BeBits& operator^=(U v) { return *this = (T)(get() ^ v); }
    template <class U> BeBits& operator+=(U v) { return *this = (T)(get() + v); }
    template <class U> BeBits& operator-=(U v) { return *this = (T)(get() - v); }
    BeBits& operator++() { return *this = (T)(get() + 1); }
    BeBits& operator--() { return *this = (T)(get() - 1); }
    T operator++(int) { T o = get(); *this = (T)(o + 1); return o; }
    T operator--(int) { T o = get(); *this = (T)(o - 1); return o; }
};

template <class T> struct BeArr {
    u8* base;
    explicit BeArr(u32 a) : base(GM(a)) {}
    Ref<T> operator[](int i) const { return Ref<T>(base + (size_t)i * sizeof(T)); }
    operator T*() const { return (T*)base; }   // only valid for byte-sized T or when passed as an opaque address
};

// ---- big-endian member types for typed structs: include/port/host_types.h (Be<T>, GPtr<T>, GFnPtr<Sig>; the names S32, F32, GP(T)... come from port/types.h) --
typedef Be<s32> be32; typedef Be<u32> beu32; typedef Be<float> befloat; typedef Be<s16> be16;   // legacy names used by hand-written overrides
template <class T> using gptr = GPtr<T>;

// Note: a host pointer that is not inside guest memory (a local struct, a string literal) cannot be stored into
// guest memory: to_guest() would produce a nonsense address. The decompiled code must not do that.

// ---- calls out of the translation unit -------------------------------------------------------------
// GmRet / gm_call / gm_mem come from port/host_abi.h (included by port/types.h)
extern "C" int g_gm_want_ret;   // set by typed calls that use the result: a void native override reached from them is reported (TAK2_VOIDRET)

// Virtual call through the guest vtable. obj+vptr_off holds the guest vptr; entry = vptr + 8 + 8*slot:
// s16 delta (added to `this`), u32 function address.
template <class R> struct GmConv {
    static R from(const GmRet& r) {
        if constexpr (std::is_pointer<R>::value) return (R)from_guest(r.r3);
        else if constexpr (std::is_same<R, float>::value) return (float)r.f1;
        else return (R)r.r3;
    }
};
template <> struct GmConv<void> { static void from(const GmRet&) {} };

static inline u32 gm_arg(void* p) { return to_guest(p); }
static inline u32 gm_arg(const void* p) { return to_guest(p); }
template <class T, class = typename std::enable_if<std::is_integral<T>::value || std::is_enum<T>::value>::type> static inline u32 gm_arg(T v) { return (u32)(int64_t)v; }   // narrow signed types sign-extend, as the PowerPC does
template <class T> static inline u32 gm_arg(Be<T> v) { return gm_arg((T)v); }
template <class T> static inline u32 gm_arg(GPtr<T> v) { return (u32)v; }
// a game function used as a value: its guest address (xform rewrites `fn_X` not followed by a call)
template <u32 Addr> struct GmFnVal {
    template <class P, class = typename std::enable_if<std::is_function<P>::value>::type> operator P*() const { return (P*)GM(Addr); }
    operator void*() const { return GM(Addr); }
    template <class R, class... A> operator GFnPtr<R(A...)>() const { GFnPtr<R(A...)> p; p.raw = port::bs((uint32_t)Addr); return p; }   // stored as a guest callback cell
};
template <u32 Addr> static inline GmFnVal<Addr> gm_fnval() { return {}; }
template <u32 Addr> static inline u32 gm_arg(GmFnVal<Addr>) { return Addr; }

static inline void gm_vslot(void* obj, int vptr_off, int slot, u32* pfn, void** self) {
    u32 vt = Codec<u32>::load((u8*)obj + vptr_off);   // guest address of the vtable
    u8* e = GM(vt) + 8 + 8 * slot;
    s16 delta = Codec<s16>::load(e);
    *pfn = Codec<u32>::load(e + 4);
    *self = (u8*)obj + delta;
}
extern "C" uint32_t gm_stack_save(void); extern "C" void gm_stack_restore(uint32_t); extern "C" void* gm_stack_alloc(size_t n);   // (GmStackScope below)
static inline uint32_t gm_stack_save_() { return gm_stack_save(); } static inline void gm_stack_restore_(uint32_t v) { gm_stack_restore(v); }
template <class R, class... A> static inline u32 gm_arg(R (*f)(A...));   // (defined below: function pointers handed to guest code)
template <class T, class = void> struct HasGmArg : std::false_type {};
template <class T> struct HasGmArg<T, std::void_t<decltype(gm_arg(std::declval<T>()))>> : std::true_type {};
template <class T> static inline void gv_arg(u32* ii, int& ni, double* ff, int& nf, T v) {
    if constexpr (std::is_floating_point<T>::value) ff[nf++] = (double)v;
    else if constexpr (HasGmArg<T>::value) ii[ni++] = gm_arg(v);
    else {   // a struct passed by value: the guest ABI passes the address of a copy; the copy lives on the guest stack for the duration of the call (the caller holds a GmStackScope)
        static_assert(std::is_class<T>::value, "argument type the guest call cannot take");
        void* t = gm_stack_alloc(sizeof(T)); memcpy(t, &v, sizeof(T)); ii[ni++] = gm_arg(t);
    }
}
template <class R, class... A> R gvcall(void* obj, int vptr_off, int slot, A... args) {
    u32 pfn; void* self; gm_vslot(obj, vptr_off, slot, &pfn, &self);
    struct Sc { uint32_t sp; } sc{gm_stack_save_()}; struct ScR { Sc& s; ~ScR() { gm_stack_restore_(s.sp); } } scr{sc};
    u32 ii[16]; double ff[8]; int ni = 0, nf = 0; ii[ni++] = gm_arg(self);
    (gv_arg(ii, ni, ff, nf, args), ...);   // left to right
    if (!std::is_void<R>::value) g_gm_want_ret = 1; return GmConv<R>::from(gm_call(pfn, ii, ni, ff, nf));
}
// Call through a GCC 2.95 pointer-to-member function stored in GUEST memory (8 bytes: s16 delta, s16 index, then u32 pfn when index < 0
// or an s16 vtable offset when index >= 0: entry = vtable + 8*index, its delta in the high half of the word at entry-8, pfn at entry-4;
// the sequence of fn_8000FD60). xform.py rewrites `(obj->*pmf)(args)` to gm_pmf_call<R>(obj, &pmf, args).
struct alignas(4) GmPmf { u8 b[8];   // null test as g++ 2.95 does it: the s16 index at +2 is 0 for a null member pointer
    explicit operator bool() const { return (b[2] | b[3]) != 0; } bool operator!() const { return !(bool)*this; } };   // a g++ 2.95 member pointer as it lies in guest memory (xform: PMF typedefs become this)
template <class R, class... A> R gm_pmf_call(void* obj, const void* pmf, A... args) {
    const u8* m = (const u8*)pmf; u8* o = (u8*)obj;
    s32 adj = Codec<s16>::load(m); s16 index = Codec<s16>::load(m + 2); u32 pfn;
    if (index >= 0) {
        u32 vt = Codec<u32>::load(o + Codec<s16>::load(m + 4));
        const u8* e = GM(vt) + 8 * index;
        adj += Codec<s16>::load(e - 8); pfn = Codec<u32>::load(e - 4);
    } else pfn = Codec<u32>::load(m + 4);
    struct Sc { uint32_t sp; } sc{gm_stack_save_()}; struct ScR { Sc& s; ~ScR() { gm_stack_restore_(s.sp); } } scr{sc};
    u32 ii[16]; double ff[8]; int ni = 0, nf = 0; ii[ni++] = gm_arg((void*)(o + adj));
    (gv_arg(ii, ni, ff, nf, args), ...);
    if (!std::is_void<R>::value) g_gm_want_ret = 1; return GmConv<R>::from(gm_call(pfn, ii, ni, ff, nf));
}

// ---- variadic guest callees (sprintf & co.): the host stub receives C varargs, the format string (the last fixed pointer argument, a guest string) says which are integers/pointers and which are doubles ----
#include <cstdarg>
static inline void gm_va_collect(u32* ii, int& ni, double* ff, int& nf, u32 fmt_addr, va_list ap) {
    const char* f = (const char*)GM(fmt_addr);
    for (; *f; f++) {
        if (*f != '%') continue;
        f++; if (*f == '%') continue;
        while (*f && strchr("-+ #0", *f)) f++;
        if (*f == '*') { if (ni < 16) ii[ni++] = (u32)va_arg(ap, int); f++; } else while (*f >= '0' && *f <= '9') f++;
        if (*f == '.') { f++; if (*f == '*') { if (ni < 16) ii[ni++] = (u32)va_arg(ap, int); f++; } else while (*f >= '0' && *f <= '9') f++; }
        while (*f == 'l' || *f == 'h' || *f == 'L' || *f == 'z' || *f == 't' || *f == 'j') f++;
        char c = *f; if (!c) break;
        if (c == 'f' || c == 'F' || c == 'e' || c == 'E' || c == 'g' || c == 'G' || c == 'a' || c == 'A') { if (nf < 8) ff[nf++] = va_arg(ap, double); }
        else if (c == 's' || c == 'p' || c == 'n') { void* p = va_arg(ap, void*); if (ni < 16) ii[ni++] = gm_arg(p); }
        else { if (ni < 16) ii[ni++] = (u32)va_arg(ap, int); }
    }
}

// ---- locals whose address goes to a guest callee live on the GUEST stack (tools/port/gmtest/stack_locals.py) -----------------------------------------
extern "C" uint32_t gm_stack_save(void);
extern "C" void gm_stack_restore(uint32_t);
extern "C" void* gm_stack_alloc(size_t n);
struct GmStackScope {
    uint32_t saved; GmStackScope() : saved(gm_stack_save()) {} ~GmStackScope() { gm_stack_restore(saved); }
    static void* alloc(size_t n) { return gm_stack_alloc(n); }
};

// Virtual call whose result is returned BY VALUE (Vec3f & co.): the guest passes the result slot in r3 and `this` in r4; the slot lives on the guest stack.
template <class R, class... A> R gvcall_sret(void* obj, int vptr_off, int slot, A... args) {
    u32 pfn; void* self; gm_vslot(obj, vptr_off, slot, &pfn, &self);
    GmStackScope sc; void* tmp = GmStackScope::alloc(sizeof(R));
    u32 ii[16]; double ff[8]; int ni = 0, nf = 0; ii[ni++] = gm_arg(tmp); ii[ni++] = gm_arg(self);
    (gv_arg(ii, ni, ff, nf, args), ...);
    gm_call(pfn, ii, ni, ff, nf);
    R r; memcpy(&r, tmp, sizeof(R)); return r;
}
// Structs returned BY VALUE through the guest ABI (hidden result pointer in r3, `this`/arguments shifted): the bridge code only needs the size,
// so stubs and invokers use an opaque aggregate of the same size (the portable structs hold Be<> members, integer class on every host ABI).
template <int N> struct GmOpq { uint32_t w[N / 4]; };
// all-float structs (Vec3f & co.: Be<float> holds a float) are homogeneous float aggregates on arm64/x86-64 (returned in s0..s3 / xmm0-1, not x0/x1):
// the bridge type must have the same class, or the caller reads the wrong registers (2026-10-06: every Vec3f-returning override failed)
template <int N> struct GmOpqF { float w[N / 4]; };
// ---- host code must never hand HOST memory to guest code -----------------------------------------------------------------------------------
// The game's allocator lives in the guest (operator new = fn_801BB8D8, new[] = fn_801BB95C, delete = fn_801BB9E0, delete[] = fn_801BBA44). xform.py rewrites
// `operator new(...)` etc. to these; the host C++ heap is never used for game objects.
static inline void* gm_op_new(size_t n) { return port_alloc(n, 0); }
static inline void* gm_op_new_arr(size_t n) { return port_alloc(n, 1); }
static inline void gm_op_delete(void* p) { port_free(p, 0); }
static inline void gm_op_delete_arr(void* p) { port_free(p, 1); }

// ---- new / delete expressions of the decompiled sources (xform.py rewrites them): the object lives in the game's heap, constructed/destroyed by host code ----
#include <new>
template <class Q> static inline void gm_destroy(Q* q) { q->~Q(); }
template <class T, class... A> T* gm_new_obj(A&&... a) { void* m = gm_op_new(sizeof(T)); return new (m) T(std::forward<A>(a)...); }
// g++ 2.95 `new T[n]` for a T WITH a destructor allocates an 8-byte cookie in front of the array (n at block+0, the array at block+8) and delete[]
// reads it back (fn_802C497C: `slwi r3, n, 3; addi r3, r3, 8; bl new[]; addi r3, r3, 8; stw n, -8(r3)`; FIXER 2026-10-07). Guest code may free such
// an array with delete[], so the host keeps the same layout.
template <class T, class = void> struct HasVDtor;
template <class T> constexpr bool gm_arr_cookie() { return !std::is_trivially_destructible<T>::value || HasVDtor<T>::value; }
template <class T> T* gm_new_arr(size_t n) {
    T* p;
    if constexpr (gm_arr_cookie<T>()) { u8* b = (u8*)gm_op_new_arr(sizeof(T) * n + 8); if (!b) return nullptr; Codec<u32>::store(b, (u32)n); Codec<u32>::store(b + 4, 0); p = (T*)(b + 8); }
    else p = (T*)gm_op_new_arr(sizeof(T) * n);
    if constexpr (!std::is_trivially_default_constructible<T>::value) for (size_t i = 0; i < n; i++) new (p + i) T();
    return p;
}
template <class T, class> struct HasVDtor : std::false_type {};
template <class T> struct HasVDtor<T, std::void_t<decltype(T::gm_virtual_dtor)>> : std::true_type {};
template <class P> void gm_delete_obj(P&& p) {
    auto* q = (decltype(&*p))p; if (!q) return;
    using Q = std::remove_reference_t<decltype(*q)>;
    if constexpr (HasVDtor<Q>::value) gm_destroy(q);   // a twin with a virtual destructor: the guest destructor runs with in-charge 3 and frees the object itself, exactly like `delete p` in the original
    else { if constexpr (!std::is_trivially_destructible<Q>::value) gm_destroy(q); gm_op_delete((void*)q); }
}
template <class P> void gm_delete_arr(P&& p) {
    auto* q = (decltype(&*p))p; if (!q) return;
    using Q = std::remove_cv_t<std::remove_reference_t<decltype(*q)>>;
    if constexpr (gm_arr_cookie<Q>()) {
        static_assert(!HasVDtor<Q>::value, "delete[] of an array of virtual-destructor twins is not bridged");
        u8* b = (u8*)q - 8; u32 n = Codec<u32>::load(b);
        for (u32 i = n; i-- > 0; ) q[i].~Q();   // reverse order, like __builtin_vec_delete
        gm_op_delete_arr((void*)b);
    } else gm_op_delete_arr((void*)q);
}
// String literals are copied into a small ring of guest scratch memory (runtime/src/gm_glue.cpp) so callees can read them.
extern "C" void* gm_scratch(size_t n);
// The ORIGINAL address of an identical literal in the game's .rodata is used when there is one (the original passes that address; a callee may keep
// the pointer, which a ring slot would not survive); otherwise a scratch copy. (runtime/src/gm_glue.cpp gm_str_guest, 2026-10-11)
#ifndef GM_STR_GUEST_STRONG
extern "C" __attribute__((weak)) const char* gm_str_guest(const char* s) { size_t n = strlen(s) + 1; char* d = (char*)gm_scratch(n); memcpy(d, s, n); return d; }   // offline harnesses; the runtime defines the real one
#else
extern "C" const char* gm_str_guest(const char* s);
#endif
static inline const char* gm_str(const char* s) { return gm_str_guest(s); }

// `(unsigned T)x` with PowerPC semantics: GCC 2.95 converts a float through a signed fctiwz, so negative values wrap (arm64's fcvtzu clamps
// them to 0). Integer operands convert as usual. (tools/port/gmtest/autofix.py float_to_unsigned, 2026-10-11)
template <class T, class X> static inline T gm_ucast(const X& x) { auto v = +x; if constexpr (std::is_floating_point<decltype(v)>::value) return (T)(int)v; else return (T)v; }   // +x: views (Ref<float>, Be<float>) yield their value type

// Pointer-to-integer conversion for host code: the guest address (xform.py wraps the operand of every `(int)ptr` / `(unsigned)ptr` cast that clang flags).
template <class P> static inline u32 gm_addr(P* p) { return to_guest((const void*)p); }
template <class P> static inline u32 gm_addr(const GPtr<P>& p) { return to_guest((const void*)p.get()); }
template <class T> static inline T gm_addr(T v) { return v; }   // not a pointer: unchanged
// `(char*)x` where x may hold a GUEST address as an integer (xform wraps every scalar-pointer cast operand): from_guest() for
// integers and integer cells, pass-through for pointers
template <class T> static inline T* gm_fromguest(T* p) { return p; }
template <class T, class = typename std::enable_if<std::is_integral<T>::value || std::is_enum<T>::value>::type> static inline void* gm_fromguest(T v) { return from_guest((u32)v); }
template <class T> static inline void* gm_fromguest(const Be<T>& v) { return from_guest((u32)(T)v); }
template <class T> static inline typename std::enable_if<std::is_pointer<T>::value, T>::type gm_fromguest(const Ref<T>& r) { return r.get(); }
template <class T> static inline typename std::enable_if<!std::is_pointer<T>::value, void*>::type gm_fromguest(const Ref<T>& r) { return from_guest((u32)(T)r); }
template <class T> static inline T* gm_fromguest(const GPtr<T>& p) { return p.get(); }
template <class T> static inline T* gm_fromguest(const BeArr<T>& a) { return (T*)a.base; }
static inline void* gm_fromguest(std::nullptr_t) { return nullptr; }
template <u32 Addr> static inline void* gm_fromguest(GmFnVal<Addr>) { return GM(Addr); }
// Host function pointers handed to guest code become trampolines (port/host_abi.h).
template <class R, class... A> static inline u32 gm_arg(R (*f)(A...)) { u32 g = to_guest((const void*)f); if (g >= 0x7E000000u && g < 0x81800000u) return g; return GFnPtr<R(A...)>(f).addr(); }   // a pointer into guest memory (gm_fnval: a game function used as a value) is already a guest address
