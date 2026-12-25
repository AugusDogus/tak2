/* Adapted from emoose/re4 (CC0-1.0), src/game/vfprintf.c built with INTEGER_ONLY, which follows newlib 1.8.2,
 * newlib/libc/stdio/vfprintf.c (BSD licence below).
 *
 * SN's version of newlib's vfiprintf.c: direct writes to string streams, and a static 128-byte buffer before write()
 * for the others, replace the __sfvwrite machinery. */

/*-
 * Copyright (c) 1990 The Regents of the University of California.
 * All rights reserved.
 *
 * This code is derived from software contributed to Berkeley by
 * Chris Torek.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. All advertising materials mentioning features or use of this software
 *    must display the following acknowledgement:
 *	This product includes software developed by the University of
 *	California, Berkeley and its contributors.
 * 4. Neither the name of the University nor the names of its contributors
 *    may be used to endorse or promote products derived from this software
 *    without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE REGENTS AND CONTRIBUTORS ``AS IS'' AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE REGENTS OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 */

typedef unsigned int size_t;
typedef int wchar_t;
typedef long long quad_t;
typedef unsigned long long u_quad_t;
typedef unsigned long u_long;
typedef unsigned int u_int;
typedef unsigned short u_short;

#define NULL 0

#define _STDARG_H
#include "vfiprintf_va.h"
typedef __gnuc_va_list va_list;

/* stdio.h: only the start of the structure is used here. */
typedef struct __sFILE {
    unsigned char *_p;
    int _r;
    int _w;
    short _flags;
    short _file;
} FILE;
#define __SSTR 0x0200

struct _reent;
extern struct _reent *_impure_ptr;
#define _REENT _impure_ptr

extern int __mb_cur_max;
#define MB_CUR_MAX __mb_cur_max
extern int _mbtowc_r(struct _reent *, wchar_t *, const char *, size_t, int *);
extern size_t strlen(const char *);
extern void *memchr(const void *, int, size_t);
extern void *memcpy(void *, const void *, size_t);
extern int write(int, const void *, size_t);

#define BUF 40

/*
 * Macros for converting digits to letters and vice versa
 */
#define to_digit(c) ((c) - '0')
#define is_digit(c) ((unsigned)to_digit(c) <= 9)
#define to_char(n) ((n) + '0')

/*
 * Flags used during conversion.
 */
#define ALT 0x001       /* alternate form */
#define HEXPREFIX 0x002 /* add 0x or 0X prefix */
#define LADJUST 0x004   /* left adjustment */
#define LONGINT 0x010   /* long integer */
#define QUADINT 0x020   /* quad integer */
#define SHORTINT 0x040  /* short integer */
#define ZEROPAD 0x080   /* zero (as opposed to blank) pad */

/* Buffers output to descriptor fd in 128-byte chunks (flush = write what is pending). */
static int _vfwrite(int fd, const char *buf, size_t len, int flush)
{
    static char pch[128];
    static int cumulative_written = 0;
    static char *pch_pointer = pch;
    size_t i;

    if (flush == 1) {
        int r = write(fd, pch, cumulative_written);
        cumulative_written = 0;
        pch_pointer = pch;
        return r;
    }
    for (i = 0; i < len; i++) {
        *pch_pointer = buf[i];
        pch_pointer++;
        cumulative_written++;
        if (cumulative_written > 127) {
            int r = write(fd, pch, cumulative_written);
            pch_pointer = pch;
            cumulative_written = 0;
            if (r == 0)
                return 0;
        }
    }
    return i;
}

/* The BSD vfprintf core, integers only: parses flags / width / precision / length, converts each argument and writes
 * the pieces through the FILE. */
int _vfiprintf_r(struct _reent *data, FILE *fp, const char *fmt0, va_list ap)
{
    register char *fmt;   /* format string */
    register int ch;      /* character from fmt */
    register int n, m;    /* handy integers (short term usage) */
    register char *cp;    /* handy char pointer (short term usage) */
    register int flags;   /* flags as above */
    int ret;              /* return value accumulator */
    int width;            /* width from format (%8d), or 0 */
    int prec;             /* precision from format (%.3d), or -1 */
    char sign;            /* sign prefix (' ', '+', '-', or \0) */
    wchar_t wc;
    u_quad_t _uquad;      /* integer arguments %[diouxX] */
    enum { OCT, DEC, HEX } base; /* base for [diouxX] conversion */
    int dprec;            /* a copy of prec if [diouxX], 0 otherwise */
    int realsz;           /* field size expanded by dprec */
    int size;             /* size of converted field or string */
    int zpad;
    char *xdigs;          /* digits for [xX] conversion */
    char buf[BUF];        /* space for %c, %[diouxX], %[eEfgG] */
    char ox[2];           /* space for 0x hex-prefix */
    int state = 0;        /* mbtowc calls from library must not change state */

#define PADSIZE 16 /* pad chunk size */
    static const char blanks[PADSIZE] = {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '};
    static const char zeroes[PADSIZE] = {'0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0'};

#define PRINT(ptr, len)                                     \
    {                                                       \
        if (fp->_flags & __SSTR) {                          \
            memcpy(fp->_p, (ptr), (len));                   \
            fp->_p += (len);                                \
        } else {                                            \
            if (fp->_flags == 0 && fp->_file == 0)          \
                fp->_file = 1;                              \
            _vfwrite(fp->_file, (ptr), (len), 0);           \
        }                                                   \
    }
#define PAD(howmany, with)                                  \
    {                                                       \
        if ((n = (howmany)) > 0) {                          \
            while (n > PADSIZE) {                           \
                PRINT(with, PADSIZE);                       \
                n -= PADSIZE;                               \
            }                                               \
            PRINT(with, n);                                 \
        }                                                   \
    }
#define FLUSH()                                             \
    {                                                       \
        if (!(fp->_flags & __SSTR))                         \
            _vfwrite(fp->_file, NULL, 0, 1);                \
    }

#define SARG()                                                        \
    (flags & QUADINT ? va_arg(ap, quad_t)                             \
     : flags & LONGINT ? va_arg(ap, long)                             \
     : flags & SHORTINT ? (long)(short)va_arg(ap, int)                \
     : (long)va_arg(ap, int))
#define UARG()                                                        \
    (flags & QUADINT ? va_arg(ap, u_quad_t)                           \
     : flags & LONGINT ? va_arg(ap, u_long)                           \
     : flags & SHORTINT ? (u_long)(u_short)va_arg(ap, int)            \
     : (u_long)va_arg(ap, u_int))

    fmt = (char *)fmt0;
    ret = 0;

    /*
     * Scan the format for conversions (`%' character).
     */
    for (;;) {
        cp = fmt;
        while ((n = _mbtowc_r(_REENT, &wc, fmt, MB_CUR_MAX, &state)) > 0) {
            fmt += n;
            if (wc == '%') {
                fmt--;
                break;
            }
        }
        if ((m = fmt - cp) != 0) {
            PRINT(cp, m);
            ret += m;
        }
        if (n <= 0)
            goto done;
        fmt++; /* skip over '%' */

        flags = 0;
        dprec = 0;
        width = 0;
        prec = -1;
        sign = '\0';

    rflag:
        ch = *fmt++;
    reswitch:
        switch (ch) {
        case ' ':
            if (!sign)
                sign = ' ';
            goto rflag;
        case '#':
            flags |= ALT;
            goto rflag;
        case '*':
            if ((width = va_arg(ap, int)) >= 0)
                goto rflag;
            width = -width;
            /* FALLTHROUGH */
        case '-':
            flags |= LADJUST;
            goto rflag;
        case '+':
            sign = '+';
            goto rflag;
        case '.':
            if ((ch = *fmt++) == '*') {
                n = va_arg(ap, int);
                prec = n < 0 ? -1 : n;
                goto rflag;
            }
            n = 0;
            while (is_digit(ch)) {
                n = 10 * n + to_digit(ch);
                ch = *fmt++;
            }
            prec = n < 0 ? -1 : n;
            goto reswitch;
        case '0':
            flags |= ZEROPAD;
            goto rflag;
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            n = 0;
            do {
                n = 10 * n + to_digit(ch);
                ch = *fmt++;
            } while (is_digit(ch));
            width = n;
            goto reswitch;
        case 'h':
            flags |= SHORTINT;
            goto rflag;
        case 'l':
            if (*fmt == 'l') {
                fmt++;
                flags |= QUADINT;
            } else {
                flags |= LONGINT;
            }
            goto rflag;
        case 'q':
            flags |= QUADINT;
            goto rflag;
        case 'c':
            *(cp = buf) = va_arg(ap, int);
            size = 1;
            sign = '\0';
            break;
        case 'D':
            flags |= LONGINT;
            /*FALLTHROUGH*/
        case 'd':
        case 'i':
            _uquad = SARG();
            if ((quad_t)_uquad < 0) {
                _uquad = -_uquad;
                sign = '-';
            }
            base = DEC;
            goto number;
        case 'n':
            if (flags & QUADINT)
                *va_arg(ap, quad_t *) = ret;
            else if (flags & LONGINT)
                *va_arg(ap, long *) = ret;
            else if (flags & SHORTINT)
                *va_arg(ap, short *) = ret;
            else
                *va_arg(ap, int *) = ret;
            continue; /* no output */
        case 'O':
            flags |= LONGINT;
            /*FALLTHROUGH*/
        case 'o':
            _uquad = UARG();
            base = OCT;
            goto nosign;
        case 'p':
            _uquad = (u_long)(unsigned int)va_arg(ap, void *);
            base = HEX;
            xdigs = "0123456789abcdef";
            flags |= HEXPREFIX;
            ch = 'x';
            goto nosign;
        case 's':
            if ((cp = va_arg(ap, char *)) == NULL)
                cp = "(null)";
            if (prec >= 0) {
                char *p = memchr(cp, 0, prec);

                if (p != NULL) {
                    size = p - cp;
                    if (size > prec)
                        size = prec;
                } else
                    size = prec;
            } else
                size = strlen(cp);
            sign = '\0';
            break;
        case 'U':
            flags |= LONGINT;
            /*FALLTHROUGH*/
        case 'u':
            _uquad = UARG();
            base = DEC;
            goto nosign;
        case 'X':
            xdigs = "0123456789ABCDEF";
            goto hex;
        case 'x':
            xdigs = "0123456789abcdef";
        hex:
            _uquad = UARG();
            base = HEX;
            /* leading 0x/X only if non-zero */
            if (flags & ALT && _uquad != 0)
                flags |= HEXPREFIX;

            /* unsigned conversions */
        nosign:
            sign = '\0';
        number:
            if ((dprec = prec) >= 0)
                flags &= ~ZEROPAD;

            cp = buf + BUF;
            if (_uquad != 0 || prec != 0) {
                switch (base) {
                case OCT:
                    do {
                        *--cp = to_char(_uquad & 7);
                        _uquad >>= 3;
                    } while (_uquad);
                    /* handle octal leading 0 */
                    if (flags & ALT && *cp != '0')
                        *--cp = '0';
                    break;

                case DEC:
                    /* many numbers are 1 digit */
                    while (_uquad >= 10) {
                        *--cp = to_char(_uquad % 10);
                        _uquad /= 10;
                    }
                    *--cp = to_char(_uquad);
                    break;

                case HEX:
                    do {
                        *--cp = xdigs[_uquad & 15];
                        _uquad >>= 4;
                    } while (_uquad);
                    break;

                default:
                    cp = "bug in vfprintf: bad base";
                    size = strlen(cp);
                    goto skipsize;
                }
            }
            size = buf + BUF - cp;
        skipsize:
            break;
        default: /* "%?" prints ?, unless ? is NUL */
            if (ch == '\0')
                goto done;
            /* pretend it was %c with argument ch */
            cp = buf;
            *cp = ch;
            size = 1;
            sign = '\0';
            break;
        }

        /*
         * Compute actual size, so we know how much to pad.
         * size excludes decimal prec; realsz includes it.
         */
        realsz = dprec > size ? dprec : size;
        if (sign)
            realsz++;
        else if (flags & HEXPREFIX)
            realsz += 2;
        zpad = dprec - size;

        /* right-adjusting blank padding */
        if ((flags & (LADJUST | ZEROPAD)) == 0)
            PAD(width - realsz, blanks);

        /* prefix */
        if (sign) {
            PRINT(&sign, 1);
        } else if (flags & HEXPREFIX) {
            ox[0] = '0';
            ox[1] = ch;
            PRINT(ox, 2);
        }

        /* right-adjusting zero padding */
        if ((flags & (LADJUST | ZEROPAD)) == ZEROPAD)
            PAD(width - realsz, zeroes);

        /* leading zeroes from decimal precision */
        PAD(zpad, zeroes);

        /* the string or number proper */
        PRINT(cp, size);

        /* left-adjusting padding (always blank) */
        if (flags & LADJUST)
            PAD(width - realsz, blanks);

        /* finally, adjust ret */
        ret += width > realsz ? width : realsz;
    }
done:
    FLUSH();
    return ret;
}
