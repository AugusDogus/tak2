// Names for the types of members, globals and arrays. They are plain typedefs and macros: the generated code is what it would be without them.
// They say what lies in the console's memory; locals, parameters and return values use plain C++ types.
#ifndef PORT_TYPES_H
#define PORT_TYPES_H

// g++ 2.95 has no alias templates and no <stdint.h>: macros and plain typedefs only.
typedef signed char S8;
typedef unsigned char U8;
typedef short S16;
typedef unsigned short U16;
typedef int S32;
typedef unsigned int U32;
typedef float F32;
typedef double F64;
#define GP(T) T*                         // a pointer in memory
#define PORT_F(T, p, off) (*(T*)((char*)(void*)(p) + (off)))   // typed view of the field at byte offset `off` of the object at p (T: a scalar or a pointer type)
// a function pointer stored at byte offset `off` of the object at p, callable: PORT_FNAT(void, (void*, int), vt, 0xc)(obj, 2)
#define PORT_FNAT(R, args, p, off) ((R (*) args)(*(void**)((char*)(void*)(p) + (off))))
// allocation with the game's allocator; scalar element types only
#define PORT_NEW(T) ((T*)operator new(sizeof(T)))
#define PORT_NEW_ARR(T, n) ((T*)operator new[]((n) * sizeof(T)))
#define PORT_DELETE(p) operator delete(p)
#define PORT_ADDR(p) (p)                         // the address in pointer p, as an integer: (int)PORT_ADDR(p)
#define PORT_PTR(T, v) ((T*)(v))               // an integer holding an address, as a pointer: (Zone*)PORT_PTR(char, fn_802AB650(a, b))
// an optimisation barrier on a float (keeps g++ from fusing or reordering around it)
static inline float port_opaque(float x) { __asm__("" : "+f"(x)); return x; }
#define PORT_OPAQUE(x) port_opaque(x)
// a temporary that is passed by address to a callee: PORT_TEMP(Vec3f, d)(-x, -y, -z);  PORT_TEMP0(Vec3f, d);
#define PORT_TEMP(T, name) T name
#define PORT_TEMP0(T, name) T name
#define GFN(R, name, args) R (*name) args   // a function pointer in memory: GFN(void, cb, (int, char*)) cb;

#endif
