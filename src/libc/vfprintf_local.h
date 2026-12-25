/* Adapted from emoose/re4, include/newlib_stdio.h (CC0), which restates newlib 1.8.2's stdio.h and sys/reent.h
 * (BSD-style licences), and from EGCS 1.1.2 ginclude/va-ppc.h (GPL-2.0-or-later): what vfprintf.c needs of them. */
#ifndef VFPRINTF_LOCAL_H
#define VFPRINTF_LOCAL_H

typedef unsigned int size_t;
#define NULL 0

/* va-ppc.h */
typedef struct __va_list_tag {
    char gpr;                /* index into the 8 general registers saved */
    char fpr;                /* index into the 8 floating point registers saved */
    char *overflow_arg_area; /* next argument on the stack */
    char *reg_save_area;     /* where r3:r10 and f1:f8 are saved */
} va_list[1];

typedef struct {
    long __gp_save[8];
    double __fp_save[8];
} __va_regsave_t;

#define __VA_FP_REGSAVE(AP, TYPE) \
    ((TYPE *)(void *)(&(((__va_regsave_t *)(AP)->reg_save_area)->__fp_save[(int)(AP)->fpr])))
#define __VA_GP_REGSAVE(AP, TYPE) \
    ((TYPE *)(void *)(&(((__va_regsave_t *)(AP)->reg_save_area)->__gp_save[(int)(AP)->gpr])))
#define __va_overflow(AP) (AP)->overflow_arg_area
#define __va_float_p(TYPE) (__builtin_classify_type(*(TYPE *)0) == 8)
#define __va_longlong_p(TYPE) ((__builtin_classify_type(*(TYPE *)0) == 1) && (sizeof(TYPE) == 8))
#define __va_aggregate_p(TYPE) (__builtin_classify_type(*(TYPE *)0) >= 12)
#define __va_size(TYPE) ((sizeof(TYPE) + sizeof(long) - 1) / sizeof(long))

#define va_arg(AP, TYPE)                                                                    \
    __extension__(*({                                                                       \
        register TYPE *__ptr;                                                               \
        if (__va_float_p(TYPE) && (AP)->fpr < 8) {                                          \
            __ptr = __VA_FP_REGSAVE(AP, TYPE);                                              \
            (AP)->fpr++;                                                                    \
        } else if (__va_aggregate_p(TYPE) && (AP)->gpr < 8) {                               \
            __ptr = *__VA_GP_REGSAVE(AP, TYPE *);                                           \
            (AP)->gpr++;                                                                    \
        } else if (!__va_float_p(TYPE) && !__va_aggregate_p(TYPE)                           \
                   && (AP)->gpr + __va_size(TYPE) <= 8                                      \
                   && (!__va_longlong_p(TYPE) || (AP)->gpr + __va_size(TYPE) <= 8)) {       \
            if (__va_longlong_p(TYPE) && ((AP)->gpr & 1) != 0)                              \
                (AP)->gpr++;                                                                \
            __ptr = __VA_GP_REGSAVE(AP, TYPE);                                              \
            (AP)->gpr += __va_size(TYPE);                                                   \
        } else if (!__va_float_p(TYPE) && !__va_aggregate_p(TYPE) && (AP)->gpr < 8) {       \
            (AP)->gpr = 8;                                                                  \
            __ptr = (TYPE *)(void *)(__va_overflow(AP));                                    \
            __va_overflow(AP) += __va_size(TYPE) * sizeof(long);                            \
        } else if (__va_aggregate_p(TYPE)) {                                                \
            __ptr = *(TYPE **)(void *)(__va_overflow(AP));                                  \
            __va_overflow(AP) += sizeof(TYPE *);                                            \
        } else {                                                                            \
            __ptr = (TYPE *)(void *)(__va_overflow(AP));                                    \
            __va_overflow(AP) += __va_size(TYPE) * sizeof(long);                            \
        }                                                                                   \
        __ptr;                                                                              \
    }))

/* stdio.h, sys/reent.h */
struct _reent;

struct __sbuf {
    unsigned char *_base;
    int _size;
};

typedef struct __sFILE {
    unsigned char *_p;
    int _r;
    int _w;
    short _flags;
    short _file;
    struct __sbuf _bf;
    int _lbfsize;
    void *_cookie;
    int (*_read)(void *, char *, int);
    int (*_write)(void *, const char *, int);
    long (*_seek)(void *, long, int);
    int (*_close)(void *);
    struct __sbuf _ub;
    unsigned char *_up;
    int _ur;
    unsigned char _ubuf[10]; /* 3 in newlib */
    unsigned char _nbuf[1];
    struct __sbuf _lb;
    int _blksize;
    int _offset;
    struct _reent *_data;
} FILE;

#define __SSTR 0x0200 /* this is an sprintf/snprintf string */

extern struct _reent *_impure_ptr;
#define _REENT _impure_ptr

extern char *strcpy(char *, const char *);
extern int _vfprintf_r(struct _reent *, FILE *, const char *, va_list);
extern int write(int, const void *, size_t);

#endif
